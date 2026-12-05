# Spieldesign

Referenz für Spielregeln, Figuren und Spiele. Claude Code: Bei Widersprüchen zwischen Code und
diesem Dokument gilt dieses Dokument. Alle Zahlenwerte (Raten, Zeiten, Preise) gehören in eine
zentrale Config-Datei (z.B. `src/balance.h`), damit wir sie ohne Suchen anpassen können.

Zielgruppe: **Kinder ab etwa 7 Jahren**, die schon mit Groß- und Kleinschreibung und Satzzeichen
lesen; Silbenbögen brauchen sie nicht mehr. Bedienung trotzdem über Symbole. Texte in normaler
Schreibweise, kurz und in einfachen Sätzen. Lesen ist ein eigener Schwerpunkt (Abschnitt 7).

---

## 1. Grundprinzipien

1. **Das Tierchen stirbt nie.** Wer es vernachlässigt, macht es traurig, krank oder müde,
   aber mit Zuwendung wird alles wieder gut. Schlimmster Fall: Es „zieht beleidigt aus“ und
   hinterlässt einen Brief; es kommt zurück, wenn man es ruft (3× Kuscheln). Kein Game Over.
2. **Kurze Runden.** Ein Minispiel dauert 30–60 Sekunden. Kein Frust: Man gewinnt immer
   mindestens 1 Stern, auch wenn es schlecht lief.
3. **Ruhezeiten.** Nachts und in der Schule schläft das Tierchen, die Werte frieren ein,
   es piept nicht (siehe Abschnitt 8).
4. **Das Kind gestaltet mit.** Name, Aussehen und Entwicklungsstufen malt bzw. bestimmt das
   Kind selbst (siehe Abschnitt 11).
5. **Lesen lohnt sich.** Das Tierchen spricht über kurze Texte mit dem Kind. Lese-Aufgaben geben
   etwas mehr Sterne als andere Spiele und schalten Dinge frei, die es nur so gibt.
   Pflicht ist nichts davon, und Fehler kosten nie etwas.

---

## 2. Bildschirm-Layout (128 × 64 px, monochrom)

```
┌────────────────────────────────┐
│ 14:32        ♪    ★12     ▮▮▮ │  Statusleiste, 10 px: Uhrzeit, Ruf-Symbol, Buch (neues Kapitel), Sterne, Akku
├────────────────────────────────┤
│                                │
│            (Tierchen)          │  Spielfläche, 38 px: Tierchen 32×32, Häufchen, Effekte
│        💩                       │
├────────────────────────────────┤
│ 🍎 📖 🎮 🛁 💊 💡 📊 ⚙       │  Menüleiste, 16 px: 8 Symbole à 16×16 px
└────────────────────────────────┘
```

Die Emojis oben sind nur Platzhalter für die Skizze; auf dem Gerät sind es 16×16-Pixel-Grafiken.
Das ausgewählte Symbol wird invertiert dargestellt. Nach 30 s ohne Tastendruck geht das
Display aus (Akku sparen), ein Tastendruck weckt es.

---

## 3. Bedienung (3 Tasten)

| Taste | Kurz drücken | Lang drücken (1 s) |
|---|---|---|
| **A** (links) | Nächstes Symbol / nächste Auswahl | – |
| **B** (Mitte) | Bestätigen | Kuscheln (Tierchen freut sich, Herz-Animation) |
| **C** (rechts) | Zurück / Abbrechen | Ton an/aus |
| **A + C** zusammen 3 s | **Eltern-Menü** (siehe Abschnitt 10) | |

In Minispielen werden die Tasten je nach Spiel neu belegt (siehe Abschnitt 6).

---

## 4. Werte des Tierchens

Jeder Wert hat **0–4 Herzen** (für Kinder gut erfassbar).

| Wert | Sinkt durch | Steigt durch |
|---|---|---|
| **Hunger** 🍎 | Zeit (1 Herz pro ~2 h Wachzeit) | Mahlzeit (+1), Snack (+0, aber Laune +1) |
| **Laune** 😊 | Zeit (1 Herz pro ~3 h), Häufchen liegen lassen, Hunger | Minispiele, Kuscheln, Snacks |
| **Energie** ⚡ | Wachzeit, jedes 2. Minispiel | Schlafen (Licht aus, 15 min pro Herz; tagsüber wacht Muhli ausgeschlafen von selbst auf), Lolly |
| **Sauberkeit** 🛁 | Häufchen (kommen ~1–2 h nach dem Essen) | Putzen |

