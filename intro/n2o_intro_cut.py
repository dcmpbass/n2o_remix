#!/usr/bin/env python3
"""n2o_intro_cut.py v1.08 -- assemble the N2O Remixed intro from cut.json (or --cut FILE) with ffmpeg:
each entry plays 'bars' bars (cut.json "bar" seconds each) of its take from 'in' seconds, so every
cut lands on a bar line (cut points are rounded once on an absolute 24 fps frame grid, so per-shot
rounding never accumulates into drift against the music); a take of null is a placeholder: work/cards/shotNN.png if present, else gray. Scaled to 640x480
(the PS1 movie is 320x240; 2x keeps it readable) or, with --hd, to a full-frame 1920x1080 preview
(lanczos, edges trimmed to 16:9, light sharpening; uses work/upscaled/<take>.mp4 when present),
concatenated, with the music track
read straight from the player's own disc (raw CD audio, never stored in the repo): faded in,
and cut dead on the final bar line (the lens crack); the last shot then runs "after" seconds more. An optional
"muffle": [from_bar, to_bar] low-passes the music between those bars (heard through walls). An entry's "flash": true
opens it with a 2-frame white flash (strobe-style build-ups). Sound effects are added in the final pass.
The disc comes from --disc or the build's game.toml.
usage: n2o_intro_cut.py [--cut CUT.json] [--disc CUE] [--silent] [--hd] [OUT.mp4]   (default work/rough_cut.mp4)"""
import argparse
import json
import re
import subprocess
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
SHOTS = HERE / "work" / "shots"
CARDS = HERE / "work" / "cards"
GAME_TOML = HERE.parent / "build-release" / "game.toml"


def duration(path):
    out = subprocess.run(["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0", str(path)],
                         check=True, capture_output=True, text=True).stdout
    return float(out)


def track_file(cue: Path, track: int):
    """The .bin holding audio track N in a per-track-file cue sheet."""
    current = None
    for line in cue.read_text().splitlines():
        m = re.match(r'\s*FILE\s+"(.+)"', line)
        if m:
            current = m.group(1)
        m = re.match(r"\s*TRACK\s+(\d+)\s+AUDIO", line)
        if m and int(m.group(1)) == track:
            return cue.parent / current
    raise SystemExit(f"audio track {track} not found in {cue}")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--cut", type=Path, default=HERE / "cut.json", help="edit decision list (default cut.json)")
    ap.add_argument("--disc", type=Path, help="the disc's .cue (default: the build's game.toml)")
    ap.add_argument("--silent", action="store_true", help="no music")
    ap.add_argument("--hd", action="store_true", help="1920x1080 preview instead of the 640x480 movie master")
    ap.add_argument("out", nargs="?", type=Path, default=HERE / "work" / "rough_cut.mp4")
    a = ap.parse_args()
    cut = json.loads(a.cut.read_text())
    shots = cut["shots"]
    w, h = (1920, 1080) if a.hd else (640, 480)
    music_len = sum(s["bars"] for s in shots) * cut["bar"]
    args, parts = [], []
    at = 0.0                                                         # bars elapsed before this shot
    for i, s in enumerate(shots):
        seconds = s["bars"] * cut["bar"] + (cut["after"] if i == len(shots) - 1 else 0.0)
        f0 = round(at * cut["bar"] * 24)
        frames = round(at * cut["bar"] * 24 + seconds * 24) - f0         # exact frames on the absolute grid
        at += s["bars"]
        grid = f"tpad=stop_mode=clone:stop_duration=0.5,trim=end_frame={frames},setpts=PTS-STARTPTS"
        if s.get("flash"):
            grid += ",eq=brightness=0.55:contrast=1.4:enable='lt(n,2)'"
        if s["take"] is None:
            card = CARDS / f'shot{s["id"]:02d}.png'
            if card.exists():
                args += ["-loop", "1", "-framerate", "24", "-t", f"{seconds:.3f}", "-i", str(card)]
                parts.append(f"[{i}:v]scale={w}:{h},setsar=1,format=yuv420p,{grid}[v{i}]")
            else:
                args += ["-f", "lavfi", "-t", f"{seconds:.3f}", "-i", f"color=c=0x404040:s={w}x{h}:r=24"]
                parts.append(f"[{i}:v]setsar=1,{grid}[v{i}]")
            continue
        src = SHOTS / f'{s["take"]}.mp4'
        if a.hd and (HERE / "work" / "upscaled" / src.name).exists():
            src = HERE / "work" / "upscaled" / src.name
        speed = s.get("speed", 1.0)                                 # <1 = slow motion
        span = seconds * speed
        if s["in"] + span > duration(src) + 0.05:
            raise SystemExit(f'shot {s["id"]}: {s["in"]}+{span:.2f}s runs past the end of {src.name}')
        args += ["-ss", f'{s["in"]:.3f}', "-t", f"{span:.3f}", "-i", str(src)]
        if a.hd:
            fit = ("scale=1920:1080:force_original_aspect_ratio=increase:flags=lanczos,crop=1920:1080,"
                   "unsharp=5:5:0.6:5:5:0.0")
        else:
            fit = "scale=640:480:force_original_aspect_ratio=decrease,pad=640:480:(ow-iw)/2:(oh-ih)/2"
        slow = f"setpts=PTS/{speed}," if speed != 1.0 else ""
        parts.append(f"[{i}:v]{slow}fps=24,{fit},setsar=1,{grid}[v{i}]")
    graph = ";".join(parts) + ";" + "".join(f"[v{i}]" for i in range(len(shots))) + f"concat=n={len(shots)}:v=1:a=0[out]"
    maps = ["-map", "[out]"]
    if not a.silent:
        cue = a.disc or Path(tomllib.loads(GAME_TOML.read_text())["game"]["disc"])
        m = cut["music"]
        args += ["-f", "s16le", "-ar", "44100", "-ac", "2", "-ss", f'{m["start"]:.3f}', "-t", f"{music_len:.3f}",
                 "-i", str(track_file(cue, m["track"]))]
        muffle = ""
        if "muffle" in cut:
            t0, t1 = (b * cut["bar"] for b in cut["muffle"])
            on = f"enable='between(t,{t0:.3f},{t1:.3f})'"
            muffle = f"lowpass=f=350:{on},lowpass=f=350:{on},"
        graph += (f";[{len(shots)}:a]{muffle}afade=t=in:d=0.05,afade=t=out:st={music_len - 0.03:.3f}:d=0.03,"
                  f"apad=whole_dur={music_len + cut['after']:.3f}[aout]")
        maps += ["-map", "[aout]", "-c:a", "aac", "-b:a", "192k"]
    subprocess.run(["ffmpeg", "-v", "error", "-y", *args, "-filter_complex", graph, *maps,
                    "-c:v", "libx264", "-crf", "18", "-pix_fmt", "yuv420p", str(a.out)], check=True)
    print(f"{a.out}  {duration(a.out):.1f}s")


if __name__ == "__main__":
    main()
