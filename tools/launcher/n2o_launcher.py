#!/usr/bin/env python3
"""n2o_launcher.py v1.14 -- N2O recomp launcher: mod/cheat/graphics toggles, then Play.
v1.14: n2o.vr (stereo 3D / VR) is local-only like n2o.reactive: never part of a netplay match.
v1.13: "N2O Remixed intro movie" checkbox: the n2o.intro boot movie (after Crystal Method's),
enabled when intro/n2o_intro_str.py has built it; never in a netplay match (each player's movie
is built from their own disc, so the packages would not match).
v1.12: Graphics box: resolution, glow (bloom), anti-aliasing, texture smoothing, screen model
+ scanlines, view width, Look (Neon: postfx/n2o_neon.pfx, pulsing with Audio-Reactive Glow);
saved as engine player settings in the build's settings.toml
("Default" leaves a setting to the engine). View width is ignored in netplay by the engine.
v1.11: random tubes get Theme (Random or one of the editor's colour themes) and
Intensity (Calm / Normal / Wild); both are part of the cache name and the match code.
v1.10: "Random tubes from seed": all 30 levels and the enemy mixes generated from a
number (n2o_tubes.generate_pack, cached per seed in mods/tubes-cache). Two players who
type the same seed get the same tubes, so a match needs no files passed around.
v1.09: mods in netplay. "Use my mods in the match" takes this player's mods and
tubes into a match (the game refuses to start one when the two players' mods
differ); the match code beside it lets both players compare before connecting.
A refused match closes the game at once with the reason in the status line.
Off = the original game. Own music and the reactive glow (both follow this
machine's audio) always stay off in a match.
v1.08: Netplay box (2 players, Direct IP): Host listens on a port (only the host
needs it open/forwarded); Join enters the host's address. Input delay, rollback. Both players need the identical build and the full disc.
v1.07: the tube editor's enemy mixes (editor.enemies) go along with its tubes.
v1.06: "Play my tubes from the tube editor" mounts mods/tubes-cache/editor.trm
(written by tools/tube_editor) instead of the presets.
v1.05: Tubes presets (path: straight / twisty, shape: round / narrow / wide): the
level archive is read off the player's disc, reshaped by tools/trm/n2o_tubes.py
(cached per preset in mods/tubes-cache) and mounted by the n2o.tubes package.
v1.04: "Match original loudness" (default on): each track is measured once and
gain-shifted to the disc soundtrack's level (about -12 LUFS) under a limiter.
v1.03: Music is a choice: Original disc soundtrack (default) / My music / Mix
(Mix: your tracks fill every other music slot, the disc keeps the rest).
v1.02: "bring your own music" -- a folder of audio files replaces the CD soundtrack;
the VM is paused (and resumed after) only when it was running, so a VM the owner
switched off stays off.
v1.01: asks for the disc image when game.toml points at a missing one (a rebuild
re-stages game.toml from the repo, whose disc path belongs to another machine).

The game is started with --no-launcher (this build has no built-in Mods page),
so this window is the switchboard. Everything it saves lives in the build dir:
  mods/state.toml  -- enabled features of the n2o.* mod packages (format 2);
                      entries for other packages are kept as they were.
  game.toml [video] -- geometry_correction / perspective_texturing (PGXP).
  settings.toml [video] -- the Graphics box (engine player settings).
  game.toml [game] disc -- only when the configured disc image is missing.
  mods/installed/n2o.music -- generated package: the player's tracks, converted
                      by ffmpeg to raw CD audio in mods/music-cache, declared with
                      their size/SHA-256 so the engine can verify them.
  mods/installed/n2o.tubes -- generated package: the reshaped level archive in
                      mods/tubes-cache (built from the player's disc), size/SHA-256.
  mods/n2o_launcher.json -- music folder, shuffle and tube choices.
Features and options come from the bundled n2o.* manifests, so new N2O mods
appear here without launcher changes.
"""
import hashlib
import json
import os
import random
import re
import shutil
import socket
import subprocess
import sys
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "trm"))
import n2o_tubes  # noqa: E402

from PySide6.QtCore import QCoreApplication, QProcess, QProcessEnvironment
from PySide6.QtWidgets import (QApplication, QCheckBox, QComboBox, QFileDialog, QFormLayout,
                               QGroupBox, QHBoxLayout, QLabel, QLineEdit, QPushButton,
                               QSpinBox, QVBoxLayout, QWidget)

BUILD = Path(os.environ.get("N2O_BUILD", Path(__file__).resolve().parents[2] / "build-release"))
STATE = BUILD / "mods" / "state.toml"
GAME_TOML = BUILD / "game.toml"
SETTINGS = BUILD / "settings.toml"
BUNDLED = BUILD / "mods" / "bundled"
PERMNODE = Path.home() / ".permnode" / "macnode.sh"
PREFS = BUILD / "mods" / "n2o_launcher.json"
MUSIC_PKG = "n2o.music"
MUSIC_MANIFEST = BUILD / "mods" / "installed" / MUSIC_PKG / "1.0.0" / "manifest.toml"
MUSIC_CACHE = BUILD / "mods" / "music-cache"
MUSIC_TRACKS = range(2, 12)  # N2O's CD-audio soundtrack is disc tracks 2..11
MIX_TRACKS = range(3, 12, 2)  # Mix: your music in these slots, the disc in the rest
MUSIC_MODES = (("original", "Original soundtrack (from your disc)"),
               ("mine", "My music"),
               ("mix", "Mix: original + my music"))
