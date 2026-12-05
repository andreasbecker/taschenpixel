# Taschenpixel

Ein selbstgebautes Pixel-Haustier für Kinder ab etwa 7 Jahren: ein ESP32-C3 SuperMini, ein
1,3"-OLED, drei Taster und ein Piezo-Buzzer. Das Tierchen will gefüttert, geputzt und gelobt
werden, wächst in fünf Stufen heran – und spricht über kurze Texte mit dem Kind. Lesen und
Rechnen sind Teil des Spiels, nicht Hausaufgabe.

![Hauptbildschirm mit Muhli auf dem Gerät](docs/bilder/hauptbildschirm.png)

## Was es kann

- **Pflege:** Hunger, Laune, Energie, Sauberkeit (je 0–4 Herzen), Häufchen, krank werden,
  Medizin, Kuscheln, Schlafen. Die Figur ruft, wenn sie etwas braucht.
- **Uhr und Ruhezeiten:** nachts und in der Schulzeit schläft die Figur, die Werte frieren
  ein. Die Uhr stellt sich per WLAN (NTP).
- **Entwicklung:** Ei → Baby → Kind → Jung → Erwachsen; als Erwachsene wird die Figur je nach
  Pflege eine von vier Varianten (Sport, Kuschel, Vielfraß, Forscher).
- **Tägliches Ritual** mit Serie und Belohnung (Muhli wird gemolken, Affi pflückt Bananen).
- **Lesen:** Wunsch-Sprechblasen, „Was passt?“ (Wort/Satz zu Bild, 3 Stufen) und ein
  Lese-Abenteuer, das jeden Tag ein Kapitel freischaltet. Inhalte als Markdown in `content/`.
- **Spielhalle** mit 8 Minispielen (u. a. Hüpfer, Obstregen, Melodie-Memory, Rechen-Hüpfer,
  Flatter-Vogel), Sterne als Währung, Laden mit Leckereien und Hintergründen.
- **Eltern-Menü** (A + C 3 s halten): Uhrzeit, Schlafens- und Schulzeit, Lese- und Rechenstufe,
  Zeitraffer, Werte setzen, WLAN.
- **Webseite im Heimnetz** (`http://<figur>.local`): Live-Bild des Displays, Werte, Stufen,
  Rekorde, Firmware-Update über WLAN.
- **Akkubetrieb** mit Deep Sleep (ca. 0,5 mA), Akku-Anzeige und Abschaltung bei leerem Akku.

## Figuren

Die Figur wird beim Bauen gewählt. Jede hat einen eigenen Ordner mit Namen, Bildern, Texten
und einem eigenen Spielstand – siehe [`figuren/README.md`](figuren/README.md).

| Figur | Bauen |
|---|---|
| **Muhli** – eine kleine Kuh (Standard) | `pio run` |
| **Affi** – ein kleiner Affe | `pio run -e affi` |

## Hardware

| Teil | Details |
|---|---|
| Board | ESP32-C3 SuperMini (USB-C, 4 MB Flash) |
| Display | 1,3" OLED 128 × 64, I2C, Controller **SH1106** |
| Bedienung | 3 Taster 6 × 6 mm (A, B, C) |
| Ton | passiver Piezo-Buzzer mit 100 Ω |
| Strom | LiPo 3,7 V 250 mAh, Adafruit Micro-Lipo USB-C (4410), Schalter, Diode 1N5817 |

- Verdrahtung Schritt für Schritt (Steckbrett und Lochraster): [`docs/verdrahtung.md`](docs/verdrahtung.md)
- Einkaufsliste: [`docs/einkaufsliste.md`](docs/einkaufsliste.md)
- Eigene Trägerplatine (KiCad 10, 48 × 54 mm, nur Bauteile mit Beinchen):
  [`hardware/taschenpixel-platine/`](hardware/taschenpixel-platine/) mit Gerber-Dateien und
  Bestellhilfe für JLCPCB. **Noch nicht gefertigt und getestet.**
- Gehäuse zum 3D-Drucken, je Figur eines: [`hardware/gehaeuse/`](hardware/gehaeuse/) (Muhli als
  Kuhkopf, Affi als Affenkopf, gemeinsame Rückschale; passend zur eigenen Platine, noch nicht gedruckt).

## Bauen und flashen

**Zum ersten Mal?** Die Anleitung [`docs/erste-schritte.md`](docs/erste-schritte.md) führt
Schritt für Schritt vom leeren Rechner bis zum schlüpfenden Haustier – auch mit Claude Code.

Kurzfassung (Voraussetzung: [PlatformIO Core](https://platformio.org/install/cli), z. B. `pipx install platformio`):

```bash
cp include/wlan_geheim.beispiel.h include/wlan_geheim.h   # WLAN + Passwort der Webseite (optional)
cp include/persoenlich.beispiel.h include/persoenlich.h   # Name des Kindes (optional)
pio run -t upload        # Muhli bauen und per USB flashen
pio device monitor       # Ausgaben ansehen
```

Das Gerät schläft nach 30 s ohne Tastendruck; im Tiefschlaf ist USB aus. Vor dem Flashen also
eine Taste drücken. Hilfe, wenn es nicht klappt (BOOT-Taster-Trick), und Updates über WLAN stehen
in der Anleitung.

Die Plattform ist [pioarduino](https://github.com/pioarduino/platform-espressif32)
(Arduino-Core 3.x), weil die offizielle Toolchain auf Apple-Silicon-Macs nicht läuft.

## Tests

Die Spielregeln laufen ohne Board am Rechner:

```bash
sh test/run.sh                          # mit Muhli
FIGUR=figuren/affi sh test/run.sh       # mit Affi
```

## Projektaufbau

| Ordner | Inhalt |
|---|---|
| `src/` | Firmware (Module: `input`, `app`, `game_state`, `display`, `sound`, Minispiele `spiel_*`, `wlan`, `web`, `ota`, …) |
| `figuren/` | eine Figur pro Ordner |
| `content/` | Lese-Inhalte: Abenteuer, Wörter, Wünsche (Markdown, werden beim Build zu C-Arrays) |
| `web/` | Webseite (eine HTML-Datei, wird beim Build eingebaut; `?demo` zeigt sie ohne Gerät) |
| `tools/` | Generatoren für Bilder, Inhalte und Webseite |
| `docs/` | Erste Schritte, Spieldesign, Verdrahtung, Einkaufsliste, eigene Grafiken |
| `hardware/` | KiCad-Projekt der Platine, Gehäuse (STL) je Figur |
| `test/` | Tests der Spielregeln |

Das Projekt ist mit [Claude Code](https://claude.com/claude-code) entstanden.
[`CLAUDE.md`](CLAUDE.md) beschreibt Hardware, Code und Spielregeln ausführlich; Claude Code liest
die Datei automatisch, sodass man im Projektordner einfach auf Deutsch sagen kann, was man
ändern oder bauen möchte (Beispiele in der [Anleitung](docs/erste-schritte.md#mit-claude-code-bauen-und-anpassen)).

## Lizenz

MIT – siehe [`LICENSE`](LICENSE). Gilt für Code, Inhalte, Bilder und Platine.
