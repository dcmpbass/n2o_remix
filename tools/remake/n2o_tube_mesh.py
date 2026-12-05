#!/usr/bin/env python3
"""n2o_tube_mesh.py v1.00 -- export N2O tubes from the player's own disc as glTF 2.0 (.glb) meshes,
the first step of the engine-hosted remake (Godot imports .glb directly).

Reads PSXMAP.TRM off the disc named in build-release/game.toml (or --disc), unpacks the levels
(tools/trm/n2o_trm.py) and builds each tube from its Level model (tools/trm/n2o_tubes.py): the
centreline comes from the per-segment turns, exactly as the tube editor's preview traces it
(tools/tube_editor/n2o_tube_editor.py: centreline, BEND_SHIFT); every ring is the segment's
cross-section shape A (16 points), and wall panel i of segment k joins points i, i+1 of rings
k and k+1, flat-coloured with the panel's RGB. Hidden panels (flag 0x80, the bonus tracks'
open profile) are left out. Wall textures and the A->B shape morph come in a later version.
The output holds the game's level data: keep it on your own machines, never commit or share it.

usage: n2o_tube_mesh.py [--disc CUE] [--levels 0,1,2|all] OUTDIR
         -> OUTDIR/tubeNN.glb, 1 unit = 1 m (the game's ring step of 512 = 2 m)"""
import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "trm"))
sys.path.insert(0, str(ROOT / "tools" / "tube_editor"))
import n2o_tubes    # noqa: E402
from n2o_tube_editor import SHAPE_SCALE, centreline, disc_path   # noqa: E402

UNIT = 2.0 / 512    # metres per game unit


def tube_triangles(level, index):
    """Flat-shaded triangles: (positions, colours), 3 vertices per triangle."""
    frames = centreline(level, index)
    rings = []
    for k, (pos, _, right, up) in enumerate(frames):
        a, _ = level.shapes_of(k)
        rings.append([tuple((pos[i] + (right[i] * x - up[i] * y) * SHAPE_SCALE) * UNIT for i in range(3))
                      for x, y in level.shape(a)])
    pts, cols = [], []
    for k in range(level.count - 1):                  # the last ring has no successor
        r0, r1 = rings[k], rings[k + 1]
        for i in range(16):
            rgb, flag = level.panel(k, i)
            if flag & 0x80:
                continue
            j = (i + 1) % 16
            quad = (r0[i], r0[j], r1[j], r1[i])
            c = tuple(v / 255 for v in rgb) + (1.0,)
            for tri in ((0, 1, 2), (0, 2, 3)):
                for t in tri:
                    pts.append(quad[t])
                    cols.append(c)
    return pts, cols


def write_glb(path, pts, cols):
    pos = b"".join(struct.pack("<3f", *p) for p in pts)
    col = b"".join(struct.pack("<4f", *c) for c in cols)
    lo = [min(p[i] for p in pts) for i in range(3)]
    hi = [max(p[i] for p in pts) for i in range(3)]
    gltf = {
        "asset": {"version": "2.0", "generator": "n2o_tube_mesh.py v1.00"},
        "scene": 0, "scenes": [{"nodes": [0]}], "nodes": [{"mesh": 0, "name": path.stem}],
        "meshes": [{"name": path.stem, "primitives": [{"attributes": {"POSITION": 0, "COLOR_0": 1},
                                                       "material": 0}]}],
        "materials": [{"name": "panel", "doubleSided": True,
                       "pbrMetallicRoughness": {"metallicFactor": 0.0, "roughnessFactor": 0.8}}],
        "buffers": [{"byteLength": len(pos) + len(col)}],
        "bufferViews": [{"buffer": 0, "byteOffset": 0, "byteLength": len(pos)},
                        {"buffer": 0, "byteOffset": len(pos), "byteLength": len(col)}],
        "accessors": [{"bufferView": 0, "componentType": 5126, "count": len(pts), "type": "VEC3",
                       "min": lo, "max": hi},
                      {"bufferView": 1, "componentType": 5126, "count": len(cols), "type": "VEC4"}],
    }
    js = json.dumps(gltf, separators=(",", ":")).encode()
    js += b" " * (-len(js) % 4)
    binary = pos + col
    with open(path, "wb") as f:
        f.write(struct.pack("<III", 0x46546C67, 2, 12 + 8 + len(js) + 8 + len(binary)))
        f.write(struct.pack("<II", len(js), 0x4E4F534A) + js)
        f.write(struct.pack("<II", len(binary), 0x004E4942) + binary)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--disc", type=Path, help="disc .cue (default: build-release/game.toml)")
    ap.add_argument("--levels", default="all", help="comma list of 0-29, or all")
    ap.add_argument("out", type=Path)
    a = ap.parse_args()
    disc = a.disc or disc_path()
    if not disc:
        raise SystemExit("no disc: pass --disc or set it in the launcher")
    levels = n2o_tubes.unpack_levels(n2o_tubes.read_disc_file(disc, "PSXMAP.TRM"))
    pick = range(len(levels)) if a.levels == "all" else [int(v) for v in a.levels.split(",")]
    a.out.mkdir(parents=True, exist_ok=True)
    for n in pick:
        level = n2o_tubes.Level(levels[n])
        pts, cols = tube_triangles(level, n)
        out = a.out / f"tube{n:02d}.glb"
        write_glb(out, pts, cols)
        print(f"{out.name}: {level.count} segments, {len(pts) // 3} triangles")


if __name__ == "__main__":
    main()