AUDIO_EXTS = {".mp3", ".flac", ".wav", ".aif", ".aiff", ".m4a", ".ogg", ".opus"}
CD_SECTOR = 2352
TARGET_LUFS = -12.0  # N2O's own CD tracks measure -10 to -16 LUFS integrated
MAX_BOOST_DB = 12.0  # quiet recordings are lifted at most this much (noise floor)
MAX_TRACK_SECONDS = 2400  # keeps each raw file under the engine's 512 MiB limit
TUBES_PKG = "n2o.tubes"
TUBES_MANIFEST = BUILD / "mods" / "installed" / TUBES_PKG / "1.0.0" / "manifest.toml"
TUBES_CACHE = BUILD / "mods" / "tubes-cache"
EDITOR_TRM = TUBES_CACHE / "editor.trm"
EDITOR_ENEMIES = TUBES_CACHE / "editor.enemies"
TUBE_INTENSITIES = (("Calm", 0.6), ("Normal", 1.0), ("Wild", 1.6))
INTRO_PKG = "n2o.intro"
INTRO_MOVIE = BUILD / "mods" / "intro-cache" / "n2o_intro.str"      # built by intro/n2o_intro_str.py
INTRO_MANIFEST = BUILD / "mods" / "installed" / INTRO_PKG / "1.0.0" / "manifest.toml"
LOCAL_ONLY_PKGS = {"n2o.reactive", "n2o.vr"}  # this machine's audio / display only: never in a match
NETPLAY_MODES = (("off", "Off (single machine)"), ("host", "Host (player 1)"),
                 ("join", "Join (player 2)"))
PGXP_KEYS = (("geometry_correction", "Smooth geometry (no polygon wobble)"),
             ("perspective_texturing", "Perspective-correct textures"))
NEON_PFX = Path(__file__).resolve().parents[2] / "postfx" / "n2o_neon.pfx"
# settings.toml [video] key, label, (value, text) choices; a "Default" entry (None) is added in
# front and leaves the key to the engine. Values are the engine's (player_settings.h).
GFX_CHOICES = (
    ("internal_resolution", "Resolution", (("1x", "Native (240p)"), ("2x", "2x"), ("4x", "4x"),
                                           ("6x", "6x"), ("8x", "8x"), ("display", "Match my screen"))),
    ("bloom", "Glow (bloom)", ((0.0, "Off"), (0.6, "Soft"), (1.2, "Strong"), (2.0, "Max"))),
    ("antialiasing_mode", "Anti-aliasing", (("off", "Off"), ("fxaa", "FXAA"), ("fxaa_hq", "FXAA HQ"))),
    ("texture_filtering", "Texture smoothing", (("nearest", "Off (original pixels)"), ("bilinear", "Smooth"),
                                                ("stable", "Smooth, no shimmer"), ("xbr", "Sharp upscale (xBR)"))),
    ("crt_filter", "Screen", (("raw", "Clean"), ("crt", "CRT"), ("composite", "Composite"),
                              ("trinitron", "Trinitron"))),
    ("fov_scale", "View width", ((1.0, "Original"), (1.15, "Wider"), (1.3, "Much wider"), (1.5, "Widest"))),
    ("post_shader", "Look", ((str(NEON_PFX), "Neon (best with PGXP on)"),)),
)


def load_packages():
    """n2o.* manifests -> list of (manifest dict), newest version per package."""
    pkgs = []
    for pdir in sorted(BUNDLED.glob("n2o.*")):
        versions = sorted(pdir.glob("*/manifest.toml"))
        if versions:
            pkgs.append(tomllib.loads(versions[-1].read_text()))
    return pkgs


def toml_value(v):
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, (int, float)):
        return repr(v)
    return '"' + str(v).replace("\\", "\\\\").replace('"', '\\"') + '"'


def write_state(managed, enabled):
    """managed: ids of packages this launcher owns;
    enabled: {pkg: (version, {fid: (values, resources)})}."""
    old = tomllib.loads(STATE.read_text()) if STATE.exists() else {}
    packages = [p for p in old.get("package", []) if p["id"] not in managed]
    features = [f for f in old.get("feature", []) if f["package_id"] not in managed]
    for pid, (ver, feats) in enabled.items():
        packages.append({"id": pid, "version": ver})
        features += [{"package_id": pid, "id": fid, "enabled": True, "values": vals,
                      "resources": res} for fid, (vals, res) in feats.items()]
    out = ["format_version = 2"]
    for p in packages:
        out += ["", "[[package]]", f'id = {toml_value(p["id"])}', f'version = {toml_value(p["version"])}']
    for f in features:
        out += ["", "[[feature]]", f'package_id = {toml_value(f["package_id"])}',
                f'id = {toml_value(f["id"])}', f'enabled = {toml_value(f.get("enabled", True))}']
        if f.get("values"):
            out.append("[feature.values]")
            out += [f"{k} = {toml_value(v)}" for k, v in f["values"].items()]
        if f.get("resources"):
            out.append("[feature.resources]")
            out += [f"{k} = {toml_value(v)}" for k, v in f["resources"].items()]
    tmp = STATE.with_suffix(".tmp")
    tmp.write_text("\n".join(out) + "\n")
    tmp.replace(STATE)


