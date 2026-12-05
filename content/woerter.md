# Wörter und Sätze für „Was passt?“ (Spieldesign 7.3)

Lese-Spiel in der Spielhalle: Oben steht ein Wort oder Satz, darunter drei Bilder.
Das Kind wählt mit A/B/C das passende. 8 Aufgaben pro Runde, 1 Stern pro richtiger Antwort.
Nach 3 Runden mit mindestens 7 von 8 richtig geht es automatisch eine Stufe höher
(im Eltern-Menü unter „Lesestufe“ auch von Hand einstellbar).

## Format

- `## stufe 1` (bzw. `## stufe 2` …) beginnt eine Stufe.
- Jede Zeile `- Text = bild` ist eine Aufgabe: Wort oder Satz, dann das richtige Bild.
- Die zwei falschen Bilder sucht sich das Spiel selbst aus den Bildern derselben Stufe aus.
  Fangen mehrere Sätze mit demselben Wort an (z. B. „{name} …“), nimmt es bevorzugt deren
  Bilder – dann muss man den ganzen Satz lesen, nicht nur das erste Wort.
- `{name}` ist der Name der Figur, `{kind}` der Name des Kindes (aus include/persoenlich.h).
  Ohne Kindernamen lässt das Spiel Sätze aus, die mit `{kind}` anfangen.
- Falsche Bilder fest vorgeben: `- Text = bild | falsch1, falsch2`
- Jede Stufe braucht mindestens 3 verschiedene Bilder. Text höchstens 2 Zeilen (ca. 30 Zeichen).
- Bilder: alle `BILD_*` aus src/sprites.h (klein geschrieben, z. B. `apfel`, `badewanne`)
  und die Figur selbst: `figur-schlaeft`, `figur-isst`, `figur-froh`, `figur-traurig`,
  `figur-links`, `figur-rechts`, `figur-ei` (vor dem Schlüpfen), außerdem `schule`.
  Die Figur erscheint so, wie sie gerade aussieht (Baby, Kind, …).
- Wörter und Sätze, die nur zu einer Figur passen (bei Muhli „Kuh“, „Heu“), stehen in
  `figuren/<id>/content/woerter.md` (gleiches Format) und kommen beim Build dazu.
- Lernwörter aus der Schule einfach unten anhängen. Fehlt noch ein Bild, lässt der Build
  die Zeile weg und sagt Bescheid – dann das Bild malen (siehe docs/sprites.md).
- **Zusammengesetzte Bilder** (für Stufe 3 „Genau lesen“) stehen unter `## bilder`:
  `- id = 32x32: TEIL x,y + TEIL x,y` legt Teile übereinander (x/y = linke obere Ecke im Bild,
  Breite ein Vielfaches von 8, höchstens 32x32). Teile sind Sprite-Namen aus src/sprites.h
  (z. B. `TEIL_KATZE` 16×12, `TEIL_TISCH` 16×16, `OBST_APFEL` 8×8). Danach kann man die id
  wie jedes andere Bild benutzen.
- In Stufe 3 unterscheiden sich die Bilder nur im Detail. Darum dort die falschen Bilder
  fest vorgeben (`| falsch1, falsch2`), sonst könnten zwei Bilder gleichzeitig passen.

## stufe 1

- Apfel = apfel
- Ball = ball
- Bett = bett
- Herz = herz
- Buch = buch
- Lampe = lampe
- Stern = stern
- Glocke = glocke
- Eimer = eimer
- Napf = mahlzeit
- Flasche = flasche
- Medizin = medizin
- Badewanne = badewanne
- Gummibärchen = gummibaer
- Schulhaus = schule
- Unke = unke

## stufe 2

- {name} schläft. = figur-schlaeft
- {name} isst. = figur-isst
- {name} lacht. = figur-froh
- {name} ist traurig. = figur-traurig
- Der Ball rollt. = ball
- Ich gehe ins Bett. = bett
- Wir lesen ein Buch. = buch
- Die Lampe ist an. = lampe
- Die Glocke bimmelt. = glocke
- Der Eimer ist voll. = eimer
- Ein Stern leuchtet. = stern
- Ich hab dich lieb. = herz
- Das Bad ist warm. = badewanne
- {kind} geht zur Schule. = schule
- Die Unke quakt. = unke

## stufe 3

- Die Katze sitzt auf dem Tisch. = katze-auf-tisch | katze-unter-tisch, katze-neben-tisch
- Die Katze sitzt unter dem Tisch. = katze-unter-tisch | katze-auf-tisch, katze-neben-tisch
- Die Katze sitzt neben dem Tisch. = katze-neben-tisch | katze-auf-tisch, katze-unter-tisch
- Ich sehe einen Apfel. = apfel-1 | apfel-2, apfel-3
- Ich sehe zwei Äpfel. = apfel-2 | apfel-3, apfel-4
- Ich sehe drei Äpfel. = apfel-3 | apfel-2, apfel-4
- Ich sehe vier Äpfel. = apfel-4 | apfel-3, apfel-2
- {name} schläft. = figur-schlaeft | figur-froh, katze
- {name} schläft nicht. = figur-froh | figur-schlaeft, katze
- Der Apfel liegt auf dem Tisch. = apfel-auf-tisch | apfel-unter-tisch, katze-auf-tisch
- Der Apfel liegt unter dem Tisch. = apfel-unter-tisch | apfel-auf-tisch, katze-unter-tisch

## bilder

- katze-auf-tisch = 32x32: TEIL_TISCH 8,16 + TEIL_KATZE 10,4
- katze-unter-tisch = 32x32: TEIL_TISCH 8,16 + TEIL_KATZE 10,20
- katze-neben-tisch = 32x32: TEIL_TISCH 0,16 + TEIL_KATZE 17,20
- apfel-auf-tisch = 32x32: TEIL_TISCH 8,16 + OBST_APFEL 12,8
- apfel-unter-tisch = 32x32: TEIL_TISCH 8,16 + OBST_APFEL 12,24
- apfel-1 = 32x32: OBST_APFEL 12,12
- apfel-2 = 32x32: OBST_APFEL 6,12 + OBST_APFEL 18,12
- apfel-3 = 32x32: OBST_APFEL 2,12 + OBST_APFEL 12,12 + OBST_APFEL 22,12
- apfel-4 = 32x32: OBST_APFEL 6,6 + OBST_APFEL 18,6 + OBST_APFEL 6,18 + OBST_APFEL 18,18
