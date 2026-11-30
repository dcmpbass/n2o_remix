#!/usr/bin/env python3
"""n2o_tube_editor.py v1.05 -- N2O tube editor (PySide6): reshape, recolour or generate
the 15 tubes and 15 bonus tracks from your own disc, then play them.
v1.05: enemies the game names in its help popups are labelled by name.
v1.04: enemy slots are labelled with the tube where the stock game first uses that class.
v1.03: Enemies tab: the 16 weighted enemy slots of each tube, lap 1 and lap 2
(written next to editor.trm as editor.enemies and applied by the n2o.tubes plugin).
v1.02: Panels tab (colour / tile view, paint tiles onto panels), colour patterns,
"Use this image on every level".
v1.01: Textures tab: import any image as a wall tile (64x31 + distant 32x14, 16 colours).

Reads PSXMAP.TRM from the disc image named in build-release/game.toml, edits it
through tools/trm/n2o_tubes.py, and "Use in game" writes
build-release/mods/tubes-cache/editor.trm, which the launcher's Tubes box mounts
(n2o.tubes package). Projects (.n2otubes) are zips of the 30 unpacked levels made
from your disc: keep them for yourself, they contain the game's level data.
"""
import json
import math
import os
import random
import sys
import tomllib
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "trm"))
import n2o_trm  # noqa: E402
import n2o_tubes  # noqa: E402

from PySide6.QtCore import QPointF, Qt, QTimer  # noqa: E402
from PySide6.QtGui import QColor, QImage, QPainter, QPen, QPolygonF  # noqa: E402
from PySide6.QtWidgets import (QApplication, QCheckBox, QComboBox, QDoubleSpinBox,  # noqa: E402
                               QFileDialog, QGroupBox, QHBoxLayout, QLabel, QListWidget,
                               QMessageBox, QProgressBar, QPushButton, QSlider, QSpinBox,
                               QTabWidget, QVBoxLayout, QWidget)

BUILD = Path(os.environ.get("N2O_BUILD", ROOT / "build-release"))
EDITOR_TRM = BUILD / "mods" / "tubes-cache" / "editor.trm"
EDITOR_ENEMIES = EDITOR_TRM.with_suffix(".enemies")
LEVEL_NAMES = [f"Tube {i + 1}" for i in range(15)] + [f"Bonus {i + 1}" for i in range(15)]
# level_parse's per-level bend shift (tubes 1-12; later levels and bonus tracks vary per play)
BEND_SHIFT = (3, 0, 2, 1, 1, 2, 3, 1, 2, 3, 1, 0)
ANGLE = 2 * math.pi / 4096 * 6   # preview turn per bend unit, after the shift
RING_STEP, SHAPE_SCALE, VIEW_RINGS = 512.0, 8.0, 56


def disc_path():
    try:
        return Path(tomllib.loads((BUILD / "game.toml").read_text())["game"]["disc"])
    except (OSError, KeyError, tomllib.TOMLDecodeError):
        return None


def rotate(v, axis, a):
    """Rodrigues rotation of vector v about unit axis by angle a."""
    c, s = math.cos(a), math.sin(a)
    d = sum(v[i] * axis[i] for i in range(3))
    cr = (axis[1] * v[2] - axis[2] * v[1], axis[2] * v[0] - axis[0] * v[2], axis[0] * v[1] - axis[1] * v[0])
    return tuple(v[i] * c + cr[i] * s + axis[i] * d * (1 - c) for i in range(3))


def centreline(level, index):
    """Per-ring (centre, forward, right, up) frames from the segment turns."""
    shift = BEND_SHIFT[index] if index < len(BEND_SHIFT) else 1
    pos, fwd, right, up = (0.0, 0.0, 0.0), (0.0, 0.0, 1.0), (1.0, 0.0, 0.0), (0.0, 1.0, 0.0)
    frames = []
    for k in range(level.count):
        frames.append((pos, fwd, right, up))
        yaw, pitch, roll = (v >> shift for v in level.turn(k))
        fwd, right = rotate(fwd, up, yaw * ANGLE), rotate(right, up, yaw * ANGLE)
        fwd, up = rotate(fwd, right, pitch * ANGLE), rotate(up, right, pitch * ANGLE)
        right, up = rotate(right, fwd, 2 * roll * ANGLE), rotate(up, fwd, 2 * roll * ANGLE)
        pos = tuple(pos[i] + fwd[i] * RING_STEP for i in range(3))
    return frames


