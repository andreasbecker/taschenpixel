#!/usr/bin/env python3
"""Bilder der Figur „Muhli“ → figuren/muhli/figur_sprites.h (Platzhalter-Pixel-Art).

Aufruf:  python3 figuren/muhli/sprites.py            → schreibt figur_sprites.h
         python3 figuren/muhli/sprites.py --preview  → nur ASCII-Vorschau

Jede Figur liefert dieselben Namen (der Code kennt nur diese):
  FIG_BABY_*, FIG_KIND_*, FIG_JUNG_*, FIG_ERW_*  je 8 Bilder 32×32: HOP_1, HOP_2 (1 px tiefer),
                                                 HAPPY, SAD, EAT, SLEEP (1 px tiefer), LINKS, RECHTS
  FIG_EI_1, FIG_EI_2                             24×24, vor dem Schlüpfen (normal, wackelnd)
  FIG_VARIANTEN[]                                Abzeichen der Varianten (Overlay + Maske + Versatz)
  FIG_BELOHNUNG_X/Y, FIG_HUT_X/Y/Y_BABY          wo Zubehör auf dem Bild sitzt
  FIG_RITUAL, FIG_PRODUKT, FIG_BELOHNUNG         Bilder fürs tägliche Ritual (Zeiger)
  FIG_MAHLZEIT                                   Mahlzeit im Essen-Menü (Zeiger, 16×16)
Hilfsfunktionen (from_ascii, emit, …) kommen aus tools/make_placeholder_sprites.py.
"""
import sys
from pathlib import Path

HIER = Path(__file__).resolve().parent
sys.path.insert(0, str(HIER.parent.parent / "tools"))
from make_placeholder_sprites import blank, ellipse, emit, from_ascii, preview, pts, rect, shift_x  # noqa: E402

# ---------------------------------------------------------------- Muhli (32×32)
COW_BASE = [  # Kuhkopf von vorn, ohne Augen und Mund
    "................................",
    ".......##..............##.......",  # Hörner
    ".......##..............##.......",
    "........##............##........",
    ".........##############.........",
    "........################........",
    ".......###....###########.......",  # Fleck links
    ".......##.....###########.......",
    ".#########...##################.",  # Ohren
    ".##############################.",
    ".##############################.",
    "..############################..",
    ".......##################.......",
    ".......##################.......",  # Augenzeilen 13–15
    ".......##################.......",
    ".......##################.......",
    ".......#############....#.......",  # Fleck rechts
    ".......##..............##.......",  # Kante zum Maul
    "......####################......",  # Maul
    ".....######################.....",
    ".....######################.....",
    ".....#####..########..#####.....",  # Nasenlöcher
    ".....#####..########..#####.....",
    ".....######################.....",
    ".....######################.....",  # Mundzeilen 24–26
    ".....######################.....",
    "......####################......",
    ".......##################.......",
    ".........##############.........",
    "................................",
    "................................",
    "................................",
]

EYES = {  # schwarze Pixel (x, y)
    "open": [(x, y) for x in (11, 12, 19, 20) for y in (13, 14, 15)],
    "left": [(x, y) for x in (9, 10, 17, 18) for y in (13, 14, 15)],    # schaut nach links
    "right": [(x, y) for x in (13, 14, 21, 22) for y in (13, 14, 15)],  # schaut nach rechts
    "closed": [(x, 15) for x in (10, 11, 12, 13, 18, 19, 20, 21)],
    "happy": [(10, 15), (11, 14), (12, 14), (13, 15), (18, 15), (19, 14), (20, 14), (21, 15)],
    "sad": [(x, y) for x in (11, 12, 19, 20) for y in (14, 15)]
    + [(10, 13), (11, 12), (21, 13), (20, 12), (10, 16)],  # Brauen + Träne
}
MOUTHS = {
    "smile": [(12, 24), (19, 24)] + [(x, 25) for x in range(13, 19)],
    "frown": [(12, 25), (19, 25)] + [(x, 24) for x in range(13, 19)],
    "open": [(x, 24) for x in range(14, 18)] + [(x, 25) for x in range(13, 19)]
    + [(x, 26) for x in range(14, 18)],
    "big": [(x, 24) for x in range(12, 20)] + [(x, 25) for x in range(13, 19)]
    + [(x, 26) for x in range(14, 18)],
    "flat": [(x, 25) for x in range(14, 18)],
}


