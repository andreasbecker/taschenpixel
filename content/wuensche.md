# Wünsche und Sätze (Spieldesign 7.1)

Etwa jeder zweite Ruf kommt als Sprechblase. Die Figur wählt einen Wunsch, der zu dem passt,
was sie gerade braucht. Das Kind liest ihn und sucht das passende von 3 Bildern aus.
Richtig: Die Figur bekommt es sofort, freut sich extra, +1 Bonus-Stern. Falsch: Kopfschütteln,
nochmal versuchen, kein Abzug.

## Format

- `## hunger` (bzw. `laune`, `snack`, `muede`, `schmutzig`, `krank`) beginnt eine Gruppe.
  Die Gruppe sagt, was beim richtigen Bild passiert:
  - `hunger`: Mahlzeit · `laune`: Laune +1 · `snack`: Gummibärchen-Snack
  - `muede`: Licht aus, die Figur schläft · `schmutzig`: Putzen · `krank`: Medizin
  - Ist die Figur traurig, nimmt sie Wünsche aus `laune` und `snack`.
- `### Text` ist der Wunsch (höchstens 2 Zeilen, ca. 40 Zeichen).
- Darunter `+ bild` (richtig) und 2× `- bild` (falsch). Bilder sind 24 × 24 px.
- `## saetze`: Jede Zeile `- Text` ist ein kleiner Satz ohne Aufgabe. Die Figur sagt
  ihn manchmal, wenn man sie per Taste weckt.
- `{name}` wird durch den Namen der Figur ersetzt, `{kind}` durch den Namen des Kindes
  (aus include/persoenlich.h; ohne Namen fällt `{kind}` samt Komma davor weg).
  Wünsche dürfen nicht mit `{kind}` anfangen.
- Wünsche und Sätze, die nur zu einer Figur passen (bei Muhli „Muh!“), stehen in
  `figuren/<id>/content/wuensche.md` (gleiches Format) und kommen beim Build dazu.

Falsche Bilder sollten sich in der Form deutlich vom richtigen unterscheiden
(das Display ist schwarz-weiß).

## hunger

### Ich habe Hunger!
+ mahlzeit
- ball
- bett

### Mein Bauch knurrt so laut.
+ mahlzeit
- badewanne
- medizin

### Gibt es bald Essen?
+ mahlzeit
- herz
- ball

## laune

### Mir ist langweilig.
+ ball
- bett
- medizin

### Spielst du mit mir?
+ ball
- badewanne
- mahlzeit

### Ich bin traurig. Hast du mich lieb?
+ herz
- medizin
- bett

## snack

### Ich will Gummibärchen!
+ gummibaer
- apfel
- ball

### Ich hätte so gern etwas Süßes.
+ gummibaer
- medizin
- badewanne

## muede

### Ich bin so müde.
+ bett
- ball
- mahlzeit

### Mir fallen die Augen zu.
+ bett
- gummibaer
- badewanne

## schmutzig

### Ich bin ganz dreckig!
+ badewanne
- bett
- gummibaer

### Igitt, hier stinkt es!
+ badewanne
- herz
- apfel

## krank

### Mein Bauch tut weh.
+ medizin
- gummibaer
- ball

### Mir geht es nicht gut.
+ medizin
- mahlzeit
- herz

## saetze

- Heute ist ein schöner Tag.
- Ich mag dich, {kind}!
- Hast du gut geschlafen?