class Preview(QWidget):
    """Flies a camera down the tube, drawing the next rings with their panel colours."""

    def __init__(self):
        super().__init__()
        self.level, self.index, self.frames, self.cam = None, 0, [], 0.0
        self.setMinimumSize(480, 360)
        self.timer = QTimer(self, interval=33, timeout=self.step)

    def set_level(self, level, index):
        self.level, self.index = level, index
        self.frames = centreline(level, index)
        self.update()

    def step(self):
        if self.level:
            self.cam = (self.cam + 0.35) % self.level.count
            self.update()

    def ring(self, k):
        level = self.level
        pos, _, right, up = self.frames[k % level.count]
        a, b = level.shapes_of(k % level.count)
        return [tuple(pos[i] + (right[i] * x - up[i] * y) * SHAPE_SCALE for i in range(3))
                for x, y in level.shape(a)]

    def paintEvent(self, _):
        p = QPainter(self)
        p.fillRect(self.rect(), QColor(0, 0, 0))
        if not self.level:
            return
        n = self.level.count
        k0 = int(self.cam)
        pos, fwd, right, up = self.frames[k0]
        frac = self.cam - k0
        eye = tuple(pos[i] + fwd[i] * RING_STEP * frac for i in range(3))
        w, h = self.width(), self.height()
        focal = h * 0.9

        def project(v):
            d = tuple(v[i] - eye[i] for i in range(3))
            z = sum(d[i] * fwd[i] for i in range(3))
            if z < 40:
                return None
            x = sum(d[i] * right[i] for i in range(3))
            y = sum(d[i] * up[i] for i in range(3))
            return QPointF(w / 2 + x * focal / z, h / 2 - y * focal / z)

        rings = [[project(v) for v in self.ring(k0 + j)] for j in range(1, VIEW_RINGS + 1)]
        p.setRenderHint(QPainter.Antialiasing)
        for j in range(VIEW_RINGS - 2, -1, -1):   # far to near
            fog = 1 - j / VIEW_RINGS
            for i in range(16):
                quad = [rings[j][i], rings[j][(i + 1) % 16], rings[j + 1][(i + 1) % 16], rings[j + 1][i]]
                rgb, flag = self.level.panel((k0 + 1 + j) % n, i)
                if None in quad or flag & 0x80:
                    continue
                c = QColor(*(min(255, int(v * 1.6 * fog)) for v in rgb))
                p.setPen(QPen(c.darker(130), 0))
                p.setBrush(c)
                p.drawPolygon(QPolygonF(quad))


class ShapeEditor(QWidget):
    """Drag the 16 points of one cross-section (y down, as the game stores it)."""

    def __init__(self, on_change):
        super().__init__()
        self.level, self.shape, self.drag, self.on_change = None, 0, None, on_change
        self.setMinimumSize(360, 360)

    def set_level(self, level):
        self.level = level
        self.update()

    def to_screen(self, x, y):
        s = min(self.width(), self.height()) / 300
        return QPointF(self.width() / 2 + x * s, self.height() / 2 + y * s)

    def to_shape(self, pt):
        s = min(self.width(), self.height()) / 300
        return (pt.x() - self.width() / 2) / s, (pt.y() - self.height() / 2) / s

    def paintEvent(self, _):
        p = QPainter(self)
        p.fillRect(self.rect(), QColor(20, 20, 28))
        if not self.level:
            return
        p.setRenderHint(QPainter.Antialiasing)
        p.setPen(QPen(QColor(60, 60, 80), 1))
        p.drawLine(self.to_screen(-150, 0), self.to_screen(150, 0))
        p.drawLine(self.to_screen(0, -150), self.to_screen(0, 150))
        for s in range(16):
            if s != self.shape:
                p.setPen(QPen(QColor(70, 70, 90), 1))
                p.drawPolygon(QPolygonF([self.to_screen(*pt) for pt in self.level.shape(s)]))
        pts = [self.to_screen(*pt) for pt in self.level.shape(self.shape)]
        p.setPen(QPen(QColor(120, 255, 200), 2))
        p.drawPolygon(QPolygonF(pts))
        for i, pt in enumerate(pts):
            p.setBrush(QColor(255, 220, 80) if i == 0 else QColor(255, 255, 255))
            p.drawEllipse(pt, 5, 5)
        uses = sum(self.shape in self.level.shapes_of(k) for k in range(self.level.count))
        p.setPen(QColor(200, 200, 200))
        p.drawText(10, 20, f"Shape {self.shape}: used by {uses} of {self.level.count} segments "
                           f"(yellow = point 0; floor is down)")

    def mousePressEvent(self, e):
        if self.level:
            pts = [self.to_screen(*pt) for pt in self.level.shape(self.shape)]
            d = [(pt.x() - e.position().x()) ** 2 + (pt.y() - e.position().y()) ** 2 for pt in pts]
            self.drag = d.index(min(d)) if min(d) < 150 else None

    def mouseMoveEvent(self, e):
        if self.drag is not None:
            self.level.set_point(self.shape, self.drag, *self.to_shape(e.position()))
            self.update()

    def mouseReleaseEvent(self, _):
        if self.drag is not None:
            self.drag = None
            self.on_change()