def cow(eyes="open", mouth="smile", squish=0, base=None):
    """Muhli. squish=1 verschiebt alles 1 px nach unten (zweites Hüpf-/Atem-Bild).
    base = anderes Grundbild (Jungkuh, Kuh) mit Augen und Maul an denselben Stellen."""
    g = from_ascii(base or COW_BASE)
    pts(g, EYES[eyes], 0)
    pts(g, MOUTHS[mouth], 0)
    if squish:
        g = [[0] * 32] * squish + g[: 32 - squish]
    return g


def baby(eyes="open", mouth="smile", squish=0):
    """Baby-Kälbchen: wie Muhli, aber ohne Hörner und 3 px tiefer (wirkt kleiner)."""
    g = cow(eyes, mouth)
    for y in range(1, 4):
        g[y] = [0] * 32
    g = [[0] * 32] * (3 + squish) + g[: 32 - 3 - squish]
    return g


HEUBALLEN = [  # 24×24, runder Heuballen mit Halmen
    "........................",
    "........................",
    "........########........",
    "......############......",
    ".....##############.....",
    "....#..#..#..#..#..#....",
    "...####################.",
    "...#..#..#..#..#..#..##.",
    "..######################",
    "..#.##.##.##.##.##.##.##",
    "..######################",
    "..##..#..#..#..#..#..###",
    "..######################",
    "..#.##.##.##.##.##.##.##",
    "..######################",
    "...#..#..#..#..#..#..##.",
    "...####################.",
    "....#..#..#..#..#..#....",
    ".....##############.....",
    "......############......",
    "........########........",
    "........................",
    "........................",
    "........................",
]


KIND_BABY = {
    "FIG_KIND_HOP_1": cow("open", "smile"),
    "FIG_KIND_HOP_2": cow("open", "smile", squish=1),
    "FIG_KIND_HAPPY": cow("happy", "big"),
    "FIG_KIND_SAD": cow("sad", "frown"),
    "FIG_KIND_EAT": cow("closed", "open"),
    "FIG_KIND_SLEEP": cow("closed", "flat", squish=1),
    "FIG_KIND_LINKS": cow("left", "smile"),
    "FIG_KIND_RECHTS": cow("right", "smile"),
    "FIG_BABY_HOP_1": baby("open", "smile"),
    "FIG_BABY_HOP_2": baby("open", "smile", squish=1),
    "FIG_BABY_HAPPY": baby("happy", "big"),
    "FIG_BABY_SAD": baby("sad", "frown"),
    "FIG_BABY_EAT": baby("closed", "open"),
    "FIG_BABY_SLEEP": baby("closed", "flat", squish=1),
    "FIG_BABY_LINKS": baby("left", "smile"),
    "FIG_BABY_RECHTS": baby("right", "smile"),
}


