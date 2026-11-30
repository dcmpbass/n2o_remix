#!/usr/bin/env python3
"""n2o_smoke.py v1.04 -- release smoke test for N2O Remixed.

Copies the build into a throwaway folder (stock settings: every mod off, PGXP off, no player settings,
fresh memory cards, so your own setup is never touched and every build is judged the same way), boots it headless, and drives it from the
title screen into tube 1 with a frame-locked input script (the debug port's input
route: presses land on exact game frames, so host speed does not matter). At each
checkpoint it saves a screenshot and the runtime's frame fingerprint (a rolling hash of
every guest memory write up to that exact frame). The boot is deterministic: two runs of
the same build and disc give identical fingerprints at every frame.

Hard failures: the game exits, freezes (frame counter stops), or misses a checkpoint.
Fingerprint check: with a baseline recorded (--record) on a known-good build, later runs
report each checkpoint as same / different. A difference is not a failure by itself
(a different disc revision or a deliberate engine change also moves it); look at the
screenshots.

Needs only Python 3.11+ and rsync (no PySide6), so it runs on headless machines too.

usage: n2o_smoke.py [--build DIR] [--disc CUE] [--out DIR] [--record] [--keep]
--disc defaults to the disc in the build's game.toml (the launcher sets it).
"""
import argparse
import json
import os
import re
import shutil
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
BASELINE = HERE / "baseline.json"
EXE = "N2O_Remixed"
PORT = 4376
IDLE = 0xFFFF
BUTTON_BITS = {"start": 3, "cross": 14}
HOLD = 4                       # frames a press is held
# Build-system output and per-player state left out of the throwaway copy. The overlay
# capture store and its compiled cache grow as you play and change guest timing, so a
# well-played build and a fresh one would not compare equal with them.
EXCLUDE = ("_deps", "CMakeFiles", "build.ninja", ".ninja_*", "CMakeCache.txt", "*.cmake",
           "*.a", "memcards", "mods/state.toml*", "mods/tubes-cache", "N2O_Recompiled*",
           "cache", "overlay_captures.json*", "settings.toml")   # player settings (e.g. view width)

# (game frame, button) presses from power-on, mapped on the stock US disc (SLUS-00637):
# attract "press X" -> main menu -> one player -> ship confirm -> level 1 start ->
# clear the tube tutorial popup -> clear the yellow beetle popup.
PRESSES = [(3700, "cross"), (4000, "cross"), (4300, "cross"), (4600, "cross"),
           (4900, "cross"), (5150, "cross")]
# (name, game frame) checkpoints and what the screenshot should show.
CHECKPOINTS = [("attract", 3650),        # attract demo, "press X to start"
               ("main_menu", 3950),      # main menu, "one player game"
               ("ship_select", 4250),    # "player one select tunnel runner"
               ("level_select", 4550),   # "select start level", #1
               ("tube_tutorial", 4850),  # tube 1, "The tunnel is a continuous loop..." popup
               ("beetle_popup", 5100),   # first enemy spawned: yellow beetle help popup
               ("tube_play", 6500)]      # tube 1 in play


def send(obj):
    with socket.create_connection(("127.0.0.1", PORT), timeout=30) as s:
        s.sendall((json.dumps(obj) + "\n").encode())
        buf = b""
        while not buf.endswith(b"\n"):
            chunk = s.recv(1 << 20)
            if not chunk:
                break
            buf += chunk
    return json.loads(buf)


def route_steps():
    """Input-route steps (frames, pad word) starting at the first press."""
    steps, frame = [], PRESSES[0][0]
    for at, button in PRESSES:
        if at > frame:
            steps.append((at - frame, IDLE))
        steps.append((HOLD, IDLE & ~(1 << BUTTON_BITS[button])))
        frame = at + HOLD
    return steps


def make_sandbox(build: Path) -> Path:
    box = Path(tempfile.mkdtemp(prefix="n2o-smoke-"))
    cmd = ["rsync", "-a"] + [f"--exclude={e}" for e in EXCLUDE] + [f"{build}/", f"{box}/"]
    subprocess.run(cmd, check=True)
    # An empty mod selection (what the launcher writes with nothing enabled): the stock game.
    (box / "mods").mkdir(exist_ok=True)
    (box / "mods" / "state.toml").write_text("format_version = 2\n")
    toml = box / "game.toml"               # PGXP changes guest writes, so the fingerprint too
    toml.write_text(re.sub(r"^(geometry_correction|perspective_texturing) = true$", r"\1 = false",
                           toml.read_text(), flags=re.M))
    (box / "memcards").mkdir()
    return box


