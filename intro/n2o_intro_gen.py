#!/usr/bin/env python3
"""n2o_intro_gen.py v1.03 -- generate the N2O Remixed intro art through a ComfyUI server
(reached at http://127.0.0.1:PORT, e.g. over an ssh tunnel to the GPU box).

  sheets [NAME ...]   character turnaround sheets (Z-Image Turbo), SEEDS candidates each,
                      into work/sheets/<name>-<seed>.png. Pick one per character and copy
                      it to work/cast/<name>.png.
  shots [ID ...]      intro shots (MiniMax H3 reference-to-video) from work/cast/*.png,
                      into work/shots/shotNN-<seed>.mp4 (video with H3's own audio).
  sfx [TAKE ...]      sound effects (MMAudio large 44k) from each take's video plus its shot's
                      "sfx" prompt, into work/sfx/<take>-<seed>.flac. No music: that comes from
                      the player's disc. TAKE = a file stem in work/shots (shotNN-<seed>);
                      default: every take cut.json uses.
  upscale [TAKE ...]  4x-UltraSharp upscale of each take to 1920 wide, into
                      work/upscaled/<take>.mp4 (the cut's --hd preview prefers these).

Prompts, cast and style live in prompts.json. Workflows: the Z-Image graph is a standard GPU-tested
Z-Image Turbo text-to-image graph; the H3 graph follows ComfyUI's official
video_minimax_h3_r2v template (text encoder swapped to the int8 build on disk).
usage: n2o_intro_gen.py [--port 8199] [--seeds 2] sheets|shots|sfx|upscale [names, ids or takes]
"""
import argparse
import json
import random
import time
import urllib.parse
import urllib.request
import uuid
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE / "work"
P = json.loads((HERE / "prompts.json").read_text())
H3_FPS = 24
H3_W, H3_H = 608, 352          # 0.2 MP; the movie ends up 320x240 anyway


def api(port, path, data=None, raw=False):
    req = urllib.request.Request(f"http://127.0.0.1:{port}{path}", data=data,
                                 headers={} if data is None or raw else {"Content-Type": "application/json"})
    with urllib.request.urlopen(req, timeout=60) as r:
        body = r.read()
    return body if raw else json.loads(body)


def upload(port, path: Path):
    boundary = uuid.uuid4().hex
    ctype = "video/mp4" if path.suffix == ".mp4" else "image/png"
    body = (f'--{boundary}\r\nContent-Disposition: form-data; name="image"; filename="{path.name}"\r\n'
            f"Content-Type: {ctype}\r\n\r\n").encode() + path.read_bytes() + \
           f"\r\n--{boundary}\r\nContent-Disposition: form-data; name=\"overwrite\"\r\n\r\ntrue\r\n--{boundary}--\r\n".encode()
    req = urllib.request.Request(f"http://127.0.0.1:{port}/upload/image", data=body,
                                 headers={"Content-Type": f"multipart/form-data; boundary={boundary}"})
    with urllib.request.urlopen(req, timeout=120) as r:
        return json.loads(r.read())["name"]


def run(port, workflow, out: Path, timeout=1800):
    """Queue a workflow, wait for it, save its first image/video/audio output to out."""
    pid = api(port, "/prompt", json.dumps({"prompt": workflow}).encode())["prompt_id"]
    end = time.time() + timeout
    while time.time() < end:
        hist = api(port, f"/history/{pid}").get(pid)
        if hist:
            status = hist.get("status", {})
            if status.get("status_str") == "error":
                raise RuntimeError(json.dumps(status.get("messages", []))[:2000])
            for node in hist.get("outputs", {}).values():
                for key in ("images", "videos", "gifs", "audio"):
                    for f in node.get(key, []):
                        q = urllib.parse.urlencode({"filename": f["filename"], "subfolder": f.get("subfolder", ""),
                                                    "type": f.get("type", "output")})
                        out.parent.mkdir(parents=True, exist_ok=True)
                        out.write_bytes(api(port, f"/view?{q}", raw=True))
                        return out
            if status.get("completed"):
                raise RuntimeError("finished without an output")
        time.sleep(3)
    raise TimeoutError(f"no result in {timeout}s")


