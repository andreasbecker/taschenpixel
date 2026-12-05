# Eigene Grafiken einsetzen

Die gemeinsamen Bilder (Menü, Symbole, Spiele, Wort-Bilder) stehen in `src/sprites.h`, erzeugt
von `tools/make_placeholder_sprites.py`. Die Bilder der Figur (Stufen, Varianten, Ei) stehen in
`figuren/<id>/figur_sprites.h`, erzeugt von `figuren/<id>/sprites.py` (bei Muhli
`figuren/muhli/`). Die Skripte zeichnen einfache Pixel-Bilder; eigene Grafiken können sie ersetzen.

## Größen (aus docs/spieldesign.md)

| Was | Name in sprites.h | Größe |
|---|---|---|
| Figur je Stufe (in figur_sprites.h): 2 Hüpf-Bilder | `FIG_BABY_HOP_1`, `FIG_KIND_HOP_1`, `FIG_JUNG_…`, `FIG_ERW_…` (je `HOP_1`, `HOP_2`) | 32 × 32 |
| Figur je Stufe: fröhlich, traurig, essen, schlafen, links, rechts | `…_HAPPY`, `…_SAD`, `…_EAT`, `…_SLEEP`, `…_LINKS`, `…_RECHTS` | 32 × 32 |
| Figur vor dem Schlüpfen (Muhli: Heuballen) | `FIG_EI_1`, `FIG_EI_2` | 24 × 24 |
| Menü-Symbole (in dieser Reihenfolge) | `ICON_ESSEN`, `ICON_GESCHICHTE`, `ICON_SPIELHALLE`, `ICON_PUTZEN`, `ICON_MEDIZIN`, `ICON_LICHT`, `ICON_STATUS`, `ICON_MEHR` | 16 × 16 |
| Kleine Symbole | `SYM_HERZ`, `SYM_HERZ_LEER`, `SYM_STERN`, `SYM_NOTE`, `SYM_STUMM` | 8 × 8 |

Die Breite muss ein Vielfaches von 8 sein (8, 16, 24, 32).

## So kommt ein Bild ins Spiel

1. **Malen:** Auf Karopapier vorzeichnen, dann in [Piskel](https://www.piskelapp.com/)
   in genau der richtigen Größe nachzeichnen. Nur **Weiß** (leuchtet) und **Schwarz** (aus).
   Als PNG exportieren.
2. **Umwandeln** mit [image2cpp](https://javl.github.io/image2cpp/):
   - Bild laden
   - *Background color:* **Black**
   - *Invert image colors:* nur anhaken, wenn das Bild schwarz auf weiß gemalt ist
   - *Code output format:* **Arduino code**
   - *Draw mode:* **Horizontal - 1 bit per pixel**
   - „Generate code“
3. **Einfügen:** In `src/sprites.h` bzw. `figuren/<id>/figur_sprites.h` das passende Array
   suchen (z. B. `fig_kind_happy_bits`)
   und nur den Inhalt zwischen `{` und `}` durch die Zahlen aus image2cpp ersetzen.
   Name und Größe im `Sprite`-Eintrag darunter bleiben gleich.
4. **Auf das Board bringen:** `pio run -t upload` (siehe [`erste-schritte.md`](erste-schritte.md)).

**Achtung:** `tools/make_placeholder_sprites.py` überschreibt `src/sprites.h` komplett,
`figuren/<id>/sprites.py` ebenso `figur_sprites.h`.
Sobald eigene Grafiken drin sind, das Skript nicht mehr laufen lassen – oder die
Bilder gleich im Skript ersetzen.