# ------------------------------------------ Jungkuh und Kuh (32×32, wie PET_*)
# Gleicher Kopf wie das Kälbchen (Augen, Maul, Kopf-Oberkante Zeile 4, Kinn Zeile 28),
# nur Hörner, Flecken und bei der Kuh der Körper hinter dem Kopf sind anders.
HOERNER_JUNG = [  # linke Hälfte der Zeilen 0–3, wird nach rechts gespiegelt
    "....#...........",
    "....##..........",
    ".....###........",
    ".......###......",
]
HOERNER_KUH = [  # große, weit ausladende Hörner
    ".##.............",
    ".###............",
    "..#####.........",
    "....######......",
]
FLECKEN_JUNG = [  # zusätzliche schwarze Flecken (x, y): auf beiden Ohren
    (3, 9), (4, 9), (3, 10), (27, 9), (28, 9), (28, 10), (29, 10),
]
FLECKEN_KUH = [  # Ohren (größer als bei der Jungkuh)
    (2, 9), (3, 9), (4, 9), (3, 10), (4, 10),
    (26, 9), (27, 9), (28, 9), (27, 10), (28, 10), (29, 10),
]
# Körper der Kuh, links und rechts hinter dem Kopf hervorschauend (mit 1 px Abstand):
# links Brust + Vorderbein mit Huf, rechts Bauch + Euter mit zwei Zitzen.
KUH_KOERPER_LINKS = {  # Zeile: Spalten 0–6
    13: "######.", 14: "#..###.", 15: "#...##.", 16: "##.###.", 17: "######.",
    18: ".####..", 19: ".###...", 20: ".###...", 21: ".###...", 22: ".###...",
    23: ".###...", 24: ".###...", 25: ".###...", 26: ".###...", 27: "#####..",
    28: "##.##..",
}
KUH_KOERPER_RECHTS = {  # Zeile: Spalten 25–31
    13: "..#####", 14: "..###.#", 15: "..##..#", 16: "..##.##", 17: "..#####",
    18: "..#####", 19: "...####", 20: "...####",
    22: "...###.", 23: "...####", 24: "...####", 25: "...###.",  # Euter
    26: "...#.#.", 27: "...#.#.",                                # Zitzen
}


def stufen_basis(hoerner, flecken, links=None, rechts=None):
    """Grundbild (ASCII) für Jungkuh/Kuh aus dem Kälbchen-Kopf."""
    g = from_ascii(COW_BASE)
    for y in range(4):
        g[y] = [0] * 32
        for x, c in enumerate(hoerner[y]):
            if c == "#":
                g[y][x] = g[y][31 - x] = 1
    pts(g, flecken, 0)
    for teil, x0 in ((links or {}, 0), (rechts or {}, 25)):
        for y, zeile in teil.items():
            for i, c in enumerate(zeile):
                if c == "#":
                    g[y][x0 + i] = 1
    return ["".join("#" if v else "." for v in row) for row in g]


JUNG_BASE = stufen_basis(HOERNER_JUNG, FLECKEN_JUNG)
KUH_BASE = stufen_basis(HOERNER_KUH, FLECKEN_KUH, KUH_KOERPER_LINKS, KUH_KOERPER_RECHTS)


def stufe(prefix, base):
    """Die 8 Bilder einer Stufe, genau wie PET_* (gleiche Augen/Maul/Stauchung)."""
    return {
        f"{prefix}_HOP_1": cow("open", "smile", base=base),
        f"{prefix}_HOP_2": cow("open", "smile", squish=1, base=base),
        f"{prefix}_HAPPY": cow("happy", "big", base=base),
        f"{prefix}_SAD": cow("sad", "frown", base=base),
        f"{prefix}_EAT": cow("closed", "open", base=base),
        f"{prefix}_SLEEP": cow("closed", "flat", squish=1, base=base),
        f"{prefix}_LINKS": cow("left", "smile", base=base),
        f"{prefix}_RECHTS": cow("right", "smile", base=base),
    }


STUFEN = {**stufe("FIG_JUNG", JUNG_BASE), **stufe("FIG_ERW", KUH_BASE)}


# ------------------------------- Kuh-Varianten: Overlay + Maske (auf KUH_* gezeichnet)
# Zeichnen: erst VAR_*_MASKE schwarz löschen, dann VAR_* weiß setzen, beide am selben
# Versatz VAR_VERSATZ (relativ zur linken oberen Ecke des KUH-Sprites; bei HOP_2 und
# SLEEP ist die Kuh 1 px tiefer → dy + 1).
VAR_VERSATZ = {
    "FIG_VAR_SPORT": (4, 7),
    "FIG_VAR_KUSCHEL": (12, 3),
    "FIG_VAR_VIELFRASS": (8, 27),
    "FIG_VAR_FORSCHER": (4, 8),
}