def zimage_sheet(prompt, negative, seed, width=1344, height=768):
    """Standard Z-Image Turbo text-to-image graph (GPU-tested)."""
    return {
        "1": {"class_type": "UNETLoader", "inputs": {"unet_name": "z_image_turbo_bf16.safetensors", "weight_dtype": "default"}},
        "2": {"class_type": "CLIPLoader", "inputs": {"clip_name": "qwen_3_4b.safetensors", "type": "lumina2", "device": "default"}},
        "3": {"class_type": "VAELoader", "inputs": {"vae_name": "z_image_ae.safetensors"}},
        "4": {"class_type": "CLIPTextEncode", "inputs": {"text": prompt, "clip": ["2", 0]}},
        "5": {"class_type": "CLIPTextEncode", "inputs": {"text": negative, "clip": ["2", 0]}},
        "6": {"class_type": "ModelSamplingAuraFlow", "inputs": {"model": ["1", 0], "shift": 3}},
        "7": {"class_type": "EmptySD3LatentImage", "inputs": {"width": width, "height": height, "batch_size": 1}},
        "9": {"class_type": "KSampler", "inputs": {"model": ["6", 0], "positive": ["4", 0], "negative": ["5", 0],
                                                   "latent_image": ["7", 0], "seed": seed, "steps": 9, "cfg": 1,
                                                   "sampler_name": "res_multistep", "scheduler": "simple", "denoise": 1.0}},
        "10": {"class_type": "VAEDecode", "inputs": {"samples": ["9", 0], "vae": ["3", 0]}},
        "11": {"class_type": "SaveImage", "inputs": {"images": ["10", 0], "filename_prefix": "n2o_intro_sheet"}},
    }


def h3_frames(seconds):
    """The template's ComfyMathExpression: frames at 24 fps snapped up to the 17k+5 grid, and at
    least 124 (~5 s), the start of H3's trained range; shorter shots are trimmed in the edit."""
    n = max(124, round(seconds * H3_FPS))
    return n + (5 - n % 17) % 17


def h3_r2v(prompt, ref_names, seed, seconds, steps=20):
    wf = {
        "1": {"class_type": "UNETLoader", "inputs": {"unet_name": "minimax_h3_ref2va_pruned_int8_convrot.safetensors", "weight_dtype": "default"}},
        "2": {"class_type": "CLIPLoader", "inputs": {"clip_name": "qwen3vl_32b_minimax_h3_int8_convrot.safetensors", "type": "minimax", "device": "default"}},
        "3": {"class_type": "VAELoader", "inputs": {"vae_name": "minimax_h3_video_vae_fp16.safetensors"}},
        "4": {"class_type": "VAELoader", "inputs": {"vae_name": "minimax_h3_audio_vae_fp32.safetensors"}},
        "5": {"class_type": "MiniMaxH3ReferenceToVideo",
              "inputs": {"clip": ["2", 0], "vae": ["3", 0], "audio_vae": ["4", 0], "prompt": prompt,
                         "width": H3_W, "height": H3_H, "length": h3_frames(seconds), "ref_image_size": "match"}},
        "6": {"class_type": "RandomNoise", "inputs": {"noise_seed": seed}},
        "7": {"class_type": "BasicGuider", "inputs": {"model": ["1", 0], "conditioning": ["5", 0]}},
        "8": {"class_type": "KSamplerSelect", "inputs": {"sampler_name": "res_multistep"}},
        "9": {"class_type": "BasicScheduler", "inputs": {"model": ["1", 0], "scheduler": "simple", "steps": steps, "denoise": 1.0}},
        "10": {"class_type": "SamplerCustomAdvanced", "inputs": {"noise": ["6", 0], "guider": ["7", 0], "sampler": ["8", 0],
                                                                 "sigmas": ["9", 0], "latent_image": ["5", 1]}},
        "11": {"class_type": "VAEDecode", "inputs": {"samples": ["10", 0], "vae": ["3", 0]}},
        "12": {"class_type": "VAEDecodeAudio", "inputs": {"samples": ["10", 0], "vae": ["4", 0]}},
        "13": {"class_type": "CreateVideo", "inputs": {"images": ["11", 0], "audio": ["12", 0], "fps": H3_FPS}},
        "14": {"class_type": "SaveVideo", "inputs": {"video": ["13", 0], "filename_prefix": "video/n2o_intro",
                                                     "format": "auto", "codec": "auto"}},
    }
    for i, name in enumerate(ref_names):
        nid = str(20 + i)
        wf[nid] = {"class_type": "LoadImage", "inputs": {"image": name}}
        wf["5"]["inputs"][f"ref_images.ref_image_{i}"] = [nid, 0]
    return wf


def mmaudio_sfx(video_name, prompt, negative, seed, seconds, steps=25):
    """ComfyUI-MMAudio (official MMAudio weights): the video's frames condition the sound."""
    return {
        "1": {"class_type": "VHS_LoadVideo", "inputs": {"video": video_name, "force_rate": H3_FPS, "custom_width": 0,
                                                        "custom_height": 0, "frame_load_cap": 0, "skip_first_frames": 0,
                                                        "select_every_nth": 1}},
        "2": {"class_type": "MMAudioModelLoader", "inputs": {"mmaudio_model": "mmaudio_large_44k_v2.pth", "base_precision": "fp16"}},
        "3": {"class_type": "MMAudioFeatureUtilsLoader",
              "inputs": {"vae_model": "v1-44.pth", "synchformer_model": "synchformer_state_dict.pth",
                         "clip_model": "open_clip_pytorch_model.bin", "mode": "44k", "precision": "fp16"}},
        "4": {"class_type": "MMAudioSampler", "inputs": {"mmaudio_model": ["2", 0], "feature_utils": ["3", 0], "images": ["1", 0],
                                                         "duration": seconds, "steps": steps, "cfg": 4.5, "seed": seed,
                                                         "prompt": prompt, "negative_prompt": negative,
                                                         "mask_away_clip": False, "force_offload": True}},
        "5": {"class_type": "SaveAudio", "inputs": {"audio": ["4", 0], "filename_prefix": "audio/n2o_intro_sfx"}},
    }


