#!/usr/bin/env python3
"""n2o_trm.py v1.04 -- unpack/repack N2O's PSXMAP.TRM level archive.
v1.04: pack uses every opcode (byte/16-bit delta runs, pair repeats) with lazy
matching: the stock archive repacks to 443 KB (game: 436 KB; v1.02: 474 KB).
v1.03: archives are padded to a multiple of 4 bytes: the game checks PSXMAP.TRM
against CHECKSUM.BIN (word count + 32-bit word sum), which the n2o.tubes plugin
rewrites for a rebuilt archive.
v1.02: pack is a greedy LZ encoder for the game's own opcodes (copies + byte
runs), so a rebuilt archive fits the game's 0x7D000-byte load buffer.
v1.01: pack, build_trm, and the "pack" / "check" commands.

PSXMAP.TRM = 30 (offset, size) little-endian u32 pairs, one per level, then the
level blocks. Each block is compressed with the game's byte-oriented LZ/RLE/delta
coder (func_8008DAEC, ported 1:1 below; dispatch on the control byte's high
nibble via the jump table at 0x8008D9F8). The game unpacks the chosen level to
game block + 0x17C64 at level start (func_800234E8).

Verified 2026-11-22: level 0 unpacked here matches the game's own RAM copy
byte for byte outside the regions the game edits in place at runtime.

usage: n2o_trm.py unpack PSXMAP.TRM OUTDIR   -> OUTDIR/level00.bin ... level29.bin
       n2o_trm.py pack   INDIR OUT.TRM       <- INDIR/level00.bin ... level29.bin
       n2o_trm.py check  PSXMAP.TRM          round-trip every level through pack
"""
import struct
import sys
from pathlib import Path

LEVELS = 30


def decompress(src: bytes, pos: int = 0) -> bytes:
    out = bytearray()
    while True:
        op = src[pos]
        hi = op & 0xF0
        if hi < 0x40:                          # literal run (0 = end of stream)
            if op == 0:
                return bytes(out)
            n = op & 0x3F
            out += src[pos + 1:pos + 1 + n]
            pos += 1 + n
        elif hi == 0x40:                       # byte delta run
            step = (out[-1] - out[-2]) & 0xFF
            v = out[-1]
            for _ in range((op & 0xF) + 3):
                v = (v + step) & 0xFF
                out.append(v)
            pos += 1
        elif hi == 0x50:                       # 16-bit delta run
            a = out[-4] | out[-3] << 8
            v = out[-2] | out[-1] << 8
            step = (v - a) & 0xFFFFFFFF
            for _ in range((op & 0xF) + 2):
                v = (v + step) & 0xFFFFFFFF
                out += bytes((v & 0xFF, (v >> 8) & 0xFF))
            pos += 1
        elif hi == 0x60:                       # repeat last byte
            out += bytes([out[-1]]) * ((op & 0xF) + 3)
            pos += 1
        elif hi == 0x70:                       # repeat last two bytes
            pair = bytes(out[-2:])
            out += pair * ((op & 0xF) + 2)
            pos += 1
        elif hi < 0xC0:                        # short copy: 3 bytes, distance op & 0x3F
            s = len(out) - (op & 0x3F) - 3
            out += bytes(out[s:s + 3])
            pos += 1
        elif hi < 0xE0:                        # medium copy: 10-bit distance, 4..11 bytes
            n = ((op & 0x1C) >> 2) + 4
            s = len(out) - (((op & 3) << 8) | src[pos + 1]) - 3
            for i in range(n):
                out.append(out[s + i])
            pos += 2
        else:                                  # long copy: 13-bit distance, 5..260 bytes
            dist = ((op << 8) | src[pos + 1]) & 0x1FFF
            n = src[pos + 2] + 5
            s = len(out) - dist - 3
            for i in range(n):
                out.append(out[s + i])
            pos += 3


TRM_BUFFER = 0x7D000   # func_800223B0 loads PSXMAP.TRM into a buffer this size
MIN_DIST, MAX_DIST = 3, 0x1FFF + 3   # every copy reads from at least 3 bytes back
CHAIN = 64


