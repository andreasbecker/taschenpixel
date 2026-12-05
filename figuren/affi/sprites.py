#!/usr/bin/env python3
"""Bilder der Figur „Affi“ → figuren/affi/figur_sprites.h (Platzhalter-Pixel-Art).

Aufruf:  python3 figuren/affi/sprites.py            → schreibt figur_sprites.h
         python3 figuren/affi/sprites.py --preview  → nur ASCII-Vorschau

Liefert dieselben Namen wie figuren/muhli/sprites.py (dort die Liste). Augen und Mund sitzen
an denselben Stellen wie bei Muhli, darum passen auch die Varianten-Abzeichen (von Muhli
übernommen) und die Treffer-Rechtecke in figur.h.
"""
import importlib.util
import sys
from pathlib import Path

HIER = Path(__file__).resolve().parent
sys.path.insert(0, str(HIER.parent.parent / "tools"))
from make_placeholder_sprites import blank, ellipse, emit, from_ascii, preview, pts, shift_x  # noqa: E402

# Muhlis Augen, Münder und Varianten-Abzeichen wiederverwenden
_spec = importlib.util.spec_from_file_location("muhli_sprites", HIER.parent / "muhli" / "sprites.py")
muhli = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(muhli)
EYES, MOUTHS, VAR_VERSATZ = muhli.EYES, muhli.MOUTHS, muhli.VAR_VERSATZ


def innen(g, x, y):
    return 0 <= y < len(g) and 0 <= x < len(g[0]) and g[y][x]


