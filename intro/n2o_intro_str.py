#!/usr/bin/env python3
"""n2o_intro_str.py v1.01 -- build the N2O Remixed intro as the n2o.intro package's movie resource.

Encodes the finished intro (an .mp4 with its audio) with psxavenc into raw 2336-byte Mode-2
STR sectors in the format NEW.EXE's movie player takes, appends the end frames the player
stops on, validates the result and installs it like the launcher's generated packages:
  <build>/mods/intro-cache/n2o_intro.str          the resource (build dirs are gitignored)
  <build>/mods/installed/n2o.intro/1.0.0/manifest.toml   its size and SHA-256
--enable also selects the feature in <build>/mods/state.toml (off by default).
--from-str installs an already-built movie (e.g. encoded on another machine).

Player limits (NEW.EXE PlayMovie 0x80022224): 320x240 only, MDEC BS v3 as on the disc, XA
37.8 kHz stereo 4-bit on file 1 / channel 1, 2x CD speed (150 sectors/s, 1 in 8 sectors
audio). It ends on a 16x16 frame. At 24 fps a frame gets 131.25 / 24 = 5.5 video sectors,
the 5-6 sectors/frame CRYSTAL.SXA plays at 25 fps, and the source's own frame rate.
usage: n2o_intro_str.py [--build DIR] [--psxavenc EXE] [--fps N] [--enable] (IN.mp4 | --from-str STR)"""
import argparse
import hashlib
import os
import struct
import subprocess
import sys
import tempfile
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
PSXAVENC = os.environ.get("N2O_PSXAVENC", "psxavenc")   # psxavenc on PATH, or set N2O_PSXAVENC
PKG = "n2o.intro"
FEATURE = "intro"
RESOURCE = "movie"
SECTOR = 2336
SECTORS_PER_SECOND = 150      # 2x CD
VIDEO_SECTORS_PER_SECOND = SECTORS_PER_SECOND * 7 / 8
MAX_FRAME_SECTORS = 10        # the most any disc movie uses (N2OEND.SXA)
MAX_RESOURCE_BYTES = 512 << 20
XA_FILE, XA_CHANNEL, XA_CODING = 1, 1, 0x01   # stereo, 37.8 kHz, 4-bit
STR_MAGIC = b"\x60\x01\x01\x80"
BS_MAGIC = 0x3800
SUBMODE_AUDIO = 0x04
VIDEO_SUBMODE = 0x48          # data | real-time, as psxavenc tags video
# End frame: 5 frames x 5 sectors of a 16x16 picture, as FOX.SXA, N2O.SXA and N2OEND.SXA end.
END_FRAMES, END_FRAME_SECTORS = 5, 5
END_BS = bytes.fromhex("2000003801000200")                     # BS v2 header
END_FRAME_DATA = bytes.fromhex("200000380100020020008002022828807f0200c0")


def edc(data):
    """CD-ROM EDC (as the runtime computes it for its own derived sectors)."""
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ (0xD8018001 if crc & 1 else 0)
    return crc


def end_sectors(first_frame):
    out = bytearray()
    sub = bytes((XA_FILE, XA_CHANNEL, VIDEO_SUBMODE, 0)) * 2
    for f in range(END_FRAMES):
        for chunk in range(END_FRAME_SECTORS):
            head = STR_MAGIC + struct.pack("<HHIIHH", chunk, END_FRAME_SECTORS, first_frame + f,
                                           len(END_FRAME_DATA), 16, 16) + END_BS + bytes(4)
            data = head + (END_FRAME_DATA if chunk == 0 else b"")
            data += b"\xff" * (2048 - len(data))
            sector = sub + data
            out += sector + struct.pack("<I", edc(sector)) + bytes(SECTOR - 2060)
    return bytes(out)