def configured_disc(build: Path):
    """The disc path in the build's game.toml, or None when it is unset."""
    import tomllib
    disc = tomllib.loads((build / "game.toml").read_text()).get("game", {}).get("disc", "")
    return Path(disc) if disc else None


def wait_port(proc, timeout=90):
    end = time.time() + timeout
    while time.time() < end:
        if proc.poll() is not None:
            return False
        try:
            socket.create_connection(("127.0.0.1", PORT), timeout=2).close()
            return True
        except OSError:
            time.sleep(1)
    return False


def wait_frame(proc, target):
    """Block until the game reaches target frame; returns an error string or None."""
    last, still_since = -1, time.time()
    while True:
        if proc.poll() is not None:
            return f"game exited (code {proc.returncode})"
        frame = send({"cmd": "frame"})["frame"]
        if frame >= target:
            return None
        if frame != last:
            last, still_since = frame, time.time()
        elif time.time() - still_since > 20:
            return f"frozen at frame {frame}"
        time.sleep(0.5)


def fingerprint(frame):
    """Rolling guest-write hash at exactly this frame (from the runtime's fingerprint ring)."""
    e = send({"cmd": "frame_fingerprint", "frame_lo": frame, "frame_hi": frame, "count": 1})["entries"]
    return e[0]["wr"][2:] if e else None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--build", type=Path, default=REPO / "build-release")
    ap.add_argument("--disc", type=Path, help="your .cue (default: the one in the build's game.toml)")
    ap.add_argument("--out", type=Path, default=REPO / "smoke-out")
    ap.add_argument("--record", action="store_true", help="save this run's hashes as the baseline")
    ap.add_argument("--keep", action="store_true", help="keep the throwaway build copy")
    a = ap.parse_args()
    a.out = a.out.resolve()        # the game runs in the sandbox, so paths it gets must be absolute
    if not (a.build / EXE).exists():
        sys.exit(f"no {EXE} in {a.build}")
    disc = a.disc.resolve() if a.disc else configured_disc(a.build)
    if not disc or not disc.exists():
        sys.exit("no disc: pass --disc /path/to/your.cue (or pick it once in the launcher)")
    a.out.mkdir(parents=True, exist_ok=True)
    box = make_sandbox(a.build)
    log = open(a.out / "game.log", "w")
    env = dict(os.environ)
    if sys.platform.startswith("linux") and not (env.get("DISPLAY") or env.get("WAYLAND_DISPLAY")):
        env.setdefault("SDL_VIDEO_DRIVER", "dummy")   # no display server (a headless box)
    proc = subprocess.Popen(["nice", "-n", "10", f"./{EXE}", "--headless", "--no-launcher",
                             "--debug-port", str(PORT), "--memcard-dir", str(box / "memcards"),
                             "--disc", str(disc)],
                            cwd=box, env=env, stdout=log, stderr=subprocess.STDOUT)
    results, failure = {}, None
    try:
        if not wait_port(proc):
            failure = "debug port never opened (see game.log)"
        else:
            send({"cmd": "input_route_clear"})
            for frames, buttons in route_steps():
                send({"cmd": "input_route_append", "frames": frames, "buttons": buttons})
            r = send({"cmd": "input_route_start", "at_frame": PRESSES[0][0]})
            if not r.get("ok"):
                failure = f"input route refused: {r}"
            for name, frame in CHECKPOINTS:
                if failure:
                    break
                failure = wait_frame(proc, frame)
                if failure:
                    failure = f"{name}: {failure}"
                    break
                send({"cmd": "screenshot", "path": str(a.out / f"{name}.png")})
                results[name] = fingerprint(frame)
    finally:
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=30)
            except subprocess.TimeoutExpired:
                proc.kill()
        log.close()
        if not a.keep:
            shutil.rmtree(box, ignore_errors=True)

    base = json.loads(BASELINE.read_text()) if BASELINE.exists() else {}
    for name, h in results.items():
        verdict = "no baseline" if name not in base else "same" if base[name] == h else "DIFFERENT"
        print(f"{name:13s} ok   fp {h}  {verdict}")
    if a.record and not failure:
        BASELINE.write_text(json.dumps(results, indent=1) + "\n")
        print(f"baseline recorded: {BASELINE}")
    print(f"screenshots: {a.out}")
    if failure:
        print(f"FAIL: {failure}")
        sys.exit(1)
    print("PASS")


if __name__ == "__main__":
    main()
