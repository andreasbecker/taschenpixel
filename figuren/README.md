# Figuren

Jede Figur hat einen eigenen Ordner. Der Code kennt nur die allgemeinen Namen daraus; welche
Figur gebaut wird, entscheidet `-Ifiguren/<id>` in `platformio.ini`.

| Figur | Ordner | Bauen |
|---|---|---|
| Muhli (Kuh, Standard) | `muhli/` | `pio run` (Env `supermini`) |
| Affi (Affe) | `affi/` | `pio run -e affi` |

## Was in einem Figuren-Ordner steht

| Datei | Inhalt |
|---|---|
| `figur.h` | Kennung (`ID` = Speicherbereich des Spielstands und Hostname `<id>.local`), Name, Namen der Stufen und Varianten, Texte fürs tägliche Ritual und den Laden, Texte für die Webseite, Treffer-Rechtecke |
| `sprites.py` | zeichnet die Bilder der Figur (Platzhalter-Pixel-Art) |
| `figur_sprites.h` | **erzeugt** von `sprites.py`: Bilder `FIG_*`, Varianten-Tabelle, Lage von Belohnung und Hut, Ritual-Bilder |
| `content/woerter.md`, `content/wuensche.md` | Wörter, Wünsche und Sätze nur für diese Figur (kommen zu `content/` dazu) |
| `vorschau.png` | alle Bilder auf einen Blick: `python3 tools/figur_vorschau.py figuren/<id>` |

## Neue Figur anlegen

1. Ordner `affi/` kopieren und umbenennen (Kennung: Kleinbuchstaben, höchstens 15 Zeichen).
2. `figur.h` anpassen: `ID`, `NAME`, Stufen, Varianten, Ritual, Laden, Webseite.
3. In `sprites.py` die Bilder zeichnen (dieselben Namen und Größen wie bei Affi), dann
   `python3 figuren/<id>/sprites.py` und `python3 tools/figur_vorschau.py figuren/<id>`.
4. `content/` der Figur anpassen.
5. In `platformio.ini` ein Env wie `[env:affi]` mit `-Ifiguren/<id>` anlegen und bauen.
6. Tests mit der Figur: `FIGUR=figuren/<id> sh test/run.sh`

Gemeinsam für alle Figuren sind noch: das Lese-Abenteuer in `content/abenteuer/` (erzählt von
Hafermilch und Weide, passt also am besten zu Muhli) und die „bim-bam“-Melodie beim Ruf, sobald
die Ritual-Belohnung da ist.
