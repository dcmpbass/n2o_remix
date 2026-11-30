#!/usr/bin/env python3
"""n2o_tubes.py v1.08 -- N2O tube transforms: read PSXMAP.TRM off the player's disc,
reshape every tube, rebuild the archive for the n2o.tubes plugin.
v1.08: ENEMY_NAMES covers 16 classes (15 and 20 unproven: their popups name nothing).
v1.07: generate_pack() takes the editor's theme and intensity (defaults unchanged).
ENEMY_NAMES: enemy classes named from the game's own help popups.
v1.06: generate_pack(): all 30 levels and the enemy mixes from one seed (the tube
editor's "Generate all 30" with its default settings), for the launcher's random tubes.
v1.05: enemy class tables (from N2O.EXE on the disc) and an enemy-mix generator.
v1.04: colour patterns (periodic, so rings still repeat and compress); panel tile
map (texture number -> tile pair via the UV table's palette coordinates).
v1.03: wall texture tiles: decode, and import an image as a tile (16 colours).
v1.02: colour themes in 3 gradient steps (fits with n2o_trm v1.04).
v1.01: Level model (segments, shapes, panels) and a seeded generator (path, shapes,
colour themes) for the tube editor.

Level layout (level_parse, func_80022E68; offsets from the tube section T = u32 at +8):
  T+0       u32 segment count (192 or 256)
  T+4       16 cross-section shapes x 16 points, (s8 x, s8 y), y down; the game
            scales them by 8. Point order = lane order around the tube.
  T+0x1608  8-byte segment records: bytes 0/1/2 = signed turn (yaw, pitch, roll x2)
            per segment, divided down by a per-level shift in the game; byte 3 =
            blend value (kept); byte 4 = shape A (low nibble) morphing to shape B
            (high nibble).
  then      per segment 16 wall panels x 8 bytes: R, G, B, flag (0x80 = hidden,
            bonus tracks), texture tile, tile orientation 0-3, 0, 0.
  then      the textures: TIMs at the u32 offset in header +16. Wall tiles come in
            pairs, a 64x31 4bpp tile and its 32x14 distant version, each with its
            own 16-colour palette; a small 16bpp table ends the list.
Archive entries 0-14 are the tubes, 15-29 the matching bonus tracks (open profiles).
Used by the launcher's Tubes presets and by the tube editor.

usage: n2o_tubes.py DISC.cue|TRACK.bin OUT.TRM [--path original|straight|twisty]
                                               [--shape original|round|narrow|wide]
"""
import argparse
import math
import random
import re
import struct
from pathlib import Path

import n2o_trm

PATHS = (("original", "Original"), ("straight", "Straight"), ("twisty", "Twisty (bends x2)"))
SHAPES = (("original", "Original"), ("round", "Round"), ("narrow", "Narrow"), ("wide", "Wide"))
SHAPE_SCALE = {"narrow": 0.75, "wide": 1.2}
SECTOR, USER_OFS, USER_LEN = 2352, 24, 2048   # raw Mode 2 Form 1 sectors


def data_track(disc: Path) -> Path:
    """A .cue's first FILE (the data track), or a raw .bin itself."""
    if disc.suffix.lower() != ".cue":
        return disc
    m = re.search(r'^\s*FILE\s+"([^"]+)"', disc.read_text(errors="replace"), re.M | re.I)
    if not m:
        raise ValueError(f"{disc.name}: no FILE line")
    return disc.parent / m.group(1)