def set_toml_keys(path, section, values):
    """Set keys of one section of a TOML file (None removes the key), leaving every other
    line untouched; the file and the section are created when missing."""
    lines = path.read_text().splitlines() if path.exists() else []
    if f"[{section}]" not in (l.strip() for l in lines):
        lines += ["", f"[{section}]"] if lines else [f"[{section}]"]
    start = next(i for i, l in enumerate(lines) if l.strip() == f"[{section}]")
    end = next((i for i in range(start + 1, len(lines)) if lines[i].lstrip().startswith("[")), len(lines))
    for key, val in values.items():
        pat = re.compile(rf"^\s*{key}\s*=")
        idx = next((i for i in range(start + 1, end) if pat.match(lines[i])), None)
        if val is None:
            if idx is not None:
                del lines[idx]
                end -= 1
        elif idx is None:
            lines.insert(start + 1, f"{key} = {toml_value(val)}")
            end += 1
        else:
            lines[idx] = f"{key} = {toml_value(val)}"
    path.write_text("\n".join(lines) + "\n")


def set_section_keys(section, values):
    set_toml_keys(GAME_TOML, section, values)


def game_config():
    return tomllib.loads(GAME_TOML.read_text())


def load_prefs():
    try:
        return json.loads(PREFS.read_text())
    except (OSError, ValueError):
        return {}


def audio_files(folder):
    return sorted(p for p in Path(folder).iterdir()
                  if p.is_file() and p.suffix.lower() in AUDIO_EXTS) if folder and Path(folder).is_dir() else []


def ffmpeg_path():
    return shutil.which("ffmpeg") or next(
        (p for p in ("/usr/local/bin/ffmpeg", "/opt/homebrew/bin/ffmpeg") if Path(p).is_file()), None)


def loudness_gain_db(src, ffmpeg):
    """dB that brings the file's integrated loudness to TARGET_LUFS (EBU R128 measurement)."""
    r = subprocess.run([ffmpeg, "-hide_banner", "-nostats", "-i", str(src), "-t", str(MAX_TRACK_SECONDS),
                        "-vn", "-af", "ebur128", "-f", "null", "-"],
                       capture_output=True, text=True, check=True)
    found = re.findall(r"^\s+I:\s+(-?[\d.]+) LUFS", r.stderr, re.M)
    return min(TARGET_LUFS - float(found[-1]), MAX_BOOST_DB) if found else 0.0


def to_cd_audio(src, ffmpeg, match_loudness):
    """Convert one audio file to raw 44.1 kHz stereo s16le padded to whole CD sectors (cached)."""
    st = src.stat()
    key = hashlib.sha1(f"{src.resolve()}|{st.st_size}|{st.st_mtime_ns}|{match_loudness}".encode()).hexdigest()
    out = MUSIC_CACHE / f"{key}.raw"
    if not out.exists():
        MUSIC_CACHE.mkdir(parents=True, exist_ok=True)
        tmp = out.with_suffix(".tmp")
        level = (["-af", f"volume={loudness_gain_db(src, ffmpeg):.2f}dB,alimiter=limit=0.95:level=false"]
                 if match_loudness else [])
        subprocess.run([ffmpeg, "-v", "error", "-y", "-i", str(src), "-t", str(MAX_TRACK_SECONDS),
                        "-vn", *level, "-ac", "2", "-ar", "44100", "-f", "s16le", str(tmp)], check=True)
        pad = -tmp.stat().st_size % CD_SECTOR
        with tmp.open("ab") as f:
            f.write(b"\0" * pad)
        tmp.replace(out)
    return out


def write_music_manifest(raws):
    """raws: {track_number: raw Path}. Declares each as a verified file resource."""
    lines = ['format_version = 10', f'id = "{MUSIC_PKG}"', 'version = "1.0.0"',
             'name = "N2O Music (your tracks)"', 'author = "N2O launcher"',
             'description = "Generated by the N2O launcher from the player\'s own music."',
             'resolver = "declarative"', 'save_compatibility = "shared"', '',
             '[[target]]', 'game_id = "SLUS-00637"', '',
             '[[feature]]', 'id = "music"', 'name = "Your Music"',
             'description = "Plays your tracks instead of the disc soundtrack."',
             'group = "Audio"', 'default_enabled = false', '',
             '[[plugin]]', 'feature = "music"', 'id = "n2o.music.playlist"']
    for track, raw in raws.items():
        sha = hashlib.sha256(raw.read_bytes()).hexdigest()
        lines += ['', '[[resource]]', 'feature = "music"', f'id = "track{track:02d}"',
                  f'label = "Game track {track}"', 'format = "file"', 'required = false',
                  f'size = {raw.stat().st_size}', f'sha256 = "{sha}"']
    MUSIC_MANIFEST.parent.mkdir(parents=True, exist_ok=True)
    MUSIC_MANIFEST.write_text("\n".join(lines) + "\n")


def write_tubes_manifest(trm, enemies=None):
    """Declares the archive (and the enemy tables) as the n2o.tubes package's verified resources."""
    lines = ['format_version = 10', f'id = "{TUBES_PKG}"', 'version = "1.0.0"',
             'name = "N2O Custom Tubes"', 'author = "N2O launcher"',
             'description = "Generated by the N2O launcher from the player\'s own disc."',
             'resolver = "declarative"', 'save_compatibility = "shared"', '',
             '[[target]]', 'game_id = "SLUS-00637"', '',
             '[[feature]]', 'id = "tubes"', 'name = "Custom Tubes"',
             'description = "Plays reshaped tubes instead of the disc\'s own."',
             'group = "Levels"', 'default_enabled = false', '',
             '[[plugin]]', 'feature = "tubes"', 'id = "n2o.tubes.archive"']
    for rid, label, path in (("trm", "Level archive", trm), ("enemies", "Enemy mixes", enemies)):
        if path:
            lines += ['', '[[resource]]', 'feature = "tubes"', f'id = "{rid}"', f'label = "{label}"',
                      'format = "file"', 'required = false', f'size = {path.stat().st_size}',
                      f'sha256 = "{hashlib.sha256(path.read_bytes()).hexdigest()}"']
    TUBES_MANIFEST.parent.mkdir(parents=True, exist_ok=True)
    TUBES_MANIFEST.write_text("\n".join(lines) + "\n")


