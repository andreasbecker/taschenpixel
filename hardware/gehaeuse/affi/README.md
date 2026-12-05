# Gehäuse Affi (Affenkopf) für die Taschenpixel-Platine

![Vorschau](vorschau.png)

Gleicher Kern wie das Muhli-Gehäuse: gleicher Umriss (56 × 70 mm), gleiche Schraubdome,
Display-Halter, Tasten-Mulden und Öffnungen, gleiche Rückschale. Anders ist nur das Gesicht.

**Stand 2026-12-05: Entwurf, gegen das 3D-Modell der Platine geprüft (keine Überschneidung),
aber noch nicht gedruckt und nicht mit echter Platine ausprobiert.**

## Teile

| Datei | Teil | Druck |
|---|---|---|
| `affi-vorderschale.stl` | Front mit Display-Fenster, Tasten-Mulden, runden Ohren und Haarlocke | **mit der Front nach unten** (im STL zeigt die Front nach oben → im Slicer umdrehen) |
| [`../taschenpixel-rueckschale.stl`](../taschenpixel-rueckschale.stl) | gemeinsame Rückschale (wie bei Muhli) | so, wie sie liegt |
| `affi-farbe-maske-ohren.stl` | 0,6 mm dünne Farbeinlagen: Gesichtsmaske und Ohr-Innenseiten | optional, für mehrfarbigen Druck (helle Farbe) |

Kopf 56 × 70 mm, mit Ohren und Locke 84 × 79 mm, 27,6 mm tief.

- **Ohren:** rund, Ø 22 mm, seitlich auf Höhe des Displays (Mitte x ±31, y 12). Sie beginnen
  5 mm über der Fuge, damit der USB-Stecker links darunter passt.
- **Gesichtsmaske:** zwei Kreise Ø 26 mm um das Display (Augenpartie), ein Steg und eine
  Schnauze um die drei Tasten. Fenster und Mulden sind ausgespart.
- **Ohr-Innenseiten:** Kreise Ø 12 mm.
- **Haarlocke:** Bogen (Radius 4 mm, 3 mm breit) oben in der Mitte.

Mehrfarbig drucken wie bei Muhli: Vorderschale und Farbeinlagen **zusammen als ein Objekt**
laden, den Einlagen die helle Farbe geben, dann das ganze Objekt auf die Front drehen.
Einfarbig: die Einlagen weglassen; Maske und Ohr-Innenseiten sind dann 0,6 mm tiefe Flächen.

## Druck, Schrauben, Zusammenbau

Genau wie beim Muhli-Gehäuse, siehe [`../muhli/README.md`](../muhli/README.md): 4 Schrauben
M2 × 16 von hinten, Akku hinter der Platine, Display wird nur gesteckt.

## Lizenz

MIT, wie das ganze Projekt (siehe [`LICENSE`](../../../LICENSE)).
