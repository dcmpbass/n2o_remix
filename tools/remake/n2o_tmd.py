#!/usr/bin/env python3
"""n2o_tmd.py v1.00 -- export the models in N2O's SHIP.TMD (player ship, enemies, pickups;
147 objects) from the player's own disc as glTF 2.0 (.glb), for the engine-hosted remake.

SHIP.TMD is a standard PSX TMD (id 0x41, offsets relative to the object table). Polygon packets
(mode 0x20-0x3F) are decoded per the TMD spec: colours (flat, per vertex or none) and the
vertex indices, which always end the packet. The game also uses its own packet modes
(0x40-0x5F, 0x80-0xA7: drawn by its own GTE code, draw_model func_80045214); their layouts are
not documented yet, so v1.00 takes the vertex indices from the packet tail when they are in
range and colours them grey, and reports how many packets it could not place. Textures (SHIP.TIM,
UV + texture page) come in a later version; textured faces use their packet colour or grey.
The output holds the game's models: keep it on your own machines, never commit or share it.

usage: n2o_tmd.py [--disc CUE] [--objects 2,4|all] OUTDIR   -> OUTDIR/objNNN.glb
       (1 unit = 1 m at 512 game units per 2 m, the tube exporter's scale)"""
import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "trm"))
sys.path.insert(0, str(ROOT / "tools" / "remake"))
import n2o_tubes                       # noqa: E402
from n2o_tube_mesh import UNIT, write_glb   # noqa: E402

GREY = (0.6, 0.6, 0.6, 1.0)


def std_layout(mode, flag):
    """(colour words, colours are per vertex, vertex count, has normals) for mode 0x20-0x3F, or None."""
    if mode >> 5 != 1:
        return None
    quad, tex, gouraud = mode & 8, mode & 4, mode & 0x10
    nv = 4 if quad else 3
    lit = not flag & 1
    uv_words = nv if tex else 0
    if lit:
        ncol = nv if flag & 4 else (0 if tex else 1)     # gradation: one colour per vertex
        per_vertex = bool(flag & 4)
    else:
        ncol = nv if gouraud else 1
        per_vertex = bool(gouraud)
    nrm = (nv if gouraud else 1) if lit else 0
    return uv_words, ncol, per_vertex, nv, nrm


def rgb(word):
    return tuple((word >> s & 255) / 255 for s in (0, 8, 16)) + (1.0,)


def vertex_ids(words, nv, nrm):
    """Vertex indices from the packet tail: normals and vertices interleave as u16 halves."""
    half = [h for w in words for h in (w & 0xFFFF, w >> 16)]
    if nrm > 1:                               # n0 v0, n1 v1, ...: odd halves
        tail = half[-2 * nv:]
        return tail[1::2]
    if nrm == 1:                              # n0 v0, v1 v2 (, v3 pad)
        return half[-4:][1:] if nv == 3 else half[-6:][1:5]
    tail = half[-(nv + (nv & 1)):]            # v0 v1, v2 (pad|v3)
    return tail[:nv]


def objects(b):
    _, flags, n = struct.unpack_from("<III", b, 0)
    base = 0 if flags else 12
    for k in range(n):
        vt, nvert, _, _, pt, nprim, _ = struct.unpack_from("<IIIIIIi", b, 12 + 28 * k)
        verts = [struct.unpack_from("<3h", b, base + vt + 8 * i) for i in range(nvert)]
        prims, o = [], base + pt
        for _ in range(nprim):
            _, ilen, flag, mode = struct.unpack_from("<BBBB", b, o)
            prims.append((mode, flag, struct.unpack_from(f"<{ilen}I", b, o + 4)))
            o += 4 + 4 * ilen
        yield verts, prims


def triangles(verts, prims):
    pts, cols, skipped = [], [], 0
    for mode, flag, words in prims:
        lay = std_layout(mode, flag)
        if lay:
            uvw, ncol, per_vertex, nv, nrm = lay
            colours = [rgb(w) for w in words[uvw:uvw + ncol]] or [GREY]
        elif mode >> 5 in (4, 5):             # game modes: tri/quad by the standard bits
            nv, nrm, colours, per_vertex = (4 if mode & 8 else 3), (0 if flag & 1 else 3), [GREY], False
        else:
            skipped += 1
            continue
        ids = vertex_ids(words, nv, nrm)
        if len(ids) != nv or max(ids) >= len(verts):
            skipped += 1
            continue
        corner = [verts[i] for i in ids]
        order = ((0, 1, 2), (1, 3, 2)) if nv == 4 else ((0, 1, 2),)   # PSX quads are Z-ordered
        for tri in order:
            for t in tri:
                x, y, z = corner[t]
                pts.append((x * UNIT, -y * UNIT, z * UNIT))           # PSX y is down
                cols.append(colours[t] if per_vertex and len(colours) == nv else colours[0])
    return pts, cols, skipped


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--disc", type=Path)
    ap.add_argument("--objects", default="all")
    ap.add_argument("out", type=Path)
    a = ap.parse_args()
    if a.disc:
        disc = a.disc
    else:
        sys.path.insert(0, str(ROOT / "tools" / "tube_editor"))
        from n2o_tube_editor import disc_path
        disc = disc_path()
    objs = list(objects(n2o_tubes.read_disc_file(disc, "SHIP.TMD")))
    pick = range(len(objs)) if a.objects == "all" else [int(v) for v in a.objects.split(",")]
    a.out.mkdir(parents=True, exist_ok=True)
    for n in pick:
        pts, cols, skipped = triangles(*objs[n])
        if not pts:
            print(f"obj{n:03d}: empty")
            continue
        write_glb(a.out / f"obj{n:03d}.glb", pts, cols)
        print(f"obj{n:03d}: {len(pts) // 3} triangles" + (f", {skipped} packets skipped" if skipped else ""))


if __name__ == "__main__":
    main()