class Launcher(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("N2O Remixed Launcher")
        self.packages = load_packages()
        state = tomllib.loads(STATE.read_text()) if STATE.exists() else {}
        on = {(f["package_id"], f["id"]): f for f in state.get("feature", []) if f.get("enabled")}
        self.rows = []  # (pkg, feature, checkbox, {option_id: widget})
        groups = {}
        root = QVBoxLayout(self)

        for pkg in self.packages:
            opts = pkg.get("option", [])
            for feat in pkg.get("feature", []):
                if feat.get("hidden"):
                    continue
                group = feat.get("group", pkg["name"])
                if group not in groups:
                    box = QGroupBox(group)
                    box.setLayout(QVBoxLayout())
                    groups[group] = box
                saved = on.get((pkg["id"], feat["id"]))
                cb = QCheckBox(feat["name"])
                cb.setToolTip(feat.get("description", ""))
                cb.setChecked(saved is not None)
                groups[group].layout().addWidget(cb)
                widgets = {}
                for opt in (o for o in opts if o["feature"] == feat["id"]):
                    w = self.option_widget(opt, (saved or {}).get("values", {}).get(opt["id"]))
                    line = QHBoxLayout()
                    line.addSpacing(24)
                    line.addWidget(QLabel(opt["label"]))
                    line.addWidget(w)
                    line.addStretch()
                    groups[group].layout().addLayout(line)
                    w.setEnabled(cb.isChecked())
                    cb.toggled.connect(w.setEnabled)
                    widgets[opt["id"]] = w
                self.rows.append((pkg, feat, cb, widgets))

        video = game_config().get("video", {})
        player_video = (tomllib.loads(SETTINGS.read_text()).get("video", {})
                        if SETTINGS.exists() else {})
        gfx = QGroupBox("Graphics")
        form = QFormLayout()
        gfx.setLayout(form)
        self.gfx = {}
        for key, label, choices in GFX_CHOICES:
            combo = QComboBox()
            combo.addItem("Default", None)
            for value, text in choices:
                combo.addItem(text, value)
            idx = combo.findData(player_video.get(key))
            combo.setCurrentIndex(max(idx, 0))
            form.addRow(label, combo)
            self.gfx[key] = combo
        self.scanlines = QCheckBox("Scanlines")
        self.scanlines.setChecked(bool(player_video.get("scanlines", False)))
        form.addRow("", self.scanlines)
        self.pgxp = {}
        for key, label in PGXP_KEYS:
            cb = QCheckBox(f"{label} (PGXP, about 15% slower)")
            cb.setChecked(bool(video.get(key, False)))
            form.addRow("", cb)
            self.pgxp[key] = cb
        form.addRow(QLabel("View width is ignored in netplay. Glow, anti-aliasing, the screen model\n"
                           "and the Look only change the picture, never the game. Neon pulses with\n"
                           "the music when Audio-Reactive Glow is on (style \"Screen only\" keeps\n"
                           "the tube itself as it is)."))

        prefs = load_prefs()
        have_intro = INTRO_MOVIE.is_file() and INTRO_MANIFEST.is_file()
        self.intro = QCheckBox("N2O Remixed intro movie at boot (after Crystal Method's)")
        self.intro.setEnabled(have_intro)
        self.intro.setChecked(have_intro and bool(prefs.get("intro", False)))
        if not have_intro:
            self.intro.setToolTip("Not built yet: run intro/n2o_intro_str.py on your finished intro.")
        form.addRow("", self.intro)
        music = QGroupBox("Music")
        music.setLayout(QVBoxLayout())
        self.music_mode = QComboBox()
        for value, label in MUSIC_MODES:
            self.music_mode.addItem(label, value)
        self.music_mode.setCurrentIndex(max(self.music_mode.findData(
            prefs.get("music_mode", "mine" if (MUSIC_PKG, "music") in on else "original")), 0))
        self.music_dir = prefs.get("music_dir", "")
        self.music_label = QLabel()
        pick = QPushButton("Choose folder...")
        pick.clicked.connect(self.choose_music_dir)
        line = QHBoxLayout()
        line.addWidget(self.music_label, 1)
        line.addWidget(pick)
        self.shuffle = QCheckBox("Shuffle tracks each launch")
        self.shuffle.setChecked(bool(prefs.get("shuffle", False)))
        music.layout().addWidget(self.music_mode)
        music.layout().addLayout(line)
        music.layout().addWidget(self.shuffle)
        self.match_loudness = QCheckBox("Match the original soundtrack's loudness")
        self.match_loudness.setChecked(bool(prefs.get("match_loudness", True)))
        music.layout().addWidget(self.match_loudness)
        self.update_music_label()

        tubes = QGroupBox("Tubes")
        tubes.setLayout(QVBoxLayout())
        self.tube_choice = {}
        for key, label, choices in (("path", "Path", n2o_tubes.PATHS),
                                    ("shape", "Shape", n2o_tubes.SHAPES)):
            w = QComboBox()
            for value, text in choices:
                w.addItem(text, value)
            w.setCurrentIndex(max(w.findData(prefs.get(f"tube_{key}", "original")), 0))
            line = QHBoxLayout()
            line.addWidget(QLabel(label))
            line.addWidget(w)
            line.addStretch()
            tubes.layout().addLayout(line)
            self.tube_choice[key] = w
        self.editor_tubes = QCheckBox("Play my tubes from the tube editor")
        self.editor_tubes.setEnabled(EDITOR_TRM.is_file())
        self.editor_tubes.setChecked(EDITOR_TRM.is_file() and bool(prefs.get("editor_tubes", False)))
        tubes.layout().addWidget(self.editor_tubes)
        self.random_tubes = QCheckBox("Random tubes from seed")
        self.random_tubes.setChecked(bool(prefs.get("tube_random", False)) and not self.editor_tubes.isChecked())
        self.tube_seed = QSpinBox()
        self.tube_seed.setRange(0, 999999)
        self.tube_seed.setValue(int(prefs.get("tube_seed", random.randrange(1000000))))
        self.tube_seed.setToolTip("Same seed = same tubes and enemies on every machine with the disc.")
        dice = QPushButton("New seed")
        dice.clicked.connect(lambda: self.tube_seed.setValue(random.randrange(1000000)))
        line = QHBoxLayout()
        for w in (self.random_tubes, self.tube_seed, dice):
            line.addWidget(w)
        line.addStretch()
        tubes.layout().addLayout(line)
        self.tube_theme, self.tube_intensity = QComboBox(), QComboBox()
        for name in ("Random", *n2o_tubes.THEMES):
            self.tube_theme.addItem(name, name)
        for label, value in TUBE_INTENSITIES:
            self.tube_intensity.addItem(label, value)
        self.tube_theme.setCurrentIndex(max(self.tube_theme.findData(prefs.get("tube_theme", "Random")), 0))
        self.tube_intensity.setCurrentIndex(
            max(self.tube_intensity.findData(prefs.get("tube_intensity", 1.0)), 0))
        line = QHBoxLayout()
        for w in (QLabel("Theme"), self.tube_theme, QLabel("Intensity"), self.tube_intensity):
            line.addWidget(w)
        line.addStretch()
        tubes.layout().addLayout(line)
        for w in (self.tube_seed, dice, self.tube_theme, self.tube_intensity):
            w.setEnabled(self.random_tubes.isChecked())
            self.random_tubes.toggled.connect(w.setEnabled)
        self.editor_tubes.toggled.connect(lambda on: on and self.random_tubes.setChecked(False))
        self.random_tubes.toggled.connect(lambda on: on and self.editor_tubes.setChecked(False))
        for cb in (self.editor_tubes, self.random_tubes):
            cb.toggled.connect(self.update_tube_widgets)
        self.update_tube_widgets()

        net = QGroupBox("Netplay (2 players over the network)")
        net.setLayout(QVBoxLayout())
        self.net_mode = QComboBox()
        for value, label in NETPLAY_MODES:
            self.net_mode.addItem(label, value)
        self.net_mode.setCurrentIndex(max(self.net_mode.findData(prefs.get("net_mode", "off")), 0))
        self.net_peer = QLineEdit(prefs.get("net_peer", ""))
        self.net_peer.setPlaceholderText("host's IP (LAN, Tailscale 100.x or public)")
        self.net_port, self.net_delay = QSpinBox(), QSpinBox()
        self.net_port.setRange(1024, 65535)
        self.net_port.setValue(int(prefs.get("net_port", 7700)))
        self.net_delay.setRange(0, 10)
        self.net_delay.setValue(int(prefs.get("net_delay", 2)))
        self.net_rollback = QCheckBox("Rollback (smoother; needs a steady connection)")
        self.net_rollback.setChecked(bool(prefs.get("net_rollback", False)))
        for label, w in (("Mode", self.net_mode), ("Host address (Join only)", self.net_peer),
                         ("Port (UDP)", self.net_port), ("Input delay (frames, same on both)", self.net_delay)):
            line = QHBoxLayout()
            line.addWidget(QLabel(label))
            line.addWidget(w)
            line.addStretch()
            net.layout().addLayout(line)
        net.layout().addWidget(self.net_rollback)
        self.net_mods = QCheckBox("Use my mods in the match (both players need the same mods and tubes)")
        self.net_mods.setChecked(bool(prefs.get("net_mods", False)))
        net.layout().addWidget(self.net_mods)
        self.match_code = QLabel()
        net.layout().addWidget(self.match_code)
        net.layout().addWidget(QLabel("Host = player 1: over the internet, forward this UDP port on "
                                      "your router (not needed on a LAN or Tailscale). Join = "
                                      "player 2: enter the host's address and port.\nBoth players "
                                      "need the identical game build and the full disc image; allow "
                                      "the firewall prompt the first time. Own music and the "
                                      "reactive glow stay off in a match."))
        self.watch_match(self.net_mods, self.net_mode, self.editor_tubes, self.random_tubes, self.tube_seed,
                         self.tube_theme, self.tube_intensity,
                         *self.tube_choice.values(),
                         *(w for _, _, cb, ws in self.rows for w in (cb, *ws.values())))
        self.update_match_code()

        for name, box in groups.items():
            if name != "Cheats":
                root.addWidget(box)
        root.addWidget(gfx)
        root.addWidget(music)
        root.addWidget(tubes)
        root.addWidget(net)
        if "Cheats" in groups:
            root.addWidget(groups["Cheats"])

        self.pause_vm = QCheckBox("Pause the background VM while playing (smoother)")
        self.pause_vm.setChecked(PERMNODE.exists())
        self.pause_vm.setVisible(PERMNODE.exists())
        root.addWidget(self.pause_vm)

        self.status = QLabel("Changes apply on Play.")
        root.addWidget(self.status)
        self.play = QPushButton("Play")
        self.play.setDefault(True)
        self.play.clicked.connect(self.launch)
        root.addWidget(self.play)

        self.game = QProcess(self)
        self.game.setWorkingDirectory(str(BUILD))
        self.game.finished.connect(self.game_finished)
        self.game.errorOccurred.connect(self.game_error)
        self.game.setProcessChannelMode(QProcess.MergedChannels)
        self.game.readyReadStandardOutput.connect(self.game_output)
        self.net_refused = False
        self.game_tail = ""
        self.vm_paused = False

    def update_tube_widgets(self):
        presets = not (self.editor_tubes.isChecked() or self.random_tubes.isChecked())
        for w in self.tube_choice.values():
            w.setEnabled(presets)

    def watch_match(self, *widgets):
        for w in widgets:
            signal = (w.currentIndexChanged if isinstance(w, QComboBox) else
                      w.valueChanged if isinstance(w, QSpinBox) else w.toggled)
            signal.connect(self.update_match_code)

    def match_selection(self):
        """What a match shares: features, options and tubes (music and glow stay local)."""
        sel = {f"{pkg['id']}/{feat['id']}": {oid: self.option_value(w) for oid, w in ws.items()}
               for pkg, feat, cb, ws in self.rows
               if cb.isChecked() and pkg["id"] not in LOCAL_ONLY_PKGS}
        if self.editor_tubes.isChecked() and EDITOR_TRM.is_file():
            sel["tubes"] = [hashlib.sha256(f.read_bytes()).hexdigest()
                            for f in (EDITOR_TRM, EDITOR_ENEMIES) if f.is_file()]
        elif self.random_tubes.isChecked():
            sel["tubes"] = {"seed": self.tube_seed.value(), "theme": self.tube_theme.currentData(),
                            "intensity": self.tube_intensity.currentData()}
        elif any(w.currentData() != "original" for w in self.tube_choice.values()):
            sel["tubes"] = {k: w.currentData() for k, w in self.tube_choice.items()}
        return sel

    def update_match_code(self):
        sel = self.match_selection() if self.net_mods.isChecked() else {}
        if not sel:
            self.match_code.setText("Match: the original game (no mods).")
            return
        code = hashlib.sha256(json.dumps(sel, sort_keys=True).encode()).hexdigest()[:8].upper()
        self.match_code.setText(f"Match code {code[:4]}-{code[4:]}: your friend should see the same "
                                f"code ({len(sel)} mod{'s' if len(sel) > 1 else ''} on).")

    @staticmethod
    def option_widget(opt, saved):
        kind = opt["type"]
        if kind == "choice":
            w = QComboBox()
            for c in opt["choice"]:
                w.addItem(c["label"], c["value"])
            idx = w.findData(saved if saved is not None else opt.get("default"))
            w.setCurrentIndex(max(idx, 0))
        elif kind == "integer":
            w = QSpinBox()
            w.setRange(int(opt.get("min", 0)), int(opt.get("max", 1 << 30)))
            w.setSingleStep(int(opt.get("step", 1)))
            w.setValue(int(saved if saved is not None else opt.get("default", 0)))
        elif kind == "boolean":
            w = QCheckBox()
            w.setChecked(saved if saved is not None else str(opt.get("default")).lower() == "true")
        else:
            raise ValueError(f"unsupported option type {kind!r} in {opt['id']}")
        return w

    @staticmethod
    def option_value(w):
        if isinstance(w, QComboBox):
            return w.currentData()
        if isinstance(w, QSpinBox):
            return w.value()
        return w.isChecked()

    def choose_music_dir(self):
        folder = QFileDialog.getExistingDirectory(self, "Choose your music folder",
                                                  self.music_dir or str(Path.home()))
        if folder:
            self.music_dir = folder
            if self.music_mode.currentData() == "original":
                self.music_mode.setCurrentIndex(self.music_mode.findData("mine"))
            self.update_music_label()

    def update_music_label(self):
        n = len(audio_files(self.music_dir))
        self.music_label.setText(f"{Path(self.music_dir).name}: {n} tracks" if self.music_dir
                                 else "No folder chosen")

    def build_music(self):
        """Convert the chosen folder into the generated package; returns {resource_id: path} or None."""
        files = audio_files(self.music_dir)
        ffmpeg = ffmpeg_path()
        if not files or not ffmpeg:
            self.play_note = ("Music: no audio files found, using the soundtrack. " if ffmpeg
                               else "Music: ffmpeg not found, using the soundtrack. ")
            return None
        if self.shuffle.isChecked():
            random.shuffle(files)
        slots = MIX_TRACKS if self.music_mode.currentData() == "mix" else MUSIC_TRACKS
        picks = {t: files[i % len(files)] for i, t in enumerate(slots)}
        raws = {}
        for n, (track, src) in enumerate(picks.items(), 1):
            self.status.setText(f"Preparing music {n}/{len(picks)}: {src.name}")
            QCoreApplication.processEvents()
            try:
                raws[track] = to_cd_audio(src, ffmpeg, self.match_loudness.isChecked())
            except (OSError, subprocess.CalledProcessError):
                self.play_note = f"Music: could not convert {src.name}, using the soundtrack. "
                return None
        write_music_manifest(raws)
        return {f"track{t:02d}": str(p) for t, p in raws.items()}

    def build_tubes(self):
        """Reshape the disc's level archive; returns {resource_id: path} or None."""
        path, shape = (self.tube_choice[k].currentData() for k in ("path", "shape"))
        disc = Path(game_config().get("game", {}).get("disc", ""))
        if disc.suffix.lower() not in (".cue", ".bin"):
            self.play_note += "Tubes: presets need a .cue/.bin disc image, playing the original. "
            return None
        out = TUBES_CACHE / f"{path}-{shape}.trm"
        try:
            original = n2o_tubes.read_disc_file(disc, "PSXMAP.TRM")
            key = TUBES_CACHE / f"{path}-{shape}.source-sha256"
            digest = hashlib.sha256(original).hexdigest()
            if not out.is_file() or not key.is_file() or key.read_text() != digest:
                self.status.setText("Building tubes...")
                QCoreApplication.processEvents()
                TUBES_CACHE.mkdir(parents=True, exist_ok=True)
                out.write_bytes(n2o_tubes.build(original, path, shape))
                key.write_text(digest)
        except (OSError, ValueError) as e:
            self.play_note += f"Tubes: {e}, playing the original. "
            return None
        write_tubes_manifest(out)
        return {"trm": str(out)}

    def build_random_tubes(self):
        """All 30 levels and the enemy mixes from the seed; returns {resource_id: path} or None."""
        seed, theme, intensity = (self.tube_seed.value(), self.tube_theme.currentData(),
                                  self.tube_intensity.currentData())
        disc = Path(game_config().get("game", {}).get("disc", ""))
        if disc.suffix.lower() not in (".cue", ".bin"):
            self.play_note += "Tubes: random tubes need a .cue/.bin disc image, playing the original. "
            return None
        stem = f"seed-{seed}-{theme.lower()}-{intensity}"
        trm, enemies, key = (TUBES_CACHE / f"{stem}.{ext}" for ext in ("trm", "enemies", "source-sha256"))
        try:
            original = n2o_tubes.read_disc_file(disc, "PSXMAP.TRM")
            tables = n2o_tubes.read_enemy_tables(disc)
            digest = hashlib.sha256(original + tables).hexdigest()
            if not (trm.is_file() and enemies.is_file() and key.is_file() and key.read_text() == digest):
                self.status.setText(f"Generating tubes from seed {seed} (about 15 seconds)...")
                QCoreApplication.processEvents()
                archive, mixes = n2o_tubes.generate_pack(original, tables, seed, theme, intensity)
                TUBES_CACHE.mkdir(parents=True, exist_ok=True)
                trm.write_bytes(archive)
                enemies.write_bytes(mixes)
                key.write_text(digest)
        except (OSError, ValueError) as e:
            self.play_note += f"Tubes: {e}, playing the original. "
            return None
        write_tubes_manifest(trm, enemies)
        return {"trm": str(trm), "enemies": str(enemies)}

    def save(self):
        enabled = {}
        for pkg, feat, cb, widgets in self.rows:
            if cb.isChecked():
                vals = {oid: self.option_value(w) for oid, w in widgets.items()}
                enabled.setdefault(pkg["id"], (pkg["version"], {}))[1][feat["id"]] = (vals, {})
        PREFS.write_text(json.dumps({"music_dir": self.music_dir, "shuffle": self.shuffle.isChecked(),
                                     "match_loudness": self.match_loudness.isChecked(),
                                     "music_mode": self.music_mode.currentData(),
                                     "editor_tubes": self.editor_tubes.isChecked(),
                                     "intro": self.intro.isChecked(),
                                     "tube_random": self.random_tubes.isChecked(),
                                     "tube_seed": self.tube_seed.value(),
                                     "tube_theme": self.tube_theme.currentData(),
                                     "tube_intensity": self.tube_intensity.currentData(),
                                     "net_mode": self.net_mode.currentData(),
                                     "net_peer": self.net_peer.text().strip(),
                                     "net_port": self.net_port.value(),
                                     "net_delay": self.net_delay.value(),
                                     "net_rollback": self.net_rollback.isChecked(),
                                     "net_mods": self.net_mods.isChecked(),
                                     **{f"tube_{k}": w.currentData() for k, w in self.tube_choice.items()}}))
        self.play_note = ""
        set_toml_keys(SETTINGS, "video", {**{k: c.currentData() for k, c in self.gfx.items()},
                                          "scanlines": self.scanlines.isChecked() or None})
        managed = {p["id"] for p in self.packages} | {MUSIC_PKG, TUBES_PKG, INTRO_PKG}
        if self.net_mode.currentData() != "off":
            if not self.net_mods.isChecked():
                write_state(managed, {})
                set_section_keys("video", {k: cb.isChecked() for k, cb in self.pgxp.items()})
                return "Netplay: original game. "
            for pid in LOCAL_ONLY_PKGS:
                enabled.pop(pid, None)
            if self.music_mode.currentData() != "original":
                self.play_note = "Netplay: the original soundtrack plays in a match. "
        resources = (self.build_music() if self.music_mode.currentData() != "original" and
                     self.net_mode.currentData() == "off" else None)
        if resources:
            enabled[MUSIC_PKG] = ("1.0.0", {"music": ({}, resources)})
        if self.intro.isChecked() and self.net_mode.currentData() == "off":
            enabled[INTRO_PKG] = ("1.0.0", {"intro": ({}, {"movie": str(INTRO_MOVIE)})})
        if self.editor_tubes.isChecked() and EDITOR_TRM.is_file():
            resources = {"trm": str(EDITOR_TRM)}
            if EDITOR_ENEMIES.is_file():
                resources["enemies"] = str(EDITOR_ENEMIES)
            write_tubes_manifest(EDITOR_TRM, EDITOR_ENEMIES if "enemies" in resources else None)
            enabled[TUBES_PKG] = ("1.0.0", {"tubes": ({}, resources)})
        elif self.random_tubes.isChecked():
            resources = self.build_random_tubes()
            if resources:
                enabled[TUBES_PKG] = ("1.0.0", {"tubes": ({}, resources)})
        elif any(w.currentData() != "original" for w in self.tube_choice.values()):
            resources = self.build_tubes()
            if resources:
                enabled[TUBES_PKG] = ("1.0.0", {"tubes": ({}, resources)})
        write_state(managed, enabled)
        set_section_keys("video", {k: cb.isChecked() for k, cb in self.pgxp.items()})
        return self.play_note

    def permnode(self, action):
        QProcess.execute(str(PERMNODE), [action])

    @staticmethod
    def vm_running():
        """True when the permnode VM switch is on ("switch: {'vm': True, ...}")."""
        try:
            out = subprocess.run([str(PERMNODE), "status"], capture_output=True, text=True,
                                 timeout=30).stdout
        except (OSError, subprocess.TimeoutExpired):
            return False
        return "'vm': True" in out

    def ensure_disc(self):
        """True when game.toml names an existing disc image (asking for one if not)."""
        if Path(game_config().get("game", {}).get("disc", "")).is_file():
            return True
        path, _ = QFileDialog.getOpenFileName(
            self, "Locate your N2O disc image", str(Path.home()),
            "Disc images (*.cue *.chd *.bin *.iso)")
        if not path:
            self.status.setText("No disc image selected.")
            return False
        set_section_keys("game", {"disc": path})
        return True

    def netplay_args(self):
        """Game arguments for a netplay match ([] when off); raises ValueError on a bad address."""
        mode = self.net_mode.currentData()
        if mode == "off":
            return []
        port = self.net_port.value()
        if mode == "host":
            # The host listens and learns the joiner's address from its first
            # packet, so the joiner's NAT/port rewriting does not matter.
            route = ["--net-slot", "0", "--net-bind", f"0.0.0.0:{port}"]
        else:
            peer = self.net_peer.text().strip()
            socket.inet_aton(peer)                   # numeric IPv4 only
            route = ["--net-slot", "1", "--net-bind", "0.0.0.0:0", "--net-peer", f"{peer}:{port}"]
        memcards = BUILD / "memcards" / f"netplay-p{1 if mode == 'host' else 2}"
        memcards.mkdir(parents=True, exist_ok=True)
        return ["--netplay", *route, "--net-delay", str(self.net_delay.value()),
                "--memcard-dir", str(memcards)]

    def launch(self):
        if not self.ensure_disc():
            return
        try:
            net_args = self.netplay_args()
        except (OSError, ValueError):
            self.status.setText("Netplay: enter the host's numeric IP address (e.g. 192.168.1.20).")
            return
        note = self.save()
        if self.pause_vm.isChecked() and self.vm_running():
            self.permnode("pause")
            self.vm_paused = True
        self.play.setEnabled(False)
        self.status.setText(f"{note}Game running. Close the game window to come back here.")
        env = QProcessEnvironment.systemEnvironment()
        if net_args and self.net_rollback.isChecked():
            env.insert("PSX_NET_MODE", "rollback")
        self.game.setProcessEnvironment(env)
        self.game_tail = ""
        self.game.start(str(BUILD / "N2O_Remixed"), ["--no-launcher", *net_args])

    def game_output(self):
        """The game waits ~20 s after refusing a match, then blames the connection;
        a content refusal ends it at once with the real reason."""
        text = bytes(self.game.readAllStandardOutput()).decode(errors="replace")
        self.game_tail = (self.game_tail + text)[-512:]  # a line may span two reads
        if "content differs between peers" in self.game_tail and not self.net_refused:
            self.net_refused = True
            self.game.terminate()

    def game_finished(self, *_):
        if self.vm_paused:
            self.permnode("resume")
            self.vm_paused = False
        self.play.setEnabled(True)
        if self.net_refused:
            self.net_refused = False
            self.status.setText("Netplay: your mods differ from your friend's. Compare the match "
                                "codes (or both untick \"Use my mods\"), then Play again.")
        else:
            self.status.setText("Changes apply on Play.")

    def game_error(self, error):
        if error == QProcess.FailedToStart:  # no finished() follows
            self.game_finished()
            self.status.setText(f"Could not start the game: {self.game.errorString()}")

    def closeEvent(self, event):
        if self.game.state() != QProcess.NotRunning:
            self.status.setText("Close the game first (it resumes the VM when it exits).")
            event.ignore()
        else:
            event.accept()


if __name__ == "__main__":
    app = QApplication(sys.argv)
    win = Launcher()
    win.show()
    sys.exit(app.exec())