def dehnen(g):
    """Fläche um 1 px in alle 8 Richtungen vergrößern."""
    h, w = len(g), len(g[0])
    out = blank(w, h)
    for y in range(h):
        for x in range(w):
            if any(g[y + dy][x + dx] for dy in (-1, 0, 1) for dx in (-1, 0, 1)
                   if 0 <= y + dy < h and 0 <= x + dx < w):
                out[y][x] = 1
    return out


def var_aus_ascii(rows):
    """'#' = weiß, 'o' = schwarz innerhalb der Form. Maske = Form + 1 px schwarzer Rand."""
    form = [[1 if c in "#o" else 0 for c in r] for r in rows]
    return from_ascii(rows), dehnen(form)


def var_schwarz_mit_rand(schwarz, frei=(), erlaubt=None):
    """Schwarze Form mit 1 px weißem Rand (sichtbar auf weißem Fell und auf Flecken).
    Pixel in `frei` (z. B. Augen) bleiben unberührt; den weißen Rand gibt es nur,
    wo `erlaubt` (falls angegeben) gesetzt ist."""
    rand = dehnen(schwarz)
    h, w = len(schwarz), len(schwarz[0])
    maske, overlay = blank(w, h), blank(w, h)
    for y in range(h):
        for x in range(w):
            if (x, y) in frei:
                continue
            weiss = rand[y][x] and not schwarz[y][x] and (erlaubt is None or erlaubt[y][x])
            maske[y][x] = 1 if schwarz[y][x] or weiss else 0
            overlay[y][x] = 1 if weiss else 0
    return overlay, maske


SPORT = [  # Stirnband quer über die Stirn (Zeilen 8–10), gepunktet
    "........................",
    "...##################...",
    "...#o#o#o#o#o#o#o#o#o#..",
    "...##################...",
    "........................",
]
KUSCHEL = [  # Herz-Fleck auf der Stirn (schwarz, weißer Rand)
    "................",
    "................",
    "....##.##.......",
    "...#######......",
    "...#######......",
    "....#####.......",
    ".....###........",
    "......#.........",
    "................",
]
VIELFRASS = [  # Lätzchen unter dem Maul (Zeilen 28–33), mit Krümeln
    "................",
    "..############..",
    "..#oooooooooo#..",
    "..#oo#oooo#oo#..",
    "...#oooo#ooo#...",
    "....#o#oooo#....",
    ".....######.....",
    "................",
]


def brille():
    """Runde Brille um beide Augen (Augen-Mitten x 12 und 20, y 14,5 im Sprite)."""
    dx, dy = VAR_VERSATZ["FIG_VAR_FORSCHER"]
    g = blank(24, 16)
    for cx in (12, 20):
        ellipse(g, cx - dx, 14.5 - dy, 4.6, 4.4)
    for cx in (12, 20):
        ellipse(g, cx - dx, 14.5 - dy, 3.6, 3.4, 0)
    # Augen (alle Blickrichtungen, Brauen, Träne; auch 1 px tiefer) nicht anfassen
    frei = set()
    for e in EYES.values():
        for x, y in e:
            for s in (0, 1):
                frei.add((x - dx, y + s - dy))
    # weißer Rand nur innerhalb des Kopfs (sonst füllt er die Lücke zum Körper)
    kopf = blank(24, 16)
    for y in range(16):
        zeile = COW_BASE[y + dy]
        if "#" in zeile:
            for x in range(zeile.index("#"), zeile.rindex("#") + 1):
                if 0 <= x - dx < 24:
                    kopf[y][x - dx] = 1
    return var_schwarz_mit_rand(g, frei, kopf)