Zusätzlich intern (nicht als Herzen sichtbar):
- **Alter** in Tagen
- **Pflegepunkte**: Summe guter Pflege, bestimmt die Entwicklung (Abschnitt 5)
- **Gewicht**: zu viele Snacks → dicker, Spielen → schlanker (nur lustige Anzeige, keine Strafe)

**Zustände** (mit eigener Animation):
- *Fröhlich*: alle Werte ≥ 2 → hüpft herum
- *Hungrig / Traurig / Müde*: ein Wert auf 0 → passende Animation + **Ruf** (Piepser + ♪-Symbol)
- *Krank*: ≥ 2 Häufchen länger als 2 h liegen gelassen oder zu viele Snacks → Krank-Symbol
  (Thermometer, kein Totenkopf), Medizin 💊 hilft (1–2 Gaben)
- *Schläft*: Zzz, Display dunkler

**Rufen:** Maximal 1 Ruf pro 15 Minuten, nie während Ruhezeiten. Ein unbeantworteter Ruf
kostet etwas Laune, aber nie mehr als 1 Herz.
Etwa jeder zweite Ruf kommt als Sprechblase mit einem Wunsch zum Lesen (siehe 7.1).

---

### 4a. Melken (Muhlis Besonderheit)

_Vorschlag, mit dem Kind abstimmen._

- **Jeden Morgen** (ab dem Aufwachen, ab Stufe Kälbchen) ist Muhlis Euter voll. Auf dem
  Hauptbildschirm steht ein Milcheimer, Muhli bimmelt einmal mit ihrer Glocke.
- B auf dem Hauptbildschirm startet das **Melk-Spiel**: A und C abwechselnd im Takt drücken
  (wie zwei Hände beim Melken). Jeder Druck gibt ein „Plitsch“ und der Eimer füllt sich.
  Im Takt geht es schneller, kein Zeitdruck, man kann nichts falsch machen.
- Ergebnis: **1 Flasche Hafermilch** (plus kleine Freude-Animation, Laune +1).
  Die Flaschen werden gesammelt (Status-Seite) und am Milchstand im Laden gegen Sterne
  getauscht. In Geschichten kann Muhli auch Hafermilch verschenken.
- **Zeitfenster:** vom Aufwachen bis 10:00. An Schultagen geht es zusätzlich direkt nach der
  Schule bis 15:00, damit es nicht stressig wird vor dem Losgehen.
- **Vergessen?** Dann ist Muhli bis zum Abend etwas grummelig (Laune −1, einmalig).
  Mehr passiert nicht, am nächsten Morgen geht es neu los.
- **Melk-Serie:** 7 Tage hintereinander gemolken → **Kuhglocke** als Accessoire
  (bimmelt bei jedem Ruf, eigenes Buzzer-Geräusch).

## 5. Entwicklung

| Stufe | Dauer (ca.) | Was passiert |
|---|---|---|
| **Heuballen** | 5 Minuten | Wackelt, dann springt Muhli mit einem „Muh!“ heraus (statt Ei, Kühe schlüpfen nicht) |
| **Baby-Kälbchen** | 1 Tag | Braucht oft Essen, schläft viel, gibt noch keine Milch, darf aber schon Minispiele spielen (2026-11-14) |
| **Kälbchen** | 2–3 Tage | Gibt ab jetzt Hafermilch |
| **Jungkuh** | 3–4 Tage | |
| **Kuh** | ab ~Tag 7 | Endform, je nach Pflegepunkten eine von **2–3 Varianten** |

- Bei Kind → Teenie und Teenie → Erwachsen entscheiden die Pflegepunkte, welche Variante
  entsteht (z.B. „Sportkuh“ bei vielen Spielen, „Kuschelkuh“ bei viel Kuscheln,
  „Vielfraß-Kuh“ bei vielen Snacks, „Forscherkuh“ bei viel Lesen). Alle Varianten sind schön, keine ist eine „Strafe“.
- **Keine Generationen:** Muhli bleibt die Kuh des Kindes und zieht nie aus. Als ausgewachsene
  Kuh geht das Spiel einfach weiter (neue Abenteuer, Accessoires, Spiele). Im **Album**
  (Abschnitt 9) sieht man alle Stufen, die Muhli schon durchlaufen hat.
