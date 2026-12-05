# Gehäuse Muhli (Kuhkopf) für die Taschenpixel-Platine

![Vorschau](vorschau.png)

3D-druckbares Gehäuse für die eigene Trägerplatine
([`hardware/taschenpixel-platine/`](../../taschenpixel-platine/)). Die Platine ist der feste
Kern: Das Gehäuse ist an ihre Maße angepasst und an ihren 4 M2-Löchern verschraubt.

**Stand 2026-12-05: Entwurf, gegen das 3D-Modell der Platine geprüft (keine Überschneidung),
aber noch nicht gedruckt und nicht mit echter Platine ausprobiert.**

## Teile

| Datei | Teil | Druck |
|---|---|---|
| `muhli-vorderschale.stl` | Front mit Display-Fenster, Tasten-Mulden, Ohren und Hörnern | **mit der Front nach unten** (im STL zeigt die Front nach oben → im Slicer umdrehen) |
| [`../taschenpixel-rueckschale.stl`](../taschenpixel-rueckschale.stl) | gemeinsame Rückschale (für alle Figuren gleich) mit Schraubrohren und Akku-Stegen | so, wie sie liegt (Rückseite unten) |
| `muhli-farbe-ohren-hoerner.stl` | 0,6 mm dünne Farbeinlagen für Ohren und Hörner | optional, nur für mehrfarbigen Druck (siehe unten) |

Kopf 56 × 70 mm, mit Ohren und Hörnern 90 × 79 mm, 27,6 mm tief.

Druckeinstellungen (Vorschlag): PLA oder PETG, 0,2 mm Schichthöhe, 3 Wandlinien, 20 % Füllung,
keine Stützen nötig.

### Mehrfarbig (Ohren und Hörner)

Die Vorderschale hat an Ohren und Hörnern 0,6 mm tiefe Taschen, in die die Farbeinlagen genau
passen. Beide STL-Dateien liegen im selben Koordinatensystem:

1. Im Slicer `muhli-vorderschale.stl` und `muhli-farbe-ohren-hoerner.stl` **zusammen als ein
   Objekt** laden (z. B. „als ein Objekt mit mehreren Teilen laden“).
2. Den Einlagen eine andere Farbe zuweisen.
3. Erst dann das ganze Objekt auf die Front drehen.

Einfarbig: Die Einlagen weglassen und die 0,6-mm-Taschen einfach so drucken, oder die Einlagen in
derselben Farbe mitdrucken.

## Schrauben und Kleinteile

| Menge | Teil | Wofür |
|---|---|---|
| 4 | Schraube **M2 × 16**, Zylinder- oder Linsenkopf (Kopf höchstens 4,2 mm Ø) | von hinten durch Rückschale und Platine in die Dome der Vorderschale |
| etwas | doppelseitiges Schaumklebeband (ca. 1 mm) oder Kapton-Band | zwischen Akku und Lötstellen der Platine |

Die Dome haben Kernlöcher Ø 1,8 mm; die Schraube schneidet sich ihr Gewinde selbst. Nicht zu fest
anziehen.

## Zusammenbau

1. Beinchen auf der Platinen-Rückseite auf ca. 1,5 mm kürzen. Den Akku (LP502030, Platz für
   32 × 21 × 5 mm) mit Schaum- oder Kapton-Band in die Stege der Rückschale legen.
2. Akku-Stecker und Kabel von hinten durch den Kabelschlitz der Platine führen und in die
   JST-Buchse des Chargers stecken.
3. Display auf die Buchsenleiste J1 stecken.
4. Platine von vorne in die Rückschale legen: Sie liegt auf den 4 Schraubrohren, der Ein/Aus-Hebel
   sitzt im Schlitz der linken Wand.
5. Vorderschale aufsetzen: Die 4 Zapfen innen greifen in die Löcher des Displays, das Glas liegt
   an der Front an. Taster schauen durch die Löcher in den Mulden.
6. Von hinten die 4 Schrauben M2 × 16 eindrehen.

Zum Ein- und Ausstecken des Akkus: Schrauben lösen, Vorderschale abnehmen, Display abziehen.

## Maße zum Nachprüfen

Koordinaten wie bei der Platine: Platinenmitte = 0, x nach rechts, y nach oben, z = 0 an der
Platinen-Unterseite.

| Was | Wert |
|---|---|
| Kopf | 56 × 70 mm, Ecken R 16, Mitte bei y −1; Rand vorne R 4, hinten R 2,5; Wand 2 mm |
| Trennfuge Vorder-/Rückschale | z 7 (5,4 mm über der Platine) |
| Front innen | z 16,1 (Glas liegt an), außen z 18,1 |
| Rückwand innen | z −7,5 (Platz für Beinchen + Band 2,5 mm und Akku 5 mm) |
| Display-Fenster | 31 × 16 mm, Mitte y 9,1 |
| Tasten | Löcher Ø 4,5 bei x −14 / 0 / 14, y −21; Mulden Ø 10 × 1 mm (Taster stehen 1,5 mm über dem Muldenboden) |
| Display-Halter | Ringe Ø 3,2 × 1,9 mm mit Zapfen Ø 2,4 × 2,6 mm in den Display-Löchern (30 × 28 mm) |
| Dome / Schraubrohre | Ø 5 / Ø 6 bei x ±21,5, y 23 und −25,5; Senkung hinten Ø 4,5 × 1,5 |
| USB links (Flashen) | 13 × 8 mm, Mitte y 11, z 6,6 |
| USB rechts (Laden) | 13 × 8 mm, Mitte y −7,5, z 7,2 |
| Ein/Aus-Schlitz | links, 6,8 mm breit, Mitte y −16, ab z 2,8 offen bis zur Fuge |

Das parametrische Modell (SolidCraft) ist auf diese Werte aufgebaut; Breite, Höhe, Wandstärke,
Fenster, Tasten und Öffnungen sind Parameter.

## Lizenz

MIT, wie das ganze Projekt (siehe [`LICENSE`](../../../LICENSE)).