def umriss(form):
    """Nur der Rand einer Fläche (Pixel mit mindestens einem leeren Nachbarn)."""
    h, w = len(form), len(form[0])
    out = blank(w, h)
    for y in range(h):
        for x in range(w):
            if form[y][x] and not all(innen(form, x + dx, y + dy)
                                      for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                out[y][x] = 1
    return out


def kopf(schopf=0, arme=False, schwanz=False):
    """Affenkopf 32×32: runder Kopf mit Ohren, Gesicht als schwarze Linie (zwei Augenbögen
    und Schnauze), Nasenlöcher. schopf 0–2 = Haarbüschel oben, dazu Arme/Schwanz."""
    g = blank(32, 32)
    ellipse(g, 15.5, 16.5, 11.2, 12.2)            # Kopf (Zeilen 4–28)
    for cx in (2.5, 28.5):                        # Ohren
        ellipse(g, cx, 14.5, 2.9, 3.6)
    for cx in (2.5, 28.5):                        # Ohr innen
        ellipse(g, cx, 14.5, 1.2, 1.8, 0)
    gesicht = blank(32, 32)
    ellipse(gesicht, 11.5, 14.0, 4.6, 4.4)
    ellipse(gesicht, 19.5, 14.0, 4.6, 4.4)
    ellipse(gesicht, 15.5, 23.0, 7.4, 5.2)
    for y, zeile in enumerate(umriss(gesicht)):
        for x, v in enumerate(zeile):
            if v:
                g[y][x] = 0
    pts(g, [(14, 21), (17, 21)], 0)               # Nasenlöcher
    büschel = [
        [],
        [(15, 3), (16, 2), (17, 2)],
        [(13, 3), (14, 2), (15, 1), (16, 1), (17, 2), (18, 3), (15, 2), (16, 2)],
    ][schopf]
    pts(g, büschel, 1)
    if arme:  # Arme: von der Schulter schräg nach außen, unten eine Hand
        for y in range(19, 29):
            x = 4 - (y - 19) // 3
            for xx in (x, x + 1):
                g[y][xx] = g[y][31 - xx] = 1
        for xx in range(0, 4):
            g[29][xx] = g[29][31 - xx] = 1
    if schwanz:  # Schwanz rechts unten, nach oben eingerollt
        pts(g, [(26, 27), (27, 27), (28, 26), (29, 25), (29, 24), (29, 23), (28, 22), (27, 22),
                (27, 23)], 1)
    return ["".join("#" if v else "." for v in row) for row in g]


KIND_BASE = kopf(schopf=1)
JUNG_BASE = kopf(schopf=2, schwanz=True)
ERW_BASE = kopf(schopf=2, arme=True)


def affe(eyes="open", mouth="smile", squish=0, base=None):
    g = from_ascii(base or KIND_BASE)
    pts(g, EYES[eyes], 0)
    pts(g, MOUTHS[mouth], 0)
    if squish:
        g = [[0] * 32] * squish + g[: 32 - squish]
    return g


def baby(eyes="open", mouth="smile", squish=0):
    """Baby-Äffchen: ohne Haarbüschel, 3 px tiefer (wirkt kleiner)."""
    g = affe(eyes, mouth, base=kopf(schopf=0))
    return [[0] * 32] * (3 + squish) + g[: 32 - 3 - squish]


def stufe(prefix, bild):
    return {
        f"{prefix}_HOP_1": bild("open", "smile"),
        f"{prefix}_HOP_2": bild("open", "smile", squish=1),
        f"{prefix}_HAPPY": bild("happy", "big"),
        f"{prefix}_SAD": bild("sad", "frown"),
        f"{prefix}_EAT": bild("closed", "open"),
        f"{prefix}_SLEEP": bild("closed", "flat", squish=1),
        f"{prefix}_LINKS": bild("left", "smile"),
        f"{prefix}_RECHTS": bild("right", "smile"),
    }


def mit_base(base):
    return lambda e, m, squish=0: affe(e, m, squish, base=base)


KIND_BABY = {**stufe("FIG_BABY", baby), **stufe("FIG_KIND", mit_base(KIND_BASE))}
STUFEN = {**stufe("FIG_JUNG", mit_base(JUNG_BASE)), **stufe("FIG_ERW", mit_base(ERW_BASE))}

KOKOSNUSS = [  # 24×24, Kokosnuss mit Fasern und den drei „Augen“
    "........................",
    "........................",
    "........................",
    "........########........",
    "......############......",
    ".....####.##.##.###.....",
    "....###..........###....",
    "...###...##..##...###...",
    "...##..............##...",
    "..##.......##.......##..",
    "..##.#............#.##..",
    "..##................##..",
    "..##..#..........#..##..",
    "..##................##..",
    "..##...#........#...##..",
    "...##..............##...",
    "...###..#......#..###...",
    "....###..........###....",
    ".....####......####.....",
    "......############......",
    "........########........",
    "........................",
    "........................",
    "........................",
]
EI = {
    "FIG_EI_1": from_ascii(KOKOSNUSS),
    "FIG_EI_2": shift_x(from_ascii(KOKOSNUSS), -2),
}

RITUAL = {
    "FIG_RITUAL_BILD": from_ascii([  # 16×16 Bananenstaude: Bananen sind reif
        "......##........",
        ".....#..#.......",
        "......##........",
        ".....####.......",
        "....#.##.#......",
        "...#..##..#.....",
        "..##..##..##....",
        "..#...##...#....",
        ".##..####..##...",
        ".#..#.##.#..#...",
        ".#.#..##..#.#...",
        "##.#..##..#.##..",
        "#..#......#..#..",
        "#..##....##..#..",
        "##..#....#..##..",
        ".##........##...",
    ]),
    "FIG_PRODUKT_BILD": from_ascii([  # 8×8 Banane
        "......#.",
        "......##",
        ".....##.",
        ".....##.",
        "....##..",
        "..###...",
        "####....",
        ".##.....",
    ]),
    "FIG_BELOHNUNG_BILD": from_ascii([  # 8×8 Mütze mit Bommel
        "...##...",
        "...##...",
        "..####..",
        ".######.",
        ".#.#.##.",
        "########",
        "#.#.#.##",
        "########",
    ]),
    "FIG_MAHLZEIT_BILD": from_ascii([  # 16×16 Schale mit Bananen
        "................",
        "..........##....",
        ".........#..#...",
        "....##...#..#...",
        "...#..#..#.#....",
        "...#...#.##.....",
        "....#...#.......",
        ".....####.......",
        "................",
        "################",
        "#..............#",
        ".#............#.",
        "..#..........#..",
        "...##......##...",
        ".....######.....",
        "................",
    ]),
}

VARIANTEN_REIHENFOLGE = ["FIG_VAR_SPORT", "FIG_VAR_KUSCHEL", "FIG_VAR_VIELFRASS", "FIG_VAR_FORSCHER"]

KOPF = """#pragma once
// Bilder der Figur „Affi“ – ERZEUGT von figuren/affi/sprites.py (nicht von Hand ändern,
// sondern dort; eigene Pixel-Art wie in src/sprites.h beschrieben über die Arrays kopieren).
// Wird am Ende von src/sprites.h eingebunden.

namespace sprites {

"""

ENDE = """// Abzeichen der erwachsenen Varianten (wie bei Muhli, siehe figuren/muhli/figur_sprites.h)
struct FigurVariante {
  const Sprite *maske, *bild;
  int8_t dx, dy;
};
const FigurVariante FIG_VARIANTEN[] = {
    {nullptr, nullptr, 0, 0},  // Keine
%s
};

// Wo Zubehör auf dem 32×32-Bild sitzt
constexpr int FIG_BELOHNUNG_X = 12, FIG_BELOHNUNG_Y = 0;  // Mütze oben auf dem Kopf
constexpr int FIG_HUT_X = 8, FIG_HUT_Y = -3;              // Forscherhut (verdeckt die Mütze)
constexpr int FIG_HUT_Y_BABY = 0;

// Bilder fürs tägliche Ritual (Bananen pflücken) und die Mahlzeit
constexpr const Sprite* FIG_RITUAL = &FIG_RITUAL_BILD;        // Bananen sind reif
constexpr const Sprite* FIG_PRODUKT = &FIG_PRODUKT_BILD;      // eine Banane
constexpr const Sprite* FIG_BELOHNUNG = &FIG_BELOHNUNG_BILD;  // Mütze
constexpr const Sprite* FIG_MAHLZEIT = &FIG_MAHLZEIT_BILD;    // Schale mit Bananen

}  // namespace sprites
"""


def gruppen():
    return [
        ("Baby (FIG_BABY_*) und Kind (FIG_KIND_*), 32×32", KIND_BABY),
        ("Jung (FIG_JUNG_*) und Erwachsen (FIG_ERW_*), 32×32", STUFEN),
        ("Varianten (Overlay + Maske, von Muhli)", muhli.varianten()),
        ("Ei (Kokosnuss), 24×24", EI),
        ("Ritual, Ertrag, Belohnung, Mahlzeit", RITUAL),
    ]


def main():
    if "--preview" in sys.argv:
        for titel, bilder in gruppen():
            print("=====", titel)
            for name, g in bilder.items():
                print(name)
                print("\n".join(preview(g)))
                print()
        return
    teile = [KOPF]
    for titel, bilder in gruppen():
        teile.append(f"// ===================== {titel}\n\n")
        for name, g in bilder.items():
            teile.append(emit(name, g) + "\n")
    zeilen = []
    for name in VARIANTEN_REIHENFOLGE:
        dx, dy = VAR_VERSATZ[name]
        zeilen.append(f"    {{&{name}_MASKE, &{name}, {dx}, {dy}}},")
    teile.append(ENDE % "\n".join(zeilen))
    ziel = HIER / "figur_sprites.h"
    ziel.write_text("".join(teile), encoding="utf-8")
    print(f"geschrieben: {ziel}")


if __name__ == "__main__":
    main()