- Für die Entwicklung gibt es eine Animation mit Glitzern und Melodie.

---

## 6. Menü-Symbole

| Symbol | Funktion |
|---|---|
| 🍎 **Essen** | Untermenü: Mahlzeit / Snack / (später gekaufte Leckereien). Ess-Animation. Ist es satt, schüttelt es den Kopf. |
| 📖 **Geschichte** | Lese-Abenteuer (siehe 7.2). Ein Buch-Symbol in der Statusleiste zeigt, dass ein neues Kapitel wartet. |
| 🎮 **Spielhalle** | Liste der Minispiele (Abschnitt 6a) |
| 🛁 **Putzen** | Häufchen wegwischen (Wisch-Animation von links nach rechts) |
| 💊 **Medizin** | Nur wirksam, wenn krank |
| 💡 **Licht** | Licht aus = Schlafen (Energie lädt). Auch automatisch zur Schlafenszeit. |
| 📊 **Status** | Seiten durchblättern: Herzen pro Wert, Alter, Gewicht, Sterne |
| ⚙ **Mehr** | Album (mit Bücherregal), Laden, Ton an/aus |

### 6a. Minispiele (Spielhalle)

Alle Spiele geben **Sterne ★** (Währung) und **Laune**, kosten etwas **Energie**.
Nur jedes 2. Spiel kostet 1 Herz Energie. Bei Energie 0 sagt das Tierchen „Ich bin müde! Mach das Licht aus oder gib mir einen Lolly.“ und will nicht spielen.

**V1 (zuerst bauen):**

1. **Links oder Rechts?** (A = links, C = rechts)
   Das Tierchen schaut gleich nach links oder rechts, das Kind rät. 5 Runden, ab 3 Treffern
   Jubel. Einfachstes Spiel, gut zum Testen von Tasten und Animation.

2. **Obstregen** (A = nach links, C = nach rechts)
   Das Tierchen läuft unten hin und her und fängt herunterfallendes Obst. Ab und zu fällt
   ein Stein: ausweichen. 45 Sekunden, wird langsam schneller. Gefangenes Obst = Sterne.

3. **Hüpfer** (B = springen)
   Das Tierchen läuft automatisch nach rechts und springt über Hindernisse (Kakteen,
   Pfützen), ähnlich dem Dino-Spiel im Browser. Drei Leben, Punkte = Strecke.

4. **Melodie-Memory** (A/B/C = drei Töne)
   Jede Taste hat einen eigenen Ton und ein eigenes Symbol. Das Tierchen spielt eine Folge
   vor, das Kind spielt sie nach. Jede Runde kommt ein Ton dazu (wie „Simon“).
   Gut für den Buzzer.

5. **Was passt?** (A/B/C = drei Bilder)
   Lese-Spiel, Details in 7.3.

**V2 (später):**

6. **Rechen-Hüpfer** (A/B/C = drei Antworten)
   Aufgabe wie „4 + 3 = ?“ oben, drei Antworten unten. Zahlenraum einstellbar im
   Eltern-Menü (bis 10 / bis 20 / Minus dazu), damit es mit dem Schuljahr mitwächst.
7. **Schnell-Drücker** (Reaktion)
   „Warte… warte… JETZT!“ → schnell B drücken. Zu früh = ausgetrickst (lustige Animation).
   Bestzeit wird gespeichert.
8. **Flatter-Vogel** (B = flattern)
   Durch Lücken in Röhren fliegen. Schwerer, eher für später.

**Highscores** für jedes Spiel speichern; ein neuer Rekord bekommt eine eigene Fanfare.

---

## 7. Lesen

Lesen soll die Art sein, wie das Tierchen mit dem Kind spricht, und sich nicht nach Hausaufgabe
anfühlen. Der Buzzer kann nicht sprechen, deshalb wird jede Lese-Aufgabe über **Bilder oder
Entscheidungen** geprüft. Beim Lesen gibt es nie ein Zeitlimit.

**Text-Regeln für alle Lese-Inhalte**
- Normale Groß- und Kleinschreibung mit Satzzeichen, Umlauten und ß. Dafür eine U8g2-Schrift
  der `_tf`-Familie verwenden. Claude Code: 2–3 gut lesbare Schriften auf dem echten Display
  zum Vergleich anzeigen, das Kind sucht mit aus.