def varianten():
    out = {}
    sport = var_aus_ascii(SPORT)
    kuschel = var_schwarz_mit_rand(from_ascii(KUSCHEL))
    vielfrass = var_aus_ascii(VIELFRASS)
    for name, (overlay, maske) in (("FIG_VAR_SPORT", sport), ("FIG_VAR_KUSCHEL", kuschel),
                                   ("FIG_VAR_VIELFRASS", vielfrass), ("FIG_VAR_FORSCHER", brille())):
        out[name + "_MASKE"] = maske
        out[name] = overlay
    return out


def mit_variante(g, name, squish=0):
    """Vorschau: Variante auf ein KUH-Bild legen (wie später im Display-Code)."""
    g = [r[:] for r in g] + blank(32, 2)  # Lätzchen hängt unter das Kinn
    v = varianten()
    dx, dy = VAR_VERSATZ[name]
    dy += squish
    for bild, wert in ((v[name + "_MASKE"], 0), (v[name], 1)):
        for y, r in enumerate(bild):
            for x, p in enumerate(r):
                if p and 0 <= y + dy < len(g) and 0 <= x + dx < 32:
                    g[y + dy][x + dx] = wert
    return g

# Heuballen, 24×24 (Spieldesign 11: 2 Bilder, normal und wackelnd)
BALE = {
    "FIG_EI_1": from_ascii(HEUBALLEN),
    "FIG_EI_2": shift_x(from_ascii(HEUBALLEN), -2),
}

VARIANTEN_REIHENFOLGE = ["FIG_VAR_SPORT", "FIG_VAR_KUSCHEL", "FIG_VAR_VIELFRASS", "FIG_VAR_FORSCHER"]

KOPF = """#pragma once
// Bilder der Figur „Muhli“ – ERZEUGT von figuren/muhli/sprites.py (nicht von Hand ändern,
// sondern dort; eigene Pixel-Art wie in src/sprites.h beschrieben über die Arrays kopieren).
// Wird am Ende von src/sprites.h eingebunden.

namespace sprites {

"""

ENDE = """// Abzeichen der erwachsenen Varianten (Reihenfolge wie game::Variante, [0] = Keine):
// erst maske mit Farbe 0 löschen, dann bild setzen; Versatz zur linken oberen Ecke des
// FIG_ERW-Bilds (bei HOP_2 und SLEEP 1 px tiefer).
struct FigurVariante {
  const Sprite *maske, *bild;
  int8_t dx, dy;
};
const FigurVariante FIG_VARIANTEN[] = {
    {nullptr, nullptr, 0, 0},  // Keine
%s
};

// Wo Zubehör auf dem 32×32-Bild sitzt (linke obere Ecke des Zubehörs)
constexpr int FIG_BELOHNUNG_X = 13, FIG_BELOHNUNG_Y = 27;  // Kuhglocke unter dem Maul
constexpr int FIG_HUT_X = 8, FIG_HUT_Y = -3;               // Forscherhut zwischen den Hörnern
constexpr int FIG_HUT_Y_BABY = 0;                          // Baby: Kopf 3 px tiefer, keine Hörner

// Bilder fürs tägliche Ritual (Muhli: Melken). Gemeinsame Bilder aus src/sprites.h.
constexpr const Sprite* FIG_RITUAL = &FOOD_EIMER;     // Ritual fällig (oben rechts)
constexpr const Sprite* FIG_PRODUKT = &SYM_FLASCHE;   // Ertrag (Hafermilch-Flasche)
constexpr const Sprite* FIG_BELOHNUNG = &SYM_GLOCKE;  // nach 7 Tagen Serie (Kuhglocke)
constexpr const Sprite* FIG_MAHLZEIT = &FOOD_MAHLZEIT; // Mahlzeit im Essen-Menü (Napf mit Heu)

}  // namespace sprites
"""


def gruppen():
    return [
        ("Baby (FIG_BABY_*) und Kind (FIG_KIND_*), 32×32", KIND_BABY),
        ("Jung (FIG_JUNG_*) und Erwachsen (FIG_ERW_*), 32×32", STUFEN),
        ("Varianten (Overlay + Maske)", varianten()),
        ("Ei (vor dem Schlüpfen), 24×24", BALE),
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