def scan(movie):
    """-> (frames {number: (sectors, w, h, bs_version)}, audio sector count); exits on a bad sector."""
    if not movie or len(movie) % SECTOR:
        sys.exit(f"movie is {len(movie)} bytes, not whole {SECTOR}-byte sectors")
    frames, audio = {}, 0
    for i in range(len(movie) // SECTOR):
        s = movie[i * SECTOR:(i + 1) * SECTOR]
        if s[0:4] != s[4:8]:
            sys.exit(f"sector {i}: subheader copies differ")
        file_no, channel, submode, coding = s[0:4]
        data = s[8:2056]
        if submode & SUBMODE_AUDIO:
            if (file_no, channel, coding) != (XA_FILE, XA_CHANNEL, XA_CODING):
                sys.exit(f"sector {i}: XA file/channel/coding {file_no}/{channel}/{coding:#x}, "
                         f"want {XA_FILE}/{XA_CHANNEL}/{XA_CODING:#x}")
            audio += 1
        elif data[:4] == STR_MAGIC:
            chunk, count, number = struct.unpack_from("<HHI", data, 4)
            w, h = struct.unpack_from("<HH", data, 16)
            entry = frames.setdefault(number, [count, w, h, None])
            if entry[:3] != [count, w, h]:
                sys.exit(f"sector {i}: frame {number} headers disagree")
            if chunk == 0:
                magic, _, version = struct.unpack_from("<HHH", data, 0x22)
                if magic != BS_MAGIC:
                    sys.exit(f"sector {i}: frame {number} has no BS header")
                entry[3] = version
        else:
            sys.exit(f"sector {i}: neither XA audio nor STR video")
    return frames, audio


def validate(movie):
    frames, audio = scan(movie)
    numbers = sorted(frames)
    if numbers != list(range(1, len(numbers) + 1)):
        sys.exit("frame numbers are not 1..N without gaps")
    picture = [n for n in numbers if frames[n][1:3] != [16, 16]]
    ending = numbers[len(picture):]
    if not picture or not ending or picture[-1] > ending[0]:
        sys.exit("movie must be picture frames followed by 16x16 end frames")
    for n in picture:
        count, w, h, version = frames[n]
        if (w, h) != (320, 240) or version != 3 or count > MAX_FRAME_SECTORS:
            sys.exit(f"frame {n}: {w}x{h}, BS v{version}, {count} sectors "
                     f"(want 320x240, BS v3, at most {MAX_FRAME_SECTORS})")
    sectors = len(movie) // SECTOR
    if not audio or len(movie) > MAX_RESOURCE_BYTES:
        sys.exit("movie has no audio" if not audio else "movie exceeds the 512 MiB resource limit")
    print(f"ok: {sectors} sectors ({sectors / SECTORS_PER_SECOND:.1f} s at 2x), {len(picture)} frames "
          f"+ {len(ending)} end frames, {audio} XA sectors on file {XA_FILE} / channel {XA_CHANNEL}, "
          f"max {max(frames[n][0] for n in picture)} sectors/frame")


def encode(src, psxavenc, fps):
    if VIDEO_SECTORS_PER_SECOND / fps > MAX_FRAME_SECTORS:
        sys.exit(f"{fps} fps gives over {MAX_FRAME_SECTORS} video sectors per frame; use at least "
                 f"{VIDEO_SECTORS_PER_SECOND / MAX_FRAME_SECTORS:.2f}")
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "intro.str"
        subprocess.run([str(psxavenc), "-t", "str", "-F", str(XA_FILE), "-C", str(XA_CHANNEL),
                        "-f", "37800", "-c", "2", "-b", "4", "-v", "v3", "-s", "320x240",
                        "-r", str(fps), "-x", "2", str(src), str(out)], check=True)
        movie = out.read_bytes()
    frames, _ = scan(movie)
    return movie + end_sectors(max(frames) + 1)


def toml_value(v):
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, (int, float)):
        return repr(v)
    return '"' + str(v).replace("\\", "\\\\").replace('"', '\\"') + '"'