- Lese-Bildschirme nutzen das ganze Display (ohne Status- und Menüleiste). Seitentexte sind
  max. ca. 55 Zeichen lang. Mit Bild: Bild links (24 × 24), Text rechts daneben.
  Bei Bild-Auswahl-Aufgaben max. 2 Zeilen Text über den Bildern.
  Umbruch nur zwischen Wörtern, nie Wörter trennen. Passt ein Text mit der gewählten Schrift
  nicht auf einen Bildschirm, wird er automatisch auf zwei Bildschirme verteilt.
- Längere Texte auf mehrere Seiten verteilen: A = weiter, C = zurück. Ein kleiner Pfeil ▶
  zeigt, dass es weitergeht.
- `{name}` im Text wird durch den Namen des Tierchens ersetzt.
- Alle Texte liegen als Daten in eigenen Dateien, nicht verstreut im Code, damit wir sie
  hier im Chat schreiben und einfach einfügen können.

### 7.1 Wünsche in Sprechblasen

- Bei etwa jedem zweiten Ruf zeigt das Tierchen statt nur ♪ eine Sprechblase, z.B.
  „Ich habe Hunger!“, „Mir ist langweilig.“, „Mein Bauch tut weh.“, „Ich will Gummibärchen!“
- B öffnet die Sprechblase, danach erscheinen 3 Bilder zur Auswahl (A/B/C).
  - Richtiges Bild: Das Tierchen bekommt es sofort, freut sich extra, +1 Bonus-Stern.
  - Falsches Bild: Kopfschütteln, das Kind darf nochmal. Kein Abzug.
- Daneben gibt es kleine Sätze ohne Aufgabe für Stimmung und Persönlichkeit
  („Heute ist ein schöner Tag.“, „Ich mag dich, {kind}!“) und spontane Wünsche, die zu
  etwas führen („Ich hätte so gern eine Mütze …“ → Laden).
- Wunschliste als Datei: Text, zugehöriges Bedürfnis, richtiges Bild, mögliche falsche Bilder.

### 7.2 Lese-Abenteuer (📖 im Menü)

- Eine Fortsetzungsgeschichte in Kapiteln, in der das Tierchen die Hauptfigur ist.
- **Jeden Tag wird ein neues Kapitel freigeschaltet** (nach der Schulzeit). Höchstens
  2 ungelesene Kapitel warten, damit sich kein Stapel aufbaut. Das Buch-Symbol in der
  Statusleiste zeigt ein neues Kapitel an, und das Tierchen ruft einmal: „Ich habe ein neues
  Abenteuer erlebt!“
- Ein Kapitel hat ca. 8–20 Seiten mit je 1–2 kurzen Sätzen, oft mit einem kleinen Bild.
- Das Display ist schwarz-weiß: Verständnisfragen dürfen nie nur über Farbe lösbar sein.
- **Forscherbuch:** Jedes Kapitel hat einen Merksatz. Nach dem Kapitel wird er mit Bild
  ins Forscherbuch eingetragen, das man im Bücherregal durchblättern kann.
- **Mindestens eine Entscheidung pro Kapitel**, z.B. „Geht {name} in die Höhle oder
  zum See?“ (A = Höhle, C = See). Die Wahl verändert die nächsten Seiten. Die Wege laufen
  danach wieder zusammen, damit die Textmenge überschaubar bleibt. Gewählte Entscheidungen
  werden gespeichert und können später wieder auftauchen („Weißt du noch, die Höhle?“).
- **Am Ende jedes Kapitels eine Verständnisfrage** mit 3 Bildern, z.B. „Was hat {name}
  im Wald gefunden?“
  - Richtig: 2 Sterne.
  - Falsch: Das Kind darf zurückblättern und nachlesen, dann nochmal antworten (1 Stern).
- Ein Abenteuer hat ca. 7–10 Kapitel. Am Ende gibt es einen **Schatz**: ein besonderes
  Accessoire, das man nicht im Laden kaufen kann.
- Gelesene Abenteuer stehen im **Bücherregal** (im Album) und können erneut gelesen werden.
- **Datenformat:** Seiten mit ID, Text, optionalem Bild und optionalen Auswahlmöglichkeiten
  (Text + Ziel-Seite) sowie Verständnisfrage (Text, richtiges Bild, falsche Bilder).
  Claude Code wählt ein Format, das sich gut von Hand schreiben lässt (z.B. Markdown oder
  JSON im Ordner `content/`, beim Build in ein C-Array umgewandelt). Zum Start baut Claude
  Code nur ein kurzes Test-Kapitel. Die echte Geschichte entsteht im Chat mit den Ideen des Kindes.