def upscale_video(video_name, width=1920):
    """Real-ESRGAN-family 4x-UltraSharp per frame, then lanczos down to the preview width."""
    height = round(width * H3_H / H3_W / 2) * 2
    return {
        "1": {"class_type": "VHS_LoadVideo", "inputs": {"video": video_name, "force_rate": H3_FPS, "custom_width": 0,
                                                        "custom_height": 0, "frame_load_cap": 0, "skip_first_frames": 0,
                                                        "select_every_nth": 1}},
        "2": {"class_type": "UpscaleModelLoader", "inputs": {"model_name": "4x-UltraSharp.pth"}},
        "3": {"class_type": "ImageUpscaleWithModel", "inputs": {"upscale_model": ["2", 0], "image": ["1", 0]}},
        "4": {"class_type": "ImageScale", "inputs": {"image": ["3", 0], "upscale_method": "lanczos",
                                                     "width": width, "height": height, "crop": "disabled"}},
        "5": {"class_type": "VHS_VideoCombine", "inputs": {"images": ["4", 0], "frame_rate": H3_FPS, "loop_count": 0,
                                                           "filename_prefix": "video/n2o_intro_up", "format": "video/h264-mp4",
                                                           "pix_fmt": "yuv420p", "crf": 16, "save_metadata": False,
                                                           "pingpong": False, "save_output": True}},
    }


def takes_from(items):
    """Take stems from the command line, or every take cut.json uses."""
    if items:
        return items
    return list(dict.fromkeys(s["take"] for s in json.loads((HERE / "cut.json").read_text())["shots"] if s["take"]))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--port", type=int, default=8199)
    ap.add_argument("--seeds", type=int, default=2)
    ap.add_argument("what", choices=("sheets", "shots", "sfx", "upscale"))
    ap.add_argument("items", nargs="*")
    a = ap.parse_args()
    rng = random.Random()
    if a.what == "sheets":
        for name in a.items or list(P["characters"]):
            prompt = f'{P["style"]}. {P["characters"][name]}. {P["sheet_suffix"]}'
            for _ in range(a.seeds):
                seed = rng.randrange(2**31)
                t = time.time()
                out = run(a.port, zimage_sheet(prompt, P["negative"], seed), WORK / "sheets" / f"{name}-{seed}.png")
                print(f"{out.name}  {time.time() - t:.0f}s", flush=True)
    elif a.what == "sfx":
        shots = {s["id"]: s for s in P["shots"]}
        for take in takes_from(a.items):
            shot = shots[int(take[4:6])]
            video = upload(a.port, WORK / "shots" / f"{take}.mp4")
            seconds = h3_frames(shot["seconds"]) / H3_FPS
            for _ in range(a.seeds):
                seed = rng.randrange(2**31)
                t = time.time()
                out = run(a.port, mmaudio_sfx(video, shot["sfx"], P["sfx_negative"], seed, seconds),
                          WORK / "sfx" / f"{take}-{seed}.flac")
                print(f"{out.name}  {time.time() - t:.0f}s", flush=True)
    elif a.what == "upscale":
        for take in takes_from(a.items):
            t = time.time()
            out = run(a.port, upscale_video(upload(a.port, WORK / "shots" / f"{take}.mp4")),
                      WORK / "upscaled" / f"{take}.mp4")
            print(f"{out.name}  {time.time() - t:.0f}s", flush=True)
    else:
        wanted = {int(x) for x in a.items}
        for shot in P["shots"]:
            if wanted and shot["id"] not in wanted:
                continue
            refs = [upload(a.port, WORK / "cast" / f"{r}.png") for r in shot["refs"]]
            prompt = f'{P["style"]}. {shot["prompt"]}'
            for _ in range(a.seeds):
                seed = rng.randrange(2**31)
                t = time.time()
                out = run(a.port, h3_r2v(prompt, refs, seed, shot["seconds"]),
                          WORK / "shots" / f'shot{shot["id"]:02d}-{seed}.mp4')
                print(f"{out.name}  {time.time() - t:.0f}s", flush=True)


if __name__ == "__main__":
    main()