def write_manifest(path, size, sha):
    lines = ['format_version = 10', f'id = "{PKG}"', 'version = "1.0.0"',
             'name = "N2O Remixed Intro"', 'author = "N2O Remixed"',
             'description = "Generated by intro/n2o_intro_str.py from the player\'s own disc music."',
             'resolver = "declarative"', 'save_compatibility = "shared"', '',
             '[[target]]', 'game_id = "SLUS-00637"', '',
             '[[feature]]', f'id = "{FEATURE}"', 'name = "N2O Remixed Intro"',
             'description = "Plays the N2O Remixed intro after the Crystal Method movie."',
             'group = "Presentation"', 'default_enabled = false', '',
             '[[plugin]]', f'feature = "{FEATURE}"', 'id = "n2o.intro.movie"', '',
             '[[resource]]', f'feature = "{FEATURE}"', f'id = "{RESOURCE}"', 'label = "Intro movie"',
             'format = "file"', 'required = false', f'size = {size}', f'sha256 = "{sha}"']
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines) + "\n")


def enable(state_path, resource):
    """Selects the feature with its resource; every other package's entries are kept."""
    old = tomllib.loads(state_path.read_text()) if state_path.exists() else {}
    packages = [p for p in old.get("package", []) if p["id"] != PKG] + [{"id": PKG, "version": "1.0.0"}]
    features = [f for f in old.get("feature", []) if f["package_id"] != PKG]
    features.append({"package_id": PKG, "id": FEATURE, "enabled": True,
                     "resources": {RESOURCE: str(resource)}})
    out = ["format_version = 2"]
    for p in packages:
        out += ["", "[[package]]", f'id = {toml_value(p["id"])}', f'version = {toml_value(p["version"])}']
    for f in features:
        out += ["", "[[feature]]", f'package_id = {toml_value(f["package_id"])}',
                f'id = {toml_value(f["id"])}', f'enabled = {toml_value(f.get("enabled", True))}']
        for table in ("values", "resources"):
            if f.get(table):
                out.append(f"[feature.{table}]")
                out += [f"{k} = {toml_value(v)}" for k, v in f[table].items()]
    state_path.parent.mkdir(parents=True, exist_ok=True)
    tmp = state_path.with_suffix(".tmp")
    tmp.write_text("\n".join(out) + "\n")
    tmp.replace(state_path)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("input", nargs="?", type=Path, help="finished intro .mp4 with audio")
    ap.add_argument("--from-str", type=Path, help="install this already-built movie instead of encoding")
    ap.add_argument("--build", type=Path,
                    default=Path(os.environ.get("N2O_BUILD", HERE.parent / "build-release")),
                    help="game build directory (default $N2O_BUILD or build-release)")
    ap.add_argument("--psxavenc", default=PSXAVENC)
    ap.add_argument("--fps", type=int, default=24)
    ap.add_argument("--enable", action="store_true", help="also turn the intro on in mods/state.toml")
    a = ap.parse_args()
    if bool(a.input) == bool(a.from_str):
        ap.error("give either IN.mp4 or --from-str")
    movie = a.from_str.read_bytes() if a.from_str else encode(a.input, a.psxavenc, a.fps)
    validate(movie)
    resource = (a.build / "mods" / "intro-cache" / "n2o_intro.str").resolve()
    resource.parent.mkdir(parents=True, exist_ok=True)
    tmp = resource.with_suffix(".tmp")
    tmp.write_bytes(movie)
    tmp.replace(resource)
    manifest = a.build / "mods" / "installed" / PKG / "1.0.0" / "manifest.toml"
    write_manifest(manifest, len(movie), hashlib.sha256(movie).hexdigest())
    print(f"{resource}\n{manifest}")
    if a.enable:
        enable(a.build / "mods" / "state.toml", resource)
        print("enabled in", a.build / "mods" / "state.toml")


if __name__ == "__main__":
    main()