- **Erstes Abenteuer inkl. Formatvorschlag:** `content/abenteuer/01-giftige-tiere.md`.
  Claude Code soll genau dieses Format parsen können (Build-Skript, z.B. Python,
  erzeugt daraus ein C-Array).

### 7.3 „Was passt?“ (Lese-Spiel in der Spielhalle)

- Oben steht ein Wort oder Satz, darunter sind drei Bilder (je 24 × 24 px), Auswahl mit A/B/C.
- 8 Aufgaben pro Runde, 1 Stern pro richtiger Antwort. Bei einem Fehler wird kurz das
  richtige Bild gezeigt.
- **Stufen** (im Eltern-Menü einstellbar; automatischer Aufstieg nach 3 Runden mit
  mindestens 7 von 8 richtig):
  1. **Wörter**, auch zusammengesetzte: „Apfel“, „Schneemann“, „Feuerwehrauto“
  2. **Kurze Sätze**: „Der Hund schläft.“, „Die Sonne scheint.“
  3. **Genau lesen**: Kleine Wörter machen den Unterschied, und die drei Bilder
     unterscheiden sich nur in diesem Detail.
     - „Die Katze sitzt **auf** dem Tisch.“ / **unter** / **neben**
     - „Der Hund schläft **nicht**.“
     - „Ich sehe **drei** Äpfel.“ / zwei / vier
     Diese Bilder werden aus Einzel-Sprites zusammengesetzt (Katze + Tisch an
     unterschiedlicher Position, Apfel mehrfach gezeichnet). Das spart viel Zeichenarbeit.
- **Wortliste** als Datei: Wort oder Satz, Bild-ID(s), Stufe. So können wir z.B. Lernwörter
  aus der Schule ergänzen. Später (V3) über die WLAN-Webseite pflegbar.
- Bilder möglichst wiederverwenden (Essen, Accessoires, Hintergründe). Neue malt das Kind.

---

## 8. Zeit, Schlaf und Ruhezeiten

- Uhrzeit beim Start per WLAN (NTP) holen, danach intern weiterzählen. Zeitzone Europe/Berlin.
  Ohne WLAN: Uhrzeit im Eltern-Menü einstellbar.
- **Schlafenszeit** (Standard 19:30–7:00): Tierchen schläft automatisch, keine Rufe,
  Werte sinken nicht.
- **Schulzeit** (Standard Mo–Fr 7:45–13:00, im Eltern-Menü einstellbar):
  Tierchen ist „im Kindergarten“, keine Rufe, Werte sinken nicht. Auf dem Display sieht man
  ein kleines Schulhaus-Bild. So stört es nicht im Unterricht und das Kind muss sich keine
  Sorgen machen.
- Werte werden nur während der Wachzeit verrechnet. Nach dem Aufwachen aus dem Deep Sleep
  wird die verstrichene Zeit nachträglich verrechnet (unter Berücksichtigung der Ruhezeiten).

---

## 9. Sterne, Laden und Album

- **Sterne ★** verdient man mit Minispielen (und ein paar pro Tag für gute Pflege).
- **Laden** (unter ⚙ Mehr): Mit Sternen kauft man
  - Leckereien (Möhre, Apfel, Kuchen …: je eigene Ess-Animation, Laune +1 bis +2)
  - Lolly (8 ★): Energie +1, zählt aber wie 2 Snacks → zwei kurz hintereinander machen Bauchweh
  - **Milchstand:** Hafermilch-Flaschen gegen Sterne tauschen (1 Flasche = 3 Sterne)
  - **Accessoires**: Mütze, Brille, Krone, Fliege … werden als kleines Overlay-Sprite
    auf das Tierchen gezeichnet. Für Kinder in diesem Alter ein großer Ansporn.
  - Hintergründe für die Spielfläche (Wiese, Weltraum, Unterwasser)
- **Album**: Jede erreichte Entwicklungsstufe/Variante wird freigeschaltet und kann
  angesehen werden (Sammel-Motivation), dazu Bücherregal und Forscherbuch.

---

## 10. Eltern-Menü (A + C, 3 Sekunden)

Nicht für das Kind gedacht, kein Passwort nötig, die Tastenkombination reicht.