def _options(data, pos, heads):
    """(length, encoded op) candidates at pos; each decodes from data[:pos] alone."""
    n, out = len(data), []
    if pos >= 1:                                   # repeat last byte
        r = 0
        while r < 18 and pos + r < n and data[pos + r] == data[pos - 1]:
            r += 1
        if r >= 3:
            out.append((r, bytes([0x60 | (r - 3)])))
    if pos >= 2:
        step = (data[pos - 1] - data[pos - 2]) & 0xFF
        if step:                                   # byte delta run
            v, r = data[pos - 1], 0
            while r < 18 and pos + r < n and data[pos + r] == (v + step * (r + 1)) & 0xFF:
                r += 1
            if r >= 3:
                out.append((r, bytes([0x40 | (r - 3)])))
        r = 0                                      # repeat last two bytes
        while r < 34 and pos + r < n and data[pos + r] == data[pos - 2 + (r % 2)]:
            r += 1
        r &= ~1
        if r >= 4:
            out.append((r, bytes([0x70 | (r // 2 - 2)])))
    if pos >= 4:                                   # 16-bit delta run
        a = data[pos - 4] | data[pos - 3] << 8
        v = data[pos - 2] | data[pos - 1] << 8
        step, r = (v - a) & 0xFFFFFFFF, 0
        while r < 17 and pos + 2 * r + 1 < n:
            v = (v + step) & 0xFFFFFFFF
            if data[pos + 2 * r] != v & 0xFF or data[pos + 2 * r + 1] != (v >> 8) & 0xFF:
                break
            r += 1
        if r >= 2 and step & 0xFFFF:
            out.append((2 * r, bytes([0x50 | (r - 2)])))
    long_, med, short = (0, 0), (0, 0), 0
    for cand in reversed(heads.get(data[pos:pos + 3], [])[-CHAIN:]):
        dist = pos - cand
        if dist < MIN_DIST:
            continue
        if dist > MAX_DIST:
            break
        m = 0
        while m < 260 and pos + m < n and data[cand + m] == data[pos + m]:
            m += 1
        if m > long_[0]:
            long_ = (m, dist)
        if dist - 3 <= 0x3FF and min(m, 11) > med[0]:
            med = (min(m, 11), dist)
        if dist - 3 <= 0x3F and not short:
            short = dist
    m, dist = long_
    if m >= 5:
        out.append((m, bytes((0xE0 | ((dist - 3) >> 8), (dist - 3) & 0xFF, m - 5))))
    m, dist = med
    if m >= 4:
        out.append((m, bytes((0xC0 | ((m - 4) << 2) | ((dist - 3) >> 8), (dist - 3) & 0xFF))))
    if short:
        out.append((3, bytes([0x80 | (short - 3)])))
    return out


def _best(opts):
    """Most bytes saved (covered minus encoded); longer wins ties."""
    return max(opts, key=lambda o: (o[0] - len(o[1]), o[0])) if opts else None


def pack(data: bytes) -> bytes:
    """LZ in the game's format, every opcode, with one-step lazy matching."""
    out, lits, heads = bytearray(), bytearray(), {}

    def flush():
        for i in range(0, len(lits), 0x3F):
            out.append(len(lits[i:i + 0x3F]))
            out.extend(lits[i:i + 0x3F])
        lits.clear()

    def remember(p):
        if p + 3 <= len(data):
            heads.setdefault(data[p:p + 3], []).append(p)

    pos = 0
    while pos < len(data):
        best = _best(_options(data, pos, heads))
        gain = best[0] - len(best[1]) if best else 0
        if gain > 0 and pos + 1 < len(data):
            remember(pos)
            nxt = _best(_options(data, pos + 1, heads))
            heads[data[pos:pos + 3]].pop()
            if nxt and nxt[0] - len(nxt[1]) > gain + 1:
                gain = 0                           # literal now, the better match next
        if gain > 0:
            flush()
            out += best[1]
            step = best[0]
        else:
            lits.append(data[pos])
            step = 1
        for p in range(pos, pos + step):
            remember(p)
        pos += step
    flush()
    out.append(0)
    return bytes(out)


def build_trm(blocks) -> bytes:
    """30 packed blocks -> archive: (offset, size) header, 2-byte aligned blocks."""
    header = bytearray(8 * LEVELS)
    body = bytearray()
    for i, block in enumerate(blocks):
        struct.pack_into("<II", header, 8 * i, len(header) + len(body), len(block))
        body += block
        if len(body) & 1:
            body.append(0)
    body += bytes(-len(body) % 4)
    return bytes(header + body)


def levels(trm: bytes):
    for i in range(LEVELS):
        off, size = struct.unpack_from("<II", trm, 8 * i)
        yield i, off, size


def main():
    cmd, *args = sys.argv[1:]
    if cmd == "unpack":
        trm, outdir = Path(args[0]).read_bytes(), Path(args[1])
        outdir.mkdir(parents=True, exist_ok=True)
        for i, off, size in levels(trm):
            data = decompress(trm, off)
            (outdir / f"level{i:02d}.bin").write_bytes(data)
            print(f"level {i:2d}: {size:6d} bytes packed -> {len(data):6d} unpacked")
    elif cmd == "pack":
        indir = Path(args[0])
        blocks = [pack((indir / f"level{i:02d}.bin").read_bytes()) for i in range(LEVELS)]
        trm = build_trm(blocks)
        if len(trm) > TRM_BUFFER:
            sys.exit(f"{len(trm)} bytes: too big for the game's {TRM_BUFFER}-byte buffer")
        Path(args[1]).write_bytes(trm)
        print(f"wrote {args[1]}: {len(trm)} bytes")
    elif cmd == "check":
        trm = Path(args[0]).read_bytes()
        unpacked = [decompress(trm, off) for _, off, _ in levels(trm)]
        rebuilt = build_trm([pack(d) for d in unpacked])
        ok = all(decompress(rebuilt, off) == unpacked[i] for i, off, _ in levels(rebuilt))
        fits = len(rebuilt) <= TRM_BUFFER
        print(f"round trip {'OK' if ok else 'FAILED'}: original {len(trm)} bytes, rebuilt "
              f"{len(rebuilt)} bytes ({'fits' if fits else 'TOO BIG for'} the {TRM_BUFFER}-byte buffer)")
        sys.exit(0 if ok and fits else 1)
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
