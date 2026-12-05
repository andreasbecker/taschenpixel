#!/usr/bin/env python3
"""Erzeugt einfache 3D-Klötzchen-Modelle (VRML) für die eigenen Footprints.

Nur zur Ansicht und für die Höhenplanung im Gehäuse, keine exakten Modelle.
Koordinaten wie im Footprint (mm, Ursprung = Pin 1, y nach unten, z nach oben).
KiCad liest .wrl in Einheiten von 0,1 Zoll (2,54 mm) mit y nach oben – das rechnet `box` um.

Aufruf: python3 lib/make_3d_models.py  (schreibt nach lib/3d/)
"""
from pathlib import Path

OUT = Path(__file__).parent / "3d"

FARBEN = {
    "platine_blau": (0.10, 0.20, 0.45),
    "platine_schwarz": (0.08, 0.08, 0.08),
    "chip": (0.12, 0.12, 0.12),
    "metall": (0.75, 0.75, 0.78),
    "plastik_schwarz": (0.05, 0.05, 0.05),
    "jst": (0.92, 0.90, 0.82),
    "gold": (0.85, 0.65, 0.20),
    "antenne": (0.75, 0.15, 0.10),
}


def box(cx, cy, cz, sx, sy, sz, farbe):
    """Quader mit Mittelpunkt (cx, cy, cz) und Größe (sx, sy, sz) in mm."""
    s = 1 / 2.54
    r, g, b = FARBEN[farbe]
    return (
        f"Transform {{ translation {cx*s:.4f} {-cy*s:.4f} {cz*s:.4f} children [\n"
        f"  Shape {{ appearance Appearance {{ material Material {{ diffuseColor {r} {g} {b} "
        f"specularColor 0.2 0.2 0.2 shininess 0.3 }} }}\n"
        f"    geometry Box {{ size {sx*s:.4f} {sy*s:.4f} {sz*s:.4f} }} }}\n]}}\n"
    )


def schreiben(name, teile):
    OUT.mkdir(exist_ok=True)
    (OUT / name).write_text("#VRML V2.0 utf8\n" + "".join(teile), encoding="utf-8")


# ESP32-C3 SuperMini: Pins 2 x 8 bei x = 0 / 15,24, y = 0 … 17,78.
# Modul sitzt auf seinen Stiftleisten (Plastik 2,5 mm), Platine 1 mm (y −2,5 … 20,02:
# ragt auf der USB-Seite 2,5 mm über die erste Stiftreihe, gemessen 2026-12-04), USB-C oben.
supermini = [
    box(0, 8.89, 1.25, 2.54, 20.32, 2.5, "plastik_schwarz"),
    box(15.24, 8.89, 1.25, 2.54, 20.32, 2.5, "plastik_schwarz"),
    box(7.62, 8.76, 3.0, 18.0, 22.52, 1.0, "platine_blau"),
    box(7.62, 11.0, 3.95, 5.0, 5.0, 0.9, "chip"),
    box(7.62, 0.2, 5.1, 9.0, 7.4, 3.2, "metall"),
    box(12.5, 17.5, 3.9, 3.0, 2.0, 0.8, "antenne"),
]
for x in (0, 15.24):
    for i in range(8):
        supermini.append(box(x, i * 2.54, 4.0, 0.64, 0.64, 1.0, "gold"))
schreiben("ESP32-C3_SuperMini.wrl", supermini)

# Adafruit Micro-Lipo USB-C (4410): Lötpunkte bei x = 0 … 10,16, y = 0.
# Platine x −6,35 … 16,51, y −2,54 … 16,51; auf 5er-Stiftleiste (2,5 mm); USB-C links, JST-PH rechts.
charger = [
    box(5.08, 0, 1.25, 12.7, 2.54, 2.5, "plastik_schwarz"),
    box(5.08, 6.985, 3.3, 22.86, 19.05, 1.6, "platine_schwarz"),
    box(-3.8, 6.985, 5.7, 7.35, 9.0, 3.2, "metall"),
    box(13.4, 6.985, 6.5, 6.0, 7.0, 4.8, "jst"),
    box(4.0, 9.5, 4.55, 3.0, 1.7, 0.9, "chip"),
]
for i in range(5):
    charger.append(box(i * 2.54, 0, 4.4, 0.64, 0.64, 0.6, "gold"))
schreiben("Adafruit_MicroLipo_USB-C_4410.wrl", charger)

# Display SH1106 1,3" auf der Buchsenleiste J1 (nur zur Ansicht, wird an J1 auf der Platine
# gehängt). Koordinaten im Footprint von PinSocket_1x04 (Pin 1 = 0, Pins entlang +y).
# J1 liegt um 90° gedreht auf der Platine: lokales +x = auf der Platine „oben“ (zur Stiftreihe),
# lokales +y = nach rechts. Stiftreihe 1,4 mm unter der oberen Displaykante (gemessen
# 2026-12-04), Displaymitte also 15,6 mm unter der Stiftreihe.
# Höhen: Buchse 8,5 + Stift-Plastik 2,5 → Display-Platine 11,0 … 12,6, Glas bis 14,5.
display = [
    box(0, 3.81, 9.75, 2.54, 10.16, 2.5, "plastik_schwarz"),
    box(-15.6, 3.81, 11.8, 34.0, 36.0, 1.6, "platine_blau"),
    box(-14.1, 3.81, 13.55, 23.0, 35.0, 1.9, "chip"),
    box(-13.4, 3.81, 14.52, 15.5, 31.0, 0.05, "plastik_schwarz"),
]
for i in range(4):
    display.append(box(0, i * 2.54, 13.0, 0.64, 0.64, 1.2, "gold"))
schreiben("Display_SH1106_auf_J1.wrl", display)
print("3D-Modelle geschrieben nach", OUT)