- Uhrzeit / WLAN-Zeit neu holen
- Schlafens- und Schulzeiten einstellen
- **Zeitraffer** (×1 / ×10 / ×60): zum Testen von Hunger, Entwicklung usw.
- Werte direkt setzen (Debug)
- Rechenspiel-Schwierigkeit
- Lesestufe für „Was passt?“ und Lese-Statistik (welche Wörter/Sätze oft falsch waren)
- Nächstes Kapitel sofort freischalten (zum Testen)
- Lautstärke (laut / leise / aus)
- Spielstand zurücksetzen (mit Sicherheitsabfrage: „Wirklich? B 3 s halten“)
- Akkuspannung und Firmware-Version anzeigen

---

## 11. Was das Kind entscheidet ✏️

Hier tragen wir die Ideen des Kindes ein, sobald sie feststehen.

- **Name des Tierchens:** **Muhli** ✅ (Standardname; `{name}` in Texten wird dadurch ersetzt)
- **Was für ein Wesen ist es?** **Eine kleine Kuh** ✅, schwarz-weiß gefleckt (ideal fürs
  monochrome Display). Besonderheit: **gibt Hafermilch, wenn sie morgens gemolken wird** ✅
  (siehe 4a).
- **Lieblingsessen** (wird die „Mahlzeit“-Grafik): _(offen)_
- **Lieblingssnack:** **australische Gummibärchen** ✅ (Snack-Grafik im Essen-Menü,
  kommen auch im ersten Lese-Abenteuer vor)
- **Die 2–3 Erwachsenen-Varianten:** _(offen)_
- **Erkennungsmelodie** (beim Schlüpfen, beim Einschalten): _(offen; das Kind kann sie auf dem
  Gerät im Melodie-Memory-Modus „komponieren“, oder wir nehmen ein Kinderlied)_
- **Gehäusefarbe / Form:** _(offen)_
- **Worum geht es im ersten Lese-Abenteuer?** _(offen: z.B. Schatzsuche, Weltraumreise,
  Ausflug in den Dschungel …)_
- **Lieblingswörter**, die im Lese-Spiel vorkommen sollen: _(offen)_
- **Lese-Schrift:** Schrift 2 „wie im Buch“ (U8g2 `helvR10`) ✅ (auf dem Gerät verglichen, 2026-11-14)

### Pixel-Art-Vorgaben für eigene Zeichnungen

| Was | Größe | Anzahl Bilder |
|---|---|---|
| Tierchen je Stufe | 32 × 32 px | 2 Bilder fürs Hüpfen + je 1 für fröhlich, traurig, essen, schlafen |
| Heuballen | 24 × 24 px | 2 (normal, wackelnd) |
| Menü-Symbole | 16 × 16 px | 8 |
| Essen/Snacks | 12 × 12 px | je 1 |
| Accessoires | 16 × 12 px | je 1 |
| Wort-Bilder (Lese-Spiel, Wünsche, Geschichte) | 24 × 24 px | je Wort 1 |

Tipp: Auf Karopapier ein 32×32-Quadrat aufmalen, jedes Kästchen ist ein Pixel
(nur schwarz oder weiß). Dann in **Piskel** nachzeichnen und über **image2cpp** in ein
C-Array umwandeln. Platzhalter-Grafiken baut Claude Code, bis eigene Bilder fertig sind.

---

## 12. Meilensteine

1. **V1 Grundspiel:** Heuballen → Baby-Kälbchen → Kälbchen, Melken, Essen, Putzen, Licht, Status, Kuscheln,
   Speicherung, Deep Sleep, Ruhezeiten, Eltern-Menü mit Zeitraffer
2. **V1 Spiele:** Links/Rechts, Obstregen, Hüpfer, Melodie-Memory + Sterne
3. **V1 Lesen:** Wunsch-Sprechblasen, „Was passt?“ Stufe 1–2, Lese-Abenteuer-Engine mit
   Test-Kapitel, danach das erste echte Abenteuer
4. **V2:** „Was passt?“ Stufe 3, alle Entwicklungsstufen, Laden, Accessoires, Album, weitere Minispiele
5. **V3 (Ideen):**
   - Kleine Webseite im WLAN, auf der die Eltern den Zustand sehen
   - Zwei Geräte „besuchen“ sich per Bluetooth und spielen gegeneinander
   - Home-Assistant-Anbindung (z.B. Tierchen sagt „Gute Nacht“, wenn das Licht ausgeht)
