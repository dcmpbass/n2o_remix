#!/usr/bin/env python3
"""n2o_intro_cut.py v1.00 -- assemble the N2O Remixed intro rough cut from cut.json with ffmpeg:
each chosen take trimmed (from its start, or its last N seconds with "tail"), scaled to 640x480
(the PS1 movie is 320x240; 2x keeps the preview readable), concatenated, silent.
Music and sound effects are added in the final pass (the music comes from the player's own disc).
usage: n2o_intro_cut.py [OUT.mp4]   (default work/rough_cut.mp4)"""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SHOTS = HERE / "work" / "shots"


def duration(path):
    out = subprocess.run(["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0", str(path)],
                         check=True, capture_output=True, text=True).stdout
    return float(out)


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE / "work" / "rough_cut.mp4"
    cut = json.loads((HERE / "cut.json").read_text())["shots"]
    args, parts = [], []
    for i, s in enumerate(cut):
        src = SHOTS / f'{s["take"]}.mp4'
        start = max(0.0, duration(src) - s["seconds"]) if s.get("tail") else s["start"]
        args += ["-ss", f"{start:.3f}", "-t", f'{s["seconds"]:.3f}', "-i", str(src)]
        parts.append(f"[{i}:v]fps=24,scale=640:480:force_original_aspect_ratio=decrease,"
                     f"pad=640:480:(ow-iw)/2:(oh-ih)/2,setsar=1[v{i}]")
    graph = ";".join(parts) + ";" + "".join(f"[v{i}]" for i in range(len(cut))) + f"concat=n={len(cut)}:v=1:a=0[out]"
    subprocess.run(["ffmpeg", "-v", "error", "-y", *args, "-filter_complex", graph, "-map", "[out]",
                    "-c:v", "libx264", "-crf", "18", "-pix_fmt", "yuv420p", str(out)], check=True)
    print(f"{out}  {duration(out):.1f}s")


if __name__ == "__main__":
    main()