def read_disc_file(disc: Path, name: str) -> bytes:
    """One root-directory file from a raw 2352-byte-sector disc image."""
    with open(data_track(Path(disc)), "rb") as img:
        def sectors(lba, count):
            out = bytearray()
            for i in range(count):
                img.seek((lba + i) * SECTOR + USER_OFS)
                out += img.read(USER_LEN)
            return bytes(out)
        root = sectors(16, 1)[156:190]
        lba, size = struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0]
        d = sectors(lba, (size + USER_LEN - 1) // USER_LEN)
        o = 0
        while o < len(d):
            if d[o] == 0:                          # records never span sectors
                o = (o // USER_LEN + 1) * USER_LEN
                continue
            flba, fsize = struct.unpack_from("<I", d, o + 2)[0], struct.unpack_from("<I", d, o + 10)[0]
            if d[o + 33:o + 33 + d[o + 32]].decode("latin1").split(";")[0] == name:
                return sectors(flba, (fsize + USER_LEN - 1) // USER_LEN)[:fsize]
            o += d[o]
    raise FileNotFoundError(f"{name} not on the disc")


def clamp8(v):
    return max(-127, min(127, round(v)))


def reshape(level: bytes, path: str, shape: str) -> bytes:
    b = bytearray(level)
    t = struct.unpack_from("<I", b, 8)[0]
    count = struct.unpack_from("<i", b, t)[0]
    for k in range(count):
        o = t + 0x1608 + 8 * k
        for j in (0, 1):
            v = struct.unpack_from("b", b, o + j)[0]
            if path == "straight":
                v = 0
            elif path == "twisty":
                v = clamp8(v * 2)
            struct.pack_into("b", b, o + j, v)
    for s in range(16):
        o = t + 4 + 32 * s
        pts = [struct.unpack_from("bb", b, o + 2 * i) for i in range(16)]
        if shape == "round":
            cx, cy = sum(p[0] for p in pts) / 16, sum(p[1] for p in pts) / 16
            r = sum(math.hypot(x - cx, y - cy) for x, y in pts) / 16
            pts = [(cx + r * math.cos(a), cy + r * math.sin(a))
                   for a in (math.atan2(y - cy, x - cx) for x, y in pts)]
        elif shape in SHAPE_SCALE:
            pts = [(x * SHAPE_SCALE[shape], y * SHAPE_SCALE[shape]) for x, y in pts]
        for i, (x, y) in enumerate(pts):
            struct.pack_into("bb", b, o + 2 * i, clamp8(x), clamp8(y))
    return bytes(b)


def unpack_levels(trm: bytes):
    return [n2o_trm.decompress(trm, off) for _, off, _ in n2o_trm.levels(trm)]


def pack_levels(levels) -> bytes:
    out = n2o_trm.build_trm([n2o_trm.pack(bytes(d)) for d in levels])
    if len(out) > n2o_trm.TRM_BUFFER:
        raise ValueError(f"rebuilt archive is {len(out)} bytes, over the game's "
                         f"{n2o_trm.TRM_BUFFER}-byte buffer")
    return out


def build(trm: bytes, path: str, shape: str) -> bytes:
    return pack_levels([reshape(d, path, shape) for d in unpack_levels(trm)])


class Level:
    """Editable view of one unpacked level (a bytearray, edited in place)."""

    def __init__(self, data: bytes):
        self.data = bytearray(data)
        self.t = struct.unpack_from("<I", self.data, 8)[0]
        self.count = struct.unpack_from("<i", self.data, self.t)[0]
        self.seg0 = self.t + 0x1608
        self.panel0 = self.seg0 + 8 * self.count

    def point(self, shape, i):
        return struct.unpack_from("bb", self.data, self.t + 4 + 32 * shape + 2 * i)

    def set_point(self, shape, i, x, y):
        struct.pack_into("bb", self.data, self.t + 4 + 32 * shape + 2 * i, clamp8(x), clamp8(y))

    def shape(self, s):
        return [self.point(s, i) for i in range(16)]

    def turn(self, k):
        return struct.unpack_from("bbb", self.data, self.seg0 + 8 * k)

    def set_turn(self, k, yaw, pitch, roll):
        struct.pack_into("bbb", self.data, self.seg0 + 8 * k, clamp8(yaw), clamp8(pitch), clamp8(roll))

    def shapes_of(self, k):
        v = self.data[self.seg0 + 8 * k + 4]
        return v & 0xF, v >> 4

    def set_shapes_of(self, k, a, b):
        self.data[self.seg0 + 8 * k + 4] = (a & 0xF) | (b & 0xF) << 4

    def panel(self, k, i):
        o = self.panel0 + 128 * k + 8 * i
        return tuple(self.data[o:o + 3]), self.data[o + 3]

    def set_colour(self, k, i, rgb):
        o = self.panel0 + 128 * k + 8 * i
        self.data[o:o + 3] = bytes(max(0, min(255, round(c))) for c in rgb)

    def tex_of(self, k, i):
        o = self.panel0 + 128 * k + 8 * i
        return self.data[o + 4], self.data[o + 5]

    def set_tex(self, k, i, tex, orient=None):
        o = self.panel0 + 128 * k + 8 * i
        self.data[o + 4] = tex
        if orient is not None:
            self.data[o + 5] = orient & 3

    def max_turn(self):
        return [max(1, max(abs(self.turn(k)[j]) for k in range(self.count))) for j in range(3)]


class Tile:
    """A 4bpp TIM inside a level: palette and pixel offsets, size in pixels."""

    def __init__(self, clut, img, w, h):
        self.clut, self.img, self.w, self.h = clut, img, w, h


def tiles(level: Level):
    """[(big, small)] wall tile pairs, in file order."""
    b = level.data
    o = struct.unpack_from("<I", b, 16)[0]
    found = []
    while o + 8 <= len(b) and struct.unpack_from("<I", b, o)[0] == 0x10:
        flags = struct.unpack_from("<I", b, o + 4)[0]
        p, clut = o + 8, None
        if flags & 8:
            clut = p + 12
            p += struct.unpack_from("<I", b, p)[0]
        size, _, _, w16, h = struct.unpack_from("<IHHHH", b, p)
        if flags & 7 == 0 and clut is not None:
            found.append(Tile(clut, p + 12, w16 * 4, h))
        o = p + size
    return [(found[i], found[i + 1]) for i in range(0, len(found) - 1, 2)
            if found[i].w > found[i + 1].w]


def tex_tiles(level: Level):
    """{texture number: tile pair index}: entry n of the near UV table (T+0x204, 8 bytes
    each) names its palette in VRAM (clut id in the top half of word 1), which is
    the palette of exactly one big tile."""
    by_clut = {}
    for i, (big, _) in enumerate(tiles(level)):
        cx, cy = struct.unpack_from("<HH", level.data, big.clut - 8)
        by_clut[(cx, cy)] = i
    out = {}
    for n in range(64):
        a, b = struct.unpack_from("<II", level.data, level.t + 0x204 + 8 * n)
        if a or b:
            clut = b >> 16
            pair = by_clut.get(((clut & 0x3F) * 16, clut >> 6))
            if pair is not None:
                out[n] = pair
    return out


def rgb555(v):
    return ((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31)


def decode_tile(level: Level, tile: Tile):
    """Rows of (r, g, b); palette entry 0x0000 (PS1 transparent) reads as None."""
    b = level.data
    pal = [struct.unpack_from("<H", b, tile.clut + 2 * i)[0] for i in range(16)]
    rows = []
    for y in range(tile.h):
        row = []
        for x in range(tile.w):
            v = b[tile.img + y * tile.w // 2 + x // 2] >> (4 * (x & 1)) & 15
            row.append(None if pal[v] == 0 else rgb555(pal[v]))
        rows.append(row)
    return rows


def quantize(pixels, n=16):
    """Median-cut palette of n colours for a list of (r, g, b)."""
    boxes = [list(pixels)]
    while len(boxes) < n:
        boxes.sort(key=lambda bx: max(max(p[c] for p in bx) - min(p[c] for p in bx) for c in range(3))
                   if len(bx) > 1 else -1)
        box = boxes.pop()
        if len(box) < 2:
            boxes.append(box)
            break
        c = max(range(3), key=lambda c: max(p[c] for p in box) - min(p[c] for p in box))
        box.sort(key=lambda p: p[c])
        boxes += [box[:len(box) // 2], box[len(box) // 2:]]
    pal = [tuple(sum(p[c] for p in bx) // len(bx) for c in range(3)) for bx in boxes]
    return pal + [pal[-1]] * (n - len(pal))


def encode_tile(level: Level, tile: Tile, rows, palette):
    """Writes rows of (r, g, b) (tile.w x tile.h) with the given 16-colour palette."""
    words = []
    for r, g, bl in palette:
        v = r * 31 // 255 | (g * 31 // 255) << 5 | (bl * 31 // 255) << 10
        words.append(v or 0x8000)          # 0x0000 would be transparent: use opaque black
    for i, v in enumerate(words):
        struct.pack_into("<H", level.data, tile.clut + 2 * i, v)
    for y in range(tile.h):
        for x in range(0, tile.w, 2):
            lo, hi = (min(range(16), key=lambda i, p=rows[y][x + d]:
                          sum((p[c] - palette[i][c]) ** 2 for c in range(3))) for d in (0, 1))
            level.data[tile.img + y * tile.w // 2 + x // 2] = lo | hi << 4


# Enemy spawner (func_800321F0): stage = tube 0-14, or 15-29 for the second lap; each
# spawn picks one of the stage's 16 class bytes at random, so repeats = weight.
EXE_LOAD, EXE_HEADER = 0x80021500, 0x800
ENEMY_TABLES = 0x8008EFC0
STAGES = 30
ENEMY_CLASSES = {  # class -> pool object type it spawns (10, 14 and 18 spawn nothing)
    0: 0x09, 1: 0x0D, 2: 0x0C, 3: 0x37, 4: 0x17, 5: 0x11, 6: 0x13, 7: 0x10, 8: 0x16, 9: 0x19,
    10: None, 11: 0x12, 12: 0x18, 13: 0x14, 15: 0x1D, 16: 0x2B, 17: 0x1B, 19: 0x2E, 20: 0x20}
EMPTY_CLASS = 10
ENEMY_NAMES = {  # only classes the game's own help popup named in a probe run
    0: "yellow beetle", 1: "cocoon", 2: "scorpion", 3: "butterfly", 4: "ants", 5: "mosquito",
    6: "black widow", 7: "wasp", 8: "tarantula", 9: "fly", 11: "Colorado beetle", 12: "termite",
    13: "ladybug", 16: "caterpillar", 17: "wood louse", 19: "firefly"}


def read_enemy_tables(disc: Path) -> bytearray:
    exe = read_disc_file(disc, "N2O.EXE")
    o = EXE_HEADER + ENEMY_TABLES - EXE_LOAD
    return bytearray(exe[o:o + 16 * STAGES])


def gen_enemies(tables: bytearray, tube: int, rng, intensity=1.0):
    """New lap-1 and lap-2 mixes for a tube, drawn from the classes of nearby stock
    tubes (more intensity reaches further ahead); lap 2 adds class 12 like the game."""
    reach = round(2 + 3 * intensity)
    pool = [c for s in range(max(0, tube - 2), min(15, tube + reach))
            for c in tables[16 * s:16 * s + 16] if c != EMPTY_CLASS]
    lap1 = [rng.choice(pool) for _ in range(16)]
    tables[16 * tube:16 * tube + 16] = bytes(lap1)
    tables[16 * (tube + 15):16 * (tube + 16)] = bytes(12 if i % 4 == 1 else c for i, c in enumerate(lap1))


THEMES = {  # name -> colours blended along the tube
    "Neon": ((255, 40, 200), (40, 220, 255), (120, 255, 60)),
    "Lava": ((255, 60, 0), (255, 190, 40), (120, 0, 0)),
    "Ice": ((200, 240, 255), (60, 140, 255), (255, 255, 255)),
    "Toxic": ((90, 255, 30), (20, 90, 10), (230, 255, 60)),
    "Synthwave": ((255, 60, 150), (90, 40, 255), (255, 150, 40)),
    "Gold": ((255, 215, 90), (140, 90, 20), (255, 245, 200)),
    "Mono": ((235, 235, 235), (90, 90, 90), (180, 180, 180)),
}


COLOUR_BANDS = 3  # gradient steps (3 = four colours); each extra step costs ~10 KB of the 512 KB buffer


def smooth_wave(rng, n, octaves=3):
    """A seamless (the tube loops) smooth random curve in -1..1 over n segments."""
    terms = [(rng.randint(1, 3 + 3 * o), rng.uniform(0, 2 * math.pi), rng.uniform(0.4, 1.0) / (o + 1))
             for o in range(octaves)]
    total = sum(a for _, _, a in terms)
    return [sum(a * math.sin(2 * math.pi * f * k / n + ph) for f, ph, a in terms) / total for k in range(n)]


def gen_path(level: Level, rng, intensity=1.0):
    peak = level.max_turn()
    waves = [smooth_wave(rng, level.count) for _ in range(3)]
    for k in range(level.count):
        level.set_turn(k, *(waves[j][k] * peak[j] * intensity for j in range(3)))


def gen_shapes(level: Level, rng, variety=1.0):
    """16 new closed cross-sections (superellipse / lobed / flat-floor), same point angles
    and mean size as the originals, then runs of segments morphing between them."""
    for s in range(16):
        pts = level.shape(s)
        cx, cy = sum(p[0] for p in pts) / 16, sum(p[1] for p in pts) / 16
        r = sum(math.hypot(x - cx, y - cy) for x, y in pts) / 16
        expo = rng.uniform(2.0, 2.0 + 3.0 * variety)
        aspect = 1 + rng.uniform(-0.25, 0.25) * variety
        lobes, depth = rng.randint(3, 8), rng.uniform(0, 0.18) * variety * (rng.random() < 0.4)
        floor = rng.random() < 0.5 * variety
        for i, (x, y) in enumerate(pts):
            a = math.atan2(y - cy, x - cx)
            c, sn = math.cos(a), math.sin(a)
            rr = r * (1 + depth * math.cos(lobes * a)) / (abs(c) ** expo + abs(sn) ** expo) ** (1 / expo)
            px, py = cx + rr * c * aspect, cy + rr * sn / aspect
            if floor:
                py = min(py, cy + r * 0.8)
            level.set_point(s, i, px, py)
    k, cur = 0, rng.randrange(16)
    while k < level.count:
        run, nxt = rng.randint(12, 40), rng.randrange(16)
        for j in range(k, min(k + run, level.count)):
            level.set_shapes_of(j, cur, cur)
        if k + run < level.count:
            level.set_shapes_of(k + run - 1, cur, nxt)
        k, cur = k + run, nxt


PATTERNS = ("Random", "Plain", "Stripes", "Checker", "Spiral", "Rings")


def pattern_shade(pattern, k, i, n):
    """Brightness factor for panel i of ring k; periodic in k so rings repeat."""
    if pattern == "Stripes":
        return 0.55 if (i * n // 16) % 2 else 1.0
    if pattern == "Checker":
        return 0.55 if (i * n // 16 + k // 2) % 2 else 1.0
    if pattern == "Spiral":
        return 0.5 if ((i + k // 2) % 16) * n // 16 % 2 else 1.0
    if pattern == "Rings":
        return 1.6 if k % (2 * n) == 0 else 1.0
    return 1.0


def gen_colours(level: Level, rng, theme="Random", pattern="Random"):
    """Theme colours along the tube in COLOUR_BANDS steps, keeping the original baked
    light/dark pattern (smooth per-ring gradients do not compress into the buffer)."""
    cols = THEMES[theme] if theme in THEMES else tuple(
        tuple(rng.randint(0, 255) for _ in range(3)) for _ in range(3))
    wave = smooth_wave(rng, level.count, 2)
    if pattern not in PATTERNS[1:]:
        pattern = rng.choice(PATTERNS[1:])
    n = rng.choice((2, 4, 8))
    bands = 1 if pattern in ("Checker", "Spiral") else COLOUR_BANDS  # ring-period patterns cost more
    lum = [[sum(level.panel(k, i)[0]) / 3 for i in range(16)] for k in range(level.count)]
    mean = max(1.0, sum(map(sum, lum)) / (16 * level.count))
    for k in range(level.count):
        t = round((wave[k] + 1) / 2 * bands) / bands * (len(cols) - 1)
        a, b = cols[int(t)], cols[min(int(t) + 1, len(cols) - 1)]
        base = [a[c] + (b[c] - a[c]) * (t - int(t)) for c in range(3)]
        for i in range(16):
            shade = min(2.0, lum[k][i] / mean) * pattern_shade(pattern, k, i, n)
            level.set_colour(k, i, [c * shade for c in base])


def generate(level: Level, rng, path=True, shapes=True, colours=True, theme="Random",
             intensity=1.0, bonus=False, pattern="Random"):
    if path:
        gen_path(level, rng, intensity)
    if shapes and not bonus:   # bonus tracks keep their open profiles
        gen_shapes(level, rng, intensity)
    if colours:
        gen_colours(level, rng, theme, pattern)


def generate_pack(trm: bytes, tables: bytes, seed: int, theme="Random", intensity=1.0):
    """Every level and both laps' enemy mixes from one seed; returns (archive, tables).
    Same per-level seeding and order as the tube editor's "Generate all 30"."""
    levels = [Level(d) for d in unpack_levels(trm)]
    tables = bytearray(tables)
    for row, level in enumerate(levels):
        rng = random.Random(seed * 31 + row)
        if row < 15:
            gen_enemies(tables, row, rng, intensity)
        generate(level, rng, theme=theme, intensity=intensity, bonus=row >= 15)
    return pack_levels([level.data for level in levels]), bytes(tables)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("disc", type=Path)
    ap.add_argument("out", type=Path)
    ap.add_argument("--path", default="original", choices=[p for p, _ in PATHS])
    ap.add_argument("--shape", default="original", choices=[s for s, _ in SHAPES])
    a = ap.parse_args()
    a.out.write_bytes(build(read_disc_file(a.disc, "PSXMAP.TRM"), a.path, a.shape))
    print(f"wrote {a.out}: {a.out.stat().st_size} bytes")


if __name__ == "__main__":
    main()
