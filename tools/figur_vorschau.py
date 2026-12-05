#!/usr/bin/env python3
"""Vorschaubild einer Figur als PNG (ohne Gerät): alle Stufen, Ei, Varianten und Ritual-Bilder.

Aufruf: python3 tools/figur_vorschau.py figuren/<id>   → figuren/<id>/vorschau.png
Liest die Bitmaps aus figuren/<id>/figur_sprites.h (und src/sprites.h für gemeinsame Bilder).
"""
import re
import struct
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ZOOM, RAND = 5, 6
AN, AUS, GRUND = (232, 241, 255), (0, 0, 0), (40, 40, 40)


def bitmaps(text):
    arr = {m.group(1): [int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]{2})", m.group(2))]
           for m in re.finditer(r"const unsigned char (\w+) \[\] PROGMEM = \{(.*?)\};", text, re.S)}
    out = {}
    for m in re.finditer(r"const Sprite (\w+) = \{(\w+), (\d+), (\d+)\};", text):
        w, h, d = int(m.group(3)), int(m.group(4)), arr[m.group(2)]
        bpr = (w + 7) // 8
        out[m.group(1)] = [[1 if d[y * bpr + x // 8] & (0x80 >> (x % 8)) else 0 for x in range(w)]
                           for y in range(h)]
    return out


def mit_variante(bild, maske, abzeichen, dx, dy):
    g = [r[:] for r in bild]
    for quelle, wert in ((maske, 0), (abzeichen, 1)):
        for y, r in enumerate(quelle):
            for x, v in enumerate(r):
                if v and 0 <= y + dy < len(g) and 0 <= x + dx < len(g[0]):
                    g[y + dy][x + dx] = wert
    return g


def png(pfad, zeilen):
    h, w = len(zeilen), len(zeilen[0])
    roh = b"".join(b"\x00" + bytes(c for px in z for c in px) for z in zeilen)
    def chunk(typ, daten):
        return struct.pack(">I", len(daten)) + typ + daten + struct.pack(">I", zlib.crc32(typ + daten))
    pfad.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                     + chunk(b"IDAT", zlib.compress(roh, 9)) + chunk(b"IEND", b""))


def main():
    ordner = ROOT / sys.argv[1]
    text = (ordner / "figur_sprites.h").read_text(encoding="utf-8")
    b = bitmaps((ROOT / "src" / "sprites.h").read_text(encoding="utf-8") + text)
    reihen = [[b[f"FIG_{s}_{a}"] for a in ("HOP_1", "HAPPY", "SAD", "EAT", "SLEEP", "LINKS")]
              for s in ("BABY", "KIND", "JUNG", "ERW")]
    varianten = re.findall(r"\{&(FIG_VAR_\w+)_MASKE, &\1, (-?\d+), (-?\d+)\}", text)
    reihen.append([mit_variante(b["FIG_ERW_HOP_1"], b[n + "_MASKE"], b[n], int(dx), int(dy))
                   for n, dx, dy in varianten])
    extra = [b["FIG_EI_1"]]
    for name in ("FIG_RITUAL", "FIG_PRODUKT", "FIG_BELOHNUNG", "FIG_MAHLZEIT"):
        m = re.search(rf"{name} = &(\w+);", text)
        if m:
            extra.append(b[m.group(1)])
    reihen.append(extra)
    zelle = 32 * ZOOM + RAND
    breite = max(len(r) for r in reihen) * zelle + RAND
    hoehe = len(reihen) * zelle + RAND
    bild = [[GRUND] * breite for _ in range(hoehe)]
    for ri, reihe in enumerate(reihen):
        for ci, g in enumerate(reihe):
            x0, y0 = RAND + ci * zelle, RAND + ri * zelle
            for y in range(32 * ZOOM):
                for x in range(32 * ZOOM):
                    gy, gx = y // ZOOM, x // ZOOM
                    an = gy < len(g) and gx < len(g[0]) and g[gy][gx]
                    bild[y0 + y][x0 + x] = AN if an else AUS
    ziel = ordner / "vorschau.png"
    png(ziel, bild)
    print(f"geschrieben: {ziel}")


if __name__ == "__main__":
    main()