class PathPlot(QWidget):
    """Yaw / pitch / roll per segment."""

    def __init__(self):
        super().__init__()
        self.level = None
        self.setMinimumSize(360, 220)

    def set_level(self, level):
        self.level = level
        self.update()

    def paintEvent(self, _):
        p = QPainter(self)
        p.fillRect(self.rect(), QColor(20, 20, 28))
        if not self.level:
            return
        w, h, n = self.width(), self.height(), self.level.count
        p.setPen(QPen(QColor(60, 60, 80), 1))
        p.drawLine(0, h // 2, w, h // 2)
        p.setRenderHint(QPainter.Antialiasing)
        for j, colour in enumerate((QColor(255, 110, 110), QColor(110, 200, 255), QColor(200, 255, 110))):
            p.setPen(QPen(colour, 1.5))
            p.drawPolyline(QPolygonF([QPointF(k * w / max(1, n - 1), h / 2 - self.level.turn(k)[j] * h / 270)
                                      for k in range(n)]))
        p.setPen(QColor(200, 200, 200))
        p.drawText(10, 20, "red = left/right   blue = up/down   green = roll")


class PanelMap(QWidget):
    """One column per wall panel, one row per ring (start at the top). Shows colours or
    tiles (one hue per tile); in tile view, click/drag paints the chosen texture."""

    def __init__(self, on_change):
        super().__init__()
        self.level, self.show_tiles, self.paint_tex, self.on_change = None, False, None, on_change
        self.painting = False
        self.setMinimumSize(200, 300)

    def set_level(self, level):
        self.level = level
        self.tex_map = n2o_tubes.tex_tiles(level)
        self.update()

    @staticmethod
    def tile_colour(pair):
        return QColor(90, 90, 90) if pair is None else QColor.fromHsv(pair * 47 % 360, 190, 235)

    def area(self):
        return self.rect().adjusted(10, 10, -10, -10)

    def paintEvent(self, _):
        p = QPainter(self)
        p.fillRect(self.rect(), QColor(20, 20, 28))
        if not self.level:
            return
        img = QImage(16, self.level.count, QImage.Format_RGB32)
        for k in range(self.level.count):
            for i in range(16):
                rgb, flag = self.level.panel(k, i)
                if self.show_tiles:
                    c = self.tile_colour(self.tex_map.get(self.level.tex_of(k, i)[0]))
                else:
                    c = QColor(*(min(255, int(v * 1.6)) for v in rgb))
                img.setPixelColor(i, k, QColor(40, 0, 40) if flag & 0x80 else c)
        p.drawImage(self.area(), img)

    def paint_at(self, pos):
        a = self.area()
        i = int((pos.x() - a.x()) * 16 / a.width())
        k = int((pos.y() - a.y()) * self.level.count / a.height())
        if 0 <= i < 16 and 0 <= k < self.level.count:
            self.level.set_tex(k, i, self.paint_tex)
            self.update()

    def mousePressEvent(self, e):
        if self.level and self.show_tiles and self.paint_tex is not None:
            self.painting = True
            self.paint_at(e.position())

    def mouseMoveEvent(self, e):
        if self.painting:
            self.paint_at(e.position())

    def mouseReleaseEvent(self, _):
        if self.painting:
            self.painting = False
            self.on_change()


class TileView(QWidget):
    """The level's wall tiles (big 64x31 with its distant 32x14); click to select."""
    ZOOM, PAD = 3, 8

    def __init__(self):
        super().__init__()
        self.level, self.pairs, self.selected = None, [], 0
        self.setMinimumSize(420, 300)

    def set_level(self, level):
        self.level = level
        self.pairs = n2o_tubes.tiles(level)
        self.selected = min(self.selected, max(0, len(self.pairs) - 1))
        self.update()

    def cell(self, i):
        cols = max(1, self.width() // (64 * self.ZOOM + 32 * self.ZOOM + 3 * self.PAD))
        w, h = 96 * self.ZOOM + 3 * self.PAD, 31 * self.ZOOM + 2 * self.PAD
        return (i % cols) * w, 24 + (i // cols) * h, w, h

    @staticmethod
    def image(rows):
        img = QImage(len(rows[0]), len(rows), QImage.Format_RGB32)
        for y, row in enumerate(rows):
            for x, p in enumerate(row):
                img.setPixelColor(x, y, QColor(255, 0, 255) if p is None else QColor(*p))
        return img

    def paintEvent(self, _):
        p = QPainter(self)
        p.fillRect(self.rect(), QColor(20, 20, 28))
        if not self.level:
            return
        p.setPen(QColor(200, 200, 200))
        p.drawText(10, 16, "Wall tiles: click one, then Import image (magenta = transparent)")
        users = {}
        for tex, pair in n2o_tubes.tex_tiles(self.level).items():
            users.setdefault(pair, []).append(str(tex))
        for i, (big, small) in enumerate(self.pairs):
            x, y, w, h = self.cell(i)
            if i == self.selected:
                p.fillRect(x, y, w, h, QColor(70, 70, 120))
            p.drawText(x + 2 * self.PAD + 64 * self.ZOOM, y + h - self.PAD,
                       "tex " + ",".join(users[i]) if i in users else "unused")
            p.drawImage(x + self.PAD, y + self.PAD,
                        self.image(n2o_tubes.decode_tile(self.level, big)).scaled(64 * self.ZOOM, 31 * self.ZOOM))
            p.drawImage(x + 2 * self.PAD + 64 * self.ZOOM, y + self.PAD,
                        self.image(n2o_tubes.decode_tile(self.level, small)).scaled(32 * self.ZOOM, 14 * self.ZOOM))

    def mousePressEvent(self, e):
        for i in range(len(self.pairs)):
            x, y, w, h = self.cell(i)
            if x <= e.position().x() < x + w and y <= e.position().y() < y + h:
                self.selected = i
                self.update()


class Editor(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("N2O Remixed Tube Editor")
        self.original, self.levels, self.packed = [], [], []
        self.enemies, self.stock_enemies = bytearray(), bytearray()
        root = QHBoxLayout(self)

        self.list = QListWidget()
        self.list.addItems(LEVEL_NAMES)
        self.list.setMaximumWidth(120)
        self.list.currentRowChanged.connect(self.show_level)
        root.addWidget(self.list)

        self.tabs = QTabWidget()
        self.preview = Preview()
        fly = QCheckBox("Fly")
        fly.toggled.connect(lambda on: self.preview.timer.start() if on else self.preview.timer.stop())
        pos = QSlider(Qt.Horizontal)
        pos.setRange(0, 255)
        pos.valueChanged.connect(self.seek)
        self.seek_slider = pos
        page = QWidget()
        lay = QVBoxLayout(page)
        lay.addWidget(self.preview, 1)
        line = QHBoxLayout()
        line.addWidget(fly)
        line.addWidget(QLabel("Position"))
        line.addWidget(pos, 1)
        lay.addLayout(line)
        self.tabs.addTab(page, "Preview")

        self.shapes = ShapeEditor(self.level_changed)
        pick = QSpinBox()
        pick.setRange(0, 15)
        pick.valueChanged.connect(self.pick_shape)
        page = QWidget()
        lay = QVBoxLayout(page)
        line = QHBoxLayout()
        line.addWidget(QLabel("Cross-section"))
        line.addWidget(pick)
        for label, fn in (("Round", lambda: self.shape_tool("round")),
                          ("Narrower", lambda: self.shape_tool("narrow")),
                          ("Wider", lambda: self.shape_tool("wide"))):
            b = QPushButton(label)
            b.clicked.connect(fn)
            line.addWidget(b)
        line.addStretch()
        lay.addLayout(line)
        lay.addWidget(self.shapes, 1)
        self.tabs.addTab(page, "Shapes")

        self.path = PathPlot()
        page = QWidget()
        lay = QVBoxLayout(page)
        lay.addWidget(self.path, 1)
        line = QHBoxLayout()
        for label, fn in (("Smooth", self.smooth_path), ("Sharper x1.25", lambda: self.scale_path(1.25)),
                          ("Gentler x0.8", lambda: self.scale_path(0.8)),
                          ("Straight", lambda: self.scale_path(0))):
            b = QPushButton(label)
            b.clicked.connect(fn)
            line.addWidget(b)
        lay.addLayout(line)
        self.tabs.addTab(page, "Path")

        self.colours = PanelMap(self.level_changed)
        page = QWidget()
        lay = QVBoxLayout(page)
        line = QHBoxLayout()
        self.panel_view = QComboBox()
        self.panel_view.addItems(["Colours", "Tiles"])
        self.panel_view.currentIndexChanged.connect(self.set_panel_view)
        self.paint_tex = QComboBox()
        self.paint_tex.currentIndexChanged.connect(
            lambda _: setattr(self.colours, "paint_tex", self.paint_tex.currentData()))
        line.addWidget(QLabel("Show"))
        line.addWidget(self.panel_view)
        line.addWidget(QLabel("Paint tile"))
        line.addWidget(self.paint_tex)
        fill = QPushButton("Fill every panel")
        fill.clicked.connect(self.fill_tiles)
        line.addWidget(fill)
        line.addStretch()
        lay.addLayout(line)
        lay.addWidget(self.colours, 1)
        lay.addWidget(QLabel("Tiles view: click or drag to paint the chosen tile onto panels "
                             "(columns = the 16 panels around the tube, rows = rings)."))
        self.tabs.addTab(page, "Panels")

        self.tileview = TileView()
        page = QWidget()
        lay = QVBoxLayout(page)
        lay.addWidget(self.tileview, 1)
        line = QHBoxLayout()
        for label, fn in (("Import image...", self.import_tile), ("Revert tile", self.revert_tile),
                          ("Use this image on every level...", self.import_everywhere)):
            b = QPushButton(label)
            b.clicked.connect(fn)
            line.addWidget(b)
        line.addStretch()
        lay.addLayout(line)
        self.tabs.addTab(page, "Textures")

        page = QWidget()
        lay = QVBoxLayout(page)
        self.enemy_note = QLabel()
        self.enemy_note.setWordWrap(True)
        lay.addWidget(self.enemy_note)
        self.enemy_boxes = []
        for lap in (1, 2):
            box = QGroupBox(f"Lap {lap}")
            grid = QHBoxLayout(box)
            row = []
            for _ in range(16):
                c = QComboBox()
                for cls, ty in n2o_tubes.ENEMY_CLASSES.items():
                    c.addItem("empty" if ty is None else f"{cls}", cls)
                c.currentIndexChanged.connect(self.enemy_edited)
                grid.addWidget(c)
                row.append(c)
            self.enemy_boxes.append(row)
            lay.addWidget(box)
        line = QHBoxLayout()
        for label, fn in (("Generate enemies for this tube", self.generate_enemies),
                          ("Revert enemies", self.revert_enemies)):
            b = QPushButton(label)
            b.clicked.connect(fn)
            line.addWidget(b)
        line.addStretch()
        lay.addLayout(line)
        lay.addWidget(QLabel("Each spawn picks one of the 16 slots at random: a class in 4 slots spawns "
                             "4 times as often as one in 1 slot; \"empty\" slots thin the waves out.\n"
                             "Class numbers are the game's own; unnamed ones show (tube N) = where the stock game first uses them."))
        lay.addStretch()
        self.tabs.addTab(page, "Enemies")
        root.addWidget(self.tabs, 1)

        side = QVBoxLayout()
        gen = QGroupBox("Generate")
        g = QVBoxLayout(gen)
        self.seed = QSpinBox()
        self.seed.setRange(0, 999999)
        self.seed.setValue(random.randrange(1000000))
        dice = QPushButton("New seed")
        dice.clicked.connect(lambda: self.seed.setValue(random.randrange(1000000)))
        line = QHBoxLayout()
        line.addWidget(QLabel("Seed"))
        line.addWidget(self.seed)
        line.addWidget(dice)
        g.addLayout(line)
        self.gen_path, self.gen_shapes, self.gen_colours, self.gen_enemies = (
            QCheckBox(t) for t in ("Path", "Shapes", "Colours", "Enemies"))
        for cb in (self.gen_path, self.gen_shapes, self.gen_colours, self.gen_enemies):
            cb.setChecked(True)
            g.addWidget(cb)
        self.theme = QComboBox()
        self.theme.addItems(["Random", *n2o_tubes.THEMES])
        line = QHBoxLayout()
        line.addWidget(QLabel("Theme"))
        line.addWidget(self.theme)
        g.addLayout(line)
        self.intensity = QDoubleSpinBox()
        self.intensity.setRange(0.2, 2.0)
        self.intensity.setSingleStep(0.1)
        self.intensity.setValue(1.0)
        self.pattern = QComboBox()
        self.pattern.addItems(n2o_tubes.PATTERNS)
        line = QHBoxLayout()
        line.addWidget(QLabel("Pattern"))
        line.addWidget(self.pattern)
        g.addLayout(line)
        line = QHBoxLayout()
        line.addWidget(QLabel("Intensity"))
        line.addWidget(self.intensity)
        g.addLayout(line)
        for label, fn in (("Generate this level", self.generate_one), ("Generate all 30", self.generate_all),
                          ("Revert this level", self.revert_one)):
            b = QPushButton(label)
            b.clicked.connect(fn)
            g.addWidget(b)
        side.addWidget(gen)

        budget = QGroupBox("Space (game's level buffer)")
        b = QVBoxLayout(budget)
        self.meter = QProgressBar()
        self.meter.setRange(0, n2o_trm.TRM_BUFFER)
        self.meter_label = QLabel()
        b.addWidget(self.meter)
        b.addWidget(self.meter_label)
        side.addWidget(budget)

        for label, fn in (("Load from disc", self.load_disc), ("Open project...", self.open_project),
                          ("Save project...", self.save_project), ("Use in game", self.use_in_game)):
            btn = QPushButton(label)
            btn.clicked.connect(fn)
            side.addWidget(btn)
        self.status = QLabel()
        self.status.setWordWrap(True)
        side.addWidget(self.status)
        side.addStretch()
        root.addLayout(side)

        self.repack_timer = QTimer(self, singleShot=True, interval=400, timeout=self.repack_current)
        self.load_disc()

    # -- data --------------------------------------------------------------
    def load_disc(self):
        disc = disc_path()
        try:
            trm = n2o_tubes.read_disc_file(disc, "PSXMAP.TRM")
        except (OSError, TypeError, ValueError) as e:
            self.status.setText(f"Could not read your disc ({disc}): {e}. Play once from the "
                                "launcher so game.toml names a .cue/.bin image.")
            return
        self.original = n2o_tubes.unpack_levels(trm)
        self.stock_enemies = n2o_tubes.read_enemy_tables(disc)
        self.enemies = bytearray(self.stock_enemies)
        self.label_enemy_classes()
        self.set_levels(self.original)
        self.status.setText("Loaded the original tubes from your disc.")

    def set_levels(self, datas):
        self.levels = [n2o_tubes.Level(d) for d in datas]
        self.status.setText("Measuring...")
        QApplication.processEvents()
        self.packed = [len(n2o_trm.pack(bytes(lv.data))) for lv in self.levels]
        self.update_meter()
        self.list.setCurrentRow(max(0, self.list.currentRow()))
        self.show_level(self.list.currentRow())

    def current(self):
        row = self.list.currentRow()
        return (self.levels[row], row) if self.levels and row >= 0 else (None, row)

    def show_level(self, row):
        level, row = self.current()
        if not level:
            return
        self.preview.cam = 0.0
        self.seek_slider.setRange(0, level.count - 1)
        self.preview.set_level(level, row)
        self.shapes.set_level(level)
        self.path.set_level(level)
        self.colours.set_level(level)
        self.tileview.set_level(level)
        self.paint_tex.blockSignals(True)
        self.paint_tex.clear()
        for tex, pair in sorted(self.colours.tex_map.items()):
            self.paint_tex.addItem(f"tex {tex} (tile {pair + 1})", tex)
        self.paint_tex.blockSignals(False)
        self.colours.paint_tex = self.paint_tex.currentData()
        self.show_enemies()

    def level_changed(self):
        self.show_level(self.list.currentRow())
        self.repack_timer.start()

    def repack_current(self):
        level, row = self.current()
        if level:
            self.packed[row] = len(n2o_trm.pack(bytes(level.data)))
            self.update_meter()

    def archive_size(self):
        size = 8 * n2o_trm.LEVELS
        for n in self.packed:
            size += n + (n & 1)
        return size + (-size % 4)

    def update_meter(self):
        size = self.archive_size()
        self.meter.setValue(min(size, n2o_trm.TRM_BUFFER))
        over = size > n2o_trm.TRM_BUFFER
        self.meter_label.setText(f"{size / 1024:.0f} of {n2o_trm.TRM_BUFFER / 1024:.0f} KB"
                                 + ("  -- TOO BIG: simplify colours or revert a level" if over else ""))

    # -- tools -------------------------------------------------------------
    def seek(self, v):
        self.preview.cam = float(v)
        self.preview.update()

    def pick_shape(self, s):
        self.shapes.shape = s
        self.shapes.update()

    def shape_tool(self, kind):
        level, _ = self.current()
        if not level:
            return
        s = self.shapes.shape
        pts = level.shape(s)
        if kind == "round":
            cx, cy = sum(p[0] for p in pts) / 16, sum(p[1] for p in pts) / 16
            r = sum(math.hypot(x - cx, y - cy) for x, y in pts) / 16
            new = [(cx + r * math.cos(math.atan2(y - cy, x - cx)), cy + r * math.sin(math.atan2(y - cy, x - cx)))
                   for x, y in pts]
        else:
            f = 0.9 if kind == "narrow" else 1.1
            new = [(x * f, y * f) for x, y in pts]
        for i, (x, y) in enumerate(new):
            level.set_point(s, i, x, y)
        self.level_changed()

    def smooth_path(self):
        level, _ = self.current()
        if not level:
            return
        n = level.count
        turns = [level.turn(k) for k in range(n)]
        for k in range(n):
            level.set_turn(k, *(sum(turns[(k + d) % n][j] for d in (-2, -1, 0, 1, 2)) / 5 for j in range(3)))
        self.level_changed()

    def scale_path(self, f):
        level, _ = self.current()
        if level:
            for k in range(level.count):
                level.set_turn(k, *(v * f for v in level.turn(k)))
            self.level_changed()

    def import_tile(self, path=None):
        level, _ = self.current()
        if not level or not self.tileview.pairs:
            return
        if not path:
            path, _ = QFileDialog.getOpenFileName(self, "Import a wall texture", str(Path.home()),
                                                  "Images (*.png *.jpg *.jpeg *.bmp *.gif *.webp)")
        src = QImage(path) if path else QImage()
        if src.isNull():
            return
        self.apply_image(level, self.tileview.pairs[self.tileview.selected], src)
        self.status.setText(f"Imported {Path(path).name} as tile {self.tileview.selected + 1}.")
        self.level_changed()

    @staticmethod
    def apply_image(level, pair, src):
        def rows(tile):
            img = src.scaled(tile.w, tile.h, Qt.IgnoreAspectRatio, Qt.SmoothTransformation)
            return [[img.pixelColor(x, y).getRgb()[:3] for x in range(tile.w)] for y in range(tile.h)]

        big, small = pair
        big_rows, small_rows = rows(big), rows(small)
        palette = n2o_tubes.quantize([p for r in big_rows for p in r])
        n2o_tubes.encode_tile(level, big, big_rows, palette)
        n2o_tubes.encode_tile(level, small, small_rows, palette)

    def import_everywhere(self, path=None):
        """The image becomes each level's most-used wall tile, on all 30 levels."""
        if not self.levels:
            return
        if not path:
            path, _ = QFileDialog.getOpenFileName(self, "Image for every level", str(Path.home()),
                                                  "Images (*.png *.jpg *.jpeg *.bmp *.gif *.webp)")
        src = QImage(path) if path else QImage()
        if src.isNull():
            return
        for row, level in enumerate(self.levels):
            self.status.setText(f"Applying to {LEVEL_NAMES[row]}...")
            QApplication.processEvents()
            pairs, tex_map, uses = n2o_tubes.tiles(level), n2o_tubes.tex_tiles(level), {}
            for k in range(level.count):
                for i in range(16):
                    pair = tex_map.get(level.tex_of(k, i)[0])
                    if pair is not None and not level.panel(k, i)[1] & 0x80:
                        uses[pair] = uses.get(pair, 0) + 1
            if uses:
                self.apply_image(level, pairs[max(uses, key=uses.get)], src)
                self.packed[row] = len(n2o_trm.pack(bytes(level.data)))
        self.update_meter()
        self.show_level(self.list.currentRow())
        self.status.setText(f"{Path(path).name} is now the main wall tile of every level.")

    def label_enemy_classes(self):
        """'13 (tube 4)': the first stock tube whose mix contains the class."""
        first = {}
        for stage in range(n2o_tubes.STAGES):
            for cls in self.stock_enemies[16 * stage:16 * stage + 16]:
                first.setdefault(cls, stage)
        for boxes in self.enemy_boxes:
            for c in boxes:
                for idx in range(c.count()):
                    cls = c.itemData(idx)
                    if n2o_tubes.ENEMY_CLASSES[cls] is None:
                        continue
                    where = first.get(cls)
                    name = n2o_tubes.ENEMY_NAMES.get(cls)
                    c.setItemText(idx, f"{cls} {name}" if name else f"{cls} (unused)" if where is None else
                                  f"{cls} (tube {where + 1})" if where < 15 else f"{cls} (lap 2)")

    def show_enemies(self):
        _, row = self.current()
        tube = row < 15 and len(self.enemies) == 16 * n2o_tubes.STAGES
        self.enemy_note.setText(f"{LEVEL_NAMES[row]}: enemy mix for lap 1 (stage {row + 1}) and lap 2 "
                                f"(stage {row + 16})." if tube else
                                "Bonus tracks spawn pickups, not enemies: pick a tube to edit its enemies.")
        for lap, boxes in enumerate(self.enemy_boxes):
            for i, c in enumerate(boxes):
                c.blockSignals(True)
                c.setEnabled(tube)
                if tube:
                    c.setCurrentIndex(max(0, c.findData(self.enemies[16 * (row + 15 * lap) + i])))
                c.blockSignals(False)

    def enemy_edited(self):
        _, row = self.current()
        if row < 15 and self.enemies:
            for lap, boxes in enumerate(self.enemy_boxes):
                for i, c in enumerate(boxes):
                    self.enemies[16 * (row + 15 * lap) + i] = c.currentData()

    def generate_enemies(self):
        _, row = self.current()
        if row < 15 and self.enemies:
            n2o_tubes.gen_enemies(self.enemies, row, random.Random(self.seed.value() * 31 + row),
                                  self.intensity.value())
            self.show_enemies()

    def revert_enemies(self):
        _, row = self.current()
        if row < 15 and self.stock_enemies:
            for s in (row, row + 15):
                self.enemies[16 * s:16 * s + 16] = self.stock_enemies[16 * s:16 * s + 16]
            self.show_enemies()

    def set_panel_view(self, index):
        self.colours.show_tiles = index == 1
        self.colours.update()

    def fill_tiles(self):
        level, _ = self.current()
        tex = self.paint_tex.currentData()
        if level and tex is not None:
            for k in range(level.count):
                for i in range(16):
                    level.set_tex(k, i, tex)
            self.level_changed()

    def revert_tile(self):
        level, row = self.current()
        if not level or not self.original or not self.tileview.pairs:
            return
        stock = n2o_tubes.Level(self.original[row])
        for tile in self.tileview.pairs[self.tileview.selected]:
            for o, n in ((tile.clut, 32), (tile.img, tile.w * tile.h // 2)):
                level.data[o:o + n] = stock.data[o:o + n]
        self.level_changed()

    def generate_level(self, row, rng):
        if self.gen_enemies.isChecked() and row < 15 and self.enemies:
            n2o_tubes.gen_enemies(self.enemies, row, rng, self.intensity.value())
        n2o_tubes.generate(self.levels[row], rng, self.gen_path.isChecked(), self.gen_shapes.isChecked(),
                           self.gen_colours.isChecked(), self.theme.currentText(),
                           self.intensity.value(), bonus=row >= 15, pattern=self.pattern.currentText())

    def generate_one(self):
        level, row = self.current()
        if level:
            self.generate_level(row, random.Random(self.seed.value() * 31 + row))
            self.level_changed()

    def generate_all(self):
        if not self.levels:
            return
        for row in range(len(self.levels)):
            self.status.setText(f"Generating {LEVEL_NAMES[row]}...")
            QApplication.processEvents()
            self.generate_level(row, random.Random(self.seed.value() * 31 + row))
            self.packed[row] = len(n2o_trm.pack(bytes(self.levels[row].data)))
        self.update_meter()
        self.show_level(self.list.currentRow())
        self.status.setText(f"Generated all 30 from seed {self.seed.value()}.")

    def revert_one(self):
        level, row = self.current()
        if level and self.original:
            self.levels[row] = n2o_tubes.Level(self.original[row])
            self.level_changed()

    # -- files -------------------------------------------------------------
    def save_project(self):
        if not self.levels:
            return
        path, _ = QFileDialog.getSaveFileName(self, "Save tube project", str(Path.home() / "my-tubes.n2otubes"),
                                              "N2O tube projects (*.n2otubes)")
        if path:
            with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
                z.writestr("project.json", json.dumps({"format": 1, "seed": self.seed.value()}))
                for i, lv in enumerate(self.levels):
                    z.writestr(f"level{i:02d}.bin", bytes(lv.data))
                if self.enemies:
                    z.writestr("enemies.bin", bytes(self.enemies))
            self.status.setText(f"Saved {Path(path).name}.")

    def open_project(self):
        path, _ = QFileDialog.getOpenFileName(self, "Open tube project", str(Path.home()),
                                              "N2O tube projects (*.n2otubes)")
        if not path:
            return
        try:
            with zipfile.ZipFile(path) as z:
                meta = json.loads(z.read("project.json"))
                datas = [z.read(f"level{i:02d}.bin") for i in range(n2o_trm.LEVELS)]
                enemies = z.read("enemies.bin") if "enemies.bin" in z.namelist() else None
        except (OSError, KeyError, ValueError, zipfile.BadZipFile) as e:
            QMessageBox.warning(self, "Open project", f"Not a tube project: {e}")
            return
        self.seed.setValue(int(meta.get("seed", 0)))
        if enemies and len(enemies) == 16 * n2o_tubes.STAGES:
            self.enemies = bytearray(enemies)
        self.set_levels(datas)
        self.status.setText(f"Opened {Path(path).name}.")

    def use_in_game(self):
        if not self.levels:
            return
        self.status.setText("Building the level archive...")
        QApplication.processEvents()
        try:
            trm = n2o_tubes.pack_levels([lv.data for lv in self.levels])
        except ValueError as e:
            self.status.setText(str(e))
            return
        EDITOR_TRM.parent.mkdir(parents=True, exist_ok=True)
        EDITOR_TRM.write_bytes(trm)
        if self.enemies:
            EDITOR_ENEMIES.write_bytes(bytes(self.enemies))
        self.status.setText("Saved for the game. In the launcher, tick "
                            "\"Play my tubes from the tube editor\" and press Play.")


if __name__ == "__main__":
    app = QApplication(sys.argv)
    win = Editor()
    win.resize(1200, 720)
    win.show()
    sys.exit(app.exec())
