# Verdrahtung

Alle Verbindungen des Taschenpixels an einem Ort. Wird mit jedem Hardware-Schritt
ergänzt. Die Pinbelegung ist im Code in `include/pins.h` festgelegt.

## Grundregeln

- Bauteile bekommen Strom immer von **3V3**, nie von **5V**.
- Verdrahten nur **ohne** eingestecktes USB-Kabel. Erst prüfen, dann einstecken.
- Kabelfarben einheitlich: **Rot = 3V3**, **Schwarz = GND**, Signalfarben je
  Bauteil (siehe Tabellen).

## Übersicht Pinbelegung

| Board-Pin | Funktion | Kabelfarbe | Ab Schritt |
|---|---|---|---|
| 3V3 | Versorgung (→ Schiene +) | Rot | 2 |
| GND | Masse für alles (→ Schiene −) | Schwarz | 2 |
| Schiene + | Display VCC | **Orange** | 2 |
| Schiene − | Display GND | **Gelb** (Achtung: Gelb ist hier Masse!) | 2 |
| GPIO 6 | Display SDA | Blau | 2 |
| GPIO 7 | Display SCL/SCK | **Grün** | 2 |
| GPIO 3 | Taster A (links) | Grün | 3 |
| GPIO 4 | Taster B (Mitte/OK) | Grün | 3 |
| GPIO 5 | Taster C (rechts) | Grün | 3 |
| GPIO 10 | Buzzer | Orange | 4 |
| GPIO 0 | Akkuspannung (Spannungsteiler) | Weiß | 7 |

Nicht benutzen: GPIO 2, 8, 9 (Strapping-Pins), GPIO 18/19 (USB).

## Board-Pinout (SuperMini, USB-C oben, Bauteilseite zu dir)

```
            ┌──[USB-C]──┐
  GPIO 5  ──┤ 5      5V ├── 5V   ← NICHT für Bauteile benutzen
  GPIO 6  ──┤ 6     GND ├── GND
  GPIO 7  ──┤ 7     3V3 ├── 3V3
  GPIO 8  ──┤ 8       4 ├── GPIO 4
  GPIO 9  ──┤ 9       3 ├── GPIO 3
  GPIO 10 ──┤ 10      2 ├── GPIO 2
  GPIO 20 ──┤ 20      1 ├── GPIO 1
  GPIO 21 ──┤ 21      0 ├── GPIO 0
            └───────────┘
```

Die Beschriftung steht meist auf der Rückseite oder neben den Lötpunkten.
Vor dem ersten Verdrahten einmal mit dem eigenen Board abgleichen.

## Schritt 1 – keine Verdrahtung

Nur USB-C-Kabel. Testprogramm lässt die blaue Onboard-LED blinken.

## Schritt 2 – Display (SH1106, I2C)

### Breadboard-Grundaufbau (gilt ab jetzt für alle Schritte)

Ein 830er-Breadboard hat:
- **Spalten 1–63** (Zahlen) und **Reihen a–e** (obere Hälfte) und **f–j** (untere Hälfte).
  Die 5 Löcher einer Spalte in **a–e** sind miteinander verbunden, ebenso die 5 in **f–j**.
  Über die Mittelrille hinweg ist **nichts** verbunden.
- **Stromschienen** oben und unten am Rand (rot `+`, blau `−`). Sie laufen der Länge
  nach durch. **Achtung:** Bei manchen Breadboards ist die Schiene in der Mitte
  unterbrochen (Lücke in der roten/blauen Linie) → dann eine kurze Brücke setzen.

Der SuperMini kommt **quer über die Mittelrille**, USB-C nach **links** zeigend,
Bauteilseite (mit dem Chip) nach oben. Die Pins landen in den Spalten 3–10:

```
Spalte:         3    4    5    6    7    8    9   10
obere Hälfte:  5V  GND  3V3   G4   G3   G2   G1   G0     (Reihe a–e)
               ─────────── Mittelrille ───────────
untere Hälfte: G5   G6   G7   G8   G9  G10  G20  G21     (Reihe f–j)
```

(Ergibt sich aus dem Pinout oben, um 90° nach links gedreht. **Mit dem Aufdruck
auf dem Board abgleichen** – stimmt er nicht, nach dem Aufdruck richten.)
Jeder Board-Pin belegt ein Loch seiner Spalte; die übrigen Löcher derselben Spalte
(gleiche Hälfte) sind „Verlängerungen“ dieses Pins, dort stecken die Kabel.

Die Stromschienen werden einmal versorgt und dienen ab jetzt allen Bauteilen:
- **3V3 (Spalte 5, oben) → obere rote Schiene `+`**
- **GND (Spalte 4, oben) → obere blaue Schiene `−`**

### Verdrahtungstabelle

| Von | Nach | Kabelfarbe |
|---|---|---|
| Board **3V3** (Spalte 5, obere Hälfte) | obere Schiene **+** | Rot |
| Board **GND** (Spalte 4, obere Hälfte) | obere Schiene **−** | Schwarz |
| Schiene **+** | Display **VCC** (auch „VDD“) | Orange |
| Schiene **−** | Display **GND** | Gelb |
| Board **GPIO 6** (Spalte 4, untere Hälfte) | Display **SDA** | Blau |
| Board **GPIO 7** (Spalte 5, untere Hälfte) | Display **SCL** (auch „SCK“) | Grün |

Das Display steckt **nicht** im Breadboard, sondern hängt an 4 Buchse–Stecker-Kabeln
(Farben wie in der Tabelle – so ist es im Prototyp tatsächlich verkabelt).
Breadboard: kleines Modell mit **30 Spalten**.

**Die Pin-Reihenfolge am Display ist NICHT einheitlich!** Bei 1,3"-Modulen gibt es
`GND VCC SCL SDA` und `VCC GND SCL SDA`. Immer nach dem Aufdruck auf dem Display
verkabeln, nie nach einer Skizze. Ein vertauschtes VCC/GND kann das Display zerstören.

### Skizze

```
 Spalte:        3     4     5    6  ...

 + Schiene ─────────────────●────────────●─────────────  (rot)
 − Schiene ───────────●──────────────●───────────────── (blau)
                      │     │        │   │
                   schwarz rot     gelb orange
                      │     │        │   │       ┌─────────────────────┐
 Reihe a–e:     5V   GND   3V3  G4   │   └──VCC──┤                     │
               ┌──────────────────┐  └──────GND──┤  Display (SH1106)   │
     USB-C  ═══│ ESP32-C3 SuperMini│        ┌─SCL─┤  hängt an Kabeln,   │
               └──────────────────┘        │┌SDA─┤  nicht im Breadboard│
 Reihe f–j:     G5   G6    G7    G8 ...    ││    └─────────────────────┘
                      │     │              ││
                      │     └─── grün ─────┘│
                      └───────── blau ──────┘

 Spalte 3 oben (5V): bleibt FREI!
```

### Checkliste vor dem Einstecken des USB-Kabels

1. [ ] USB-Kabel war während des Verkabelns **abgezogen**.
2. [ ] Display hat **4 Pins** (VCC, GND, SCL, SDA). Hat es 6–7 Pins, ist es ein
       SPI-Display → stoppen und melden.
3. [ ] Rotes Kabel zur Schiene kommt von **3V3** (Spalte 5), **nicht von 5V** (Spalte 3).
       In Spalte 3 (5V) steckt **kein** Kabel.
4. [ ] Display-VCC hängt an `+`, Display-GND an `−` – **laut Aufdruck auf dem Display**.
5. [ ] SDA → GPIO 6 (blau), SCL → GPIO 7 (grün). (Vertauscht ist ungefährlich,
       aber das Display bleibt dunkel.)
6. [ ] Falls die Stromschiene in der Mitte unterbrochen ist: Brücke gesetzt oder
       alles auf derselben Seite der Lücke.
7. [ ] Keine blanken Drahtenden berühren sich; die Rückseite des Displays liegt nicht
       auf Metall.
8. [ ] Mit Multimeter (Durchgangsprüfer) zwischen Schiene `+` und `−` messen:
       **kein Dauerpiepen**. Ein kurzes „Zirp“ ist normal (Kondensatoren laden sich),
       ein Dauerton heißt Kurzschluss → Fehler suchen.

### Woran man erkennt, dass es klappt

- Display zeigt **„Hallo“** mit Rahmen, unten hüpft ein Ball hin und her.
- Serial Monitor (`pio device monitor`) zeigt `I2C-Gerät gefunden: 0x3C` und
  `Display initialisiert`.

### Wenn nicht

| Symptom | Ursache / Prüfen |
|---|---|
| Serial: „Kein I2C-Gerät gefunden“ | Strom: Multimeter auf V=, rote Spitze an Display-VCC, schwarze an GND → ca. **3,3 V**? Wenn 0 V: Schienen-Lücke, Kabel sitzt nicht. Wenn 3,3 V: SDA/SCL vertauscht oder in falscher Spalte. |
| Serial: Gerät gefunden, Display bleibt dunkel | USB-Kabel einmal ab- und anstecken (Display wird nur beim Start eingerichtet). Sonst melden. |
| Bild verschoben, rechts ein Streifen „Pixelrauschen“ | Display hat doch einen SSD1306-Controller → melden, Konstruktor tauschen. |
| Gerät unter **0x3D** gefunden | Kein Problem, das Programm übernimmt die Adresse automatisch. |
| Display oder Board wird **warm/heiß** oder riecht | **Sofort USB abziehen.** Fast immer VCC/GND vertauscht oder 5V statt 3V3. |

## Schritt 3 – Taster

### Prinzip

Jeder Taster verbindet beim Drücken einen GPIO mit GND. Der Chip hat eingebaute
**Pull-up-Widerstände**: Sie halten den Pin im Ruhezustand auf HIGH (3,3 V),
gedrückt zieht der Taster ihn auf LOW. Deshalb: **keine Widerstände, kein 3V3 am
Taster** – nur GPIO und GND.

### Der 4-beinige Taster (6×6 mm)

Je zwei Beine sind innen **immer** verbunden, der Druck verbindet die beiden Paare.
Welche Beine ein Paar sind, sieht man nicht sicher. **Merkregel: Diagonal
gegenüberliegende Beine benutzen** – die sind nie dauerhaft verbunden, sondern
immer nur beim Drücken, egal wie herum der Taster steckt.

```
   Bein 1 ●───────● Bein 2          Benutze Bein 1 + Bein 4
          │ ┌───┐ │                 (oder Bein 2 + Bein 3),
          │ │ O │ │                 also immer DIAGONAL.
          │ └───┘ │
   Bein 3 ●───────● Bein 4
```

### Platzierung

Jeder Taster sitzt **quer über der Mittelrille** (zwei Beine in Reihe e, zwei in
Reihe f), rechts vom Board. So ist es im Prototyp tatsächlich gesteckt
(30-Spalten-Breadboard):

| Taster | Beine in Spalten | GPIO-Kabel steckt in | GND-Kabel steckt in |
|---|---|---|---|
| A (links) | 21 + 23 | Spalte **21, untere Hälfte** | Spalte **23, obere Hälfte** |
| B (Mitte) | 24 + 26 | Spalte **24, untere Hälfte** | Spalte **26, obere Hälfte** |
| C (rechts) | 27 + 29 | Spalte **27, untere Hälfte** | Spalte **29, obere Hälfte** |

Untere Hälfte links + obere Hälfte rechts = diagonal. ✔

### Verdrahtungstabelle

| Von | Nach | Kabelfarbe |
|---|---|---|
| Board **GPIO 3** (Spalte 7, **obere** Hälfte) | Taster A, Spalte 21 unten | Grün |
| Board **GPIO 4** (Spalte 6, **obere** Hälfte) | Taster B, Spalte 24 unten | Grün |
| Board **GPIO 5** (Spalte 3, **untere** Hälfte!) | Taster C, Spalte 27 unten | Grün |
| obere Schiene **−** | Taster A, Spalte 23 oben | Schwarz (kurz) |
| obere Schiene **−** | Taster B, Spalte 26 oben | Schwarz (kurz) |
| obere Schiene **−** | Taster C, Spalte 29 oben | Schwarz (kurz) |

Grün ist hier Taster-Signal; am Display ist Grün das SCL-Kabel. Beides steckt an
verschiedenen Stellen, also kein Problem – nur beim Nachverfolgen aufpassen.

⚠️ **Spalte 3 hat oben 5V und unten GPIO 5.** Das GPIO-5-Kabel gehört in die
**untere** Hälfte (Reihe f–j). In der oberen Hälfte von Spalte 3 steckt weiterhin nichts.

### Skizze

```
 Spalte:  3   4   5   6   7   ...   21  23 24  26 27  29
 − Schiene ───●────────────────────────────●──────●──────●──  (blau)
                                           │sw    │sw    │sw
 a–e:    5V GND 3V3  G4  G3             ┌──●  ┌──●  ┌──●
                      │   │             │ A │ │ B │ │ C │     ← Taster
 ═══ Mittelrille ═════╪═══╪═════════════│   │═│   │═│   │══
                      │   │             │   │ │   │ │   │
 f–j:    G5  G6  G7  G8   │             ●───┘ ●───┘ ●───┘
          │           │   └── grün ─────┘(21) │(24)  │(27)
          │           └────── grün ───────────┘      │
          └────────────────── grün ──────────────────┘
```

(Die Display-Kabel aus Schritt 2 bleiben unverändert stecken; hier nicht gezeichnet.)

### Checkliste vor dem Einstecken

1. [ ] USB-Kabel war beim Verkabeln abgezogen.
2. [ ] Jeder Taster steckt quer über der Mittelrille, alle 4 Beine sitzen fest
       (bei Bedarf Beinchen vorsichtig gerade biegen).
3. [ ] GPIO-Kabel und GND-Kabel eines Tasters liegen **diagonal** (unten links /
       oben rechts).
4. [ ] Am Taster hängt nur **GND** (schwarz) und ein **GPIO** (grün) – **kein 3V3**.
5. [ ] GPIO-5-Kabel steckt in der **unteren** Hälfte von Spalte 3, nicht oben bei 5V.
6. [ ] Optional mit Multimeter (Durchgangsprüfer) je Taster zwischen GPIO-Spalte
       und GND-Spalte: **piept nur beim Drücken**. Piept es immer → Taster um 90°
       drehen bzw. diagonal stecken.

### Woran man erkennt, dass es klappt

- Display zeigt oben drei Kästchen **A B C**. Solange eine Taste gedrückt ist,
  wird ihr Kästchen weiß.
- Kurz drücken → „A kurz“, mindestens 0,7 s halten → „A lang“ (erscheint schon
  beim Halten). Der Zähler zählt jedes Ereignis genau **einmal**.
- Serial Monitor zeigt z. B. `#3: Taste B kurz`.

### Wenn nicht

| Symptom | Ursache / Prüfen |
|---|---|
| Kästchen dauerhaft weiß, ohne Drücken | GPIO hängt direkt an GND: Kabel liegen nicht diagonal, oder GPIO-Kabel steckt in einer GND-Spalte. |
| Kästchen reagiert gar nicht | GPIO-Kabel in falscher Spalte/Hälfte (Spalte 3: unten!), oder GND-Kabel fehlt. |
| Falsche Taste reagiert (A statt C …) | Grüne Kabel vertauscht – ungefährlich, einfach umstecken. |
| Ein Druck zählt doppelt | Wackelkontakt am Taster oder Kabel – fester eindrücken. Sonst melden (Entprellzeit erhöhen). |

## Schritt 4 – Buzzer

### Zuerst: Welcher Buzzer ist es?

„Passive Buzzer“ gibt es in zwei Bauarten, die unterschiedlich angeschlossen werden:

| | **Piezo** | **Magnetisch** (elektromagnetisch) |
|---|---|---|
| Innen | Keramikscheibe | kleine Spule + Metallplättchen |
| Multimeter (Ω-Bereich) zwischen den Beinchen | **OL / unendlich** | **ca. 12–50 Ω** |
| Stromaufnahme | winzig | 70–250 mA → **zu viel für einen GPIO** (max. ~40 mA) |
| Anschluss | **Variante A**: direkt, mit 100-Ω-Vorwiderstand | **Variante B**: über Transistor |

Kein Multimeter? Shop-Beschreibung lesen („Piezo“ vs. „magnetic/electromagnetic“).
Im Zweifel **Variante B** – sie funktioniert mit beiden Bauarten sicher
(mit einem Piezo allerdings leiser).

Polarität: Das **längere Bein** bzw. die Markierung **„+“** auf dem Gehäuse ist Plus.
Den Aufkleber auf der Oberseite drauflassen oder abziehen ist egal (abgezogen lauter).

Freier Platz auf dem Breadboard: **Spalten 11–20, untere Hälfte (f–j)**.
GPIO 10 liegt in **Spalte 8, untere Hälfte**.

**Im Prototyp verbaut: Piezo → Variante A** (läuft, Melodien gut hörbar).

### Variante A – Piezo-Buzzer (direkt)

Warum der 100-Ω-Widerstand? Ein Piezo verhält sich wie ein kleiner Kondensator:
Bei jedem Umschalten fließt kurz ein Stromstoß. Der Widerstand begrenzt ihn und
schützt den GPIO. (Farbringe 100 Ω: braun-schwarz-braun-gold bzw. bei 5 Ringen
braun-schwarz-schwarz-schwarz-braun. Im Zweifel mit dem Multimeter nachmessen.)

| Von | Nach | Kabel / Bauteil |
|---|---|---|
| **GPIO 10** (Spalte 8, unten) | Spalte 14, unten | **Widerstand 100 Ω** (Beine umbiegen, ein Bein je Spalte) |
| Spalte 14, unten | Buzzer **+** | Buzzer-Bein steckt direkt in Spalte 14 |
| Buzzer **−** | Spalte 17, unten | Buzzer-Bein steckt direkt in Spalte 17 |
| Spalte 17, unten | obere Schiene **−** | Schwarz |

```
 Spalte:  3   4   5   6   7   8  ...  14       17
 − Schiene ───────────────────────────────────────●──── (blau)
 a–e:    5V GND 3V3  G4  G3  G2                   │
 ═══ Mittelrille ═════════════════════════════════╪════
 f–j:    G5  G6  G7  G8  G9 G10                   │sw
                              │                   │
                              └─[100 Ω]─●  (+)BUZ(−) ●
                                       14          17
```

### Variante B – magnetischer Buzzer (mit Transistor)

Warum ein Transistor? Die Spule zieht mehr Strom, als ein GPIO liefern darf.
Der Transistor ist ein elektronischer Schalter: Der GPIO steuert ihn mit wenig
Strom (über 1 kΩ an der „Basis“), der Transistor schaltet den großen Strom
vom 3V3-Anschluss durch den Buzzer nach GND.

**Transistor BC547 – Beinbelegung:** flache, beschriftete Seite zu dir, Beine nach
unten: **links C (Collector), Mitte B (Basis), rechts E (Emitter)**.
⚠️ Ein **2N2222/PN2222** im Plastikgehäuse ist genau **umgekehrt** (E-B-C)! Typ ablesen.

| Von | Nach | Kabel / Bauteil |
|---|---|---|
| BC547 **C** | Spalte 12, unten | Transistor-Bein (flache Seite zur Kante j, also zu dir) |
| BC547 **B** | Spalte 13, unten | Transistor-Bein |
| BC547 **E** | Spalte 14, unten | Transistor-Bein |
| **GPIO 10** (Spalte 8, unten) | Spalte 13 (Basis) | **Widerstand 1 kΩ** (braun-schwarz-rot-gold bzw. braun-schwarz-schwarz-braun-braun) |
| Spalte 14 (Emitter) | obere Schiene **−** | Schwarz |
| Buzzer **−** | Spalte 12 (Collector) | Buzzer-Bein |
| Buzzer **+** | Spalte 17, unten | Buzzer-Bein |
| Spalte 17, unten | obere Schiene **+** (3V3) | Rot |
| *(empfohlen)* Diode 1N4148 | Ring-Seite in Spalte 17, andere Seite in Spalte 12 | schützt den Transistor vor Spannungsspitzen der Spule |

```
 Spalte:  3   4   5   6   7   8  ...  12  13  14      17
 + Schiene ──────────────────────────────────────────●── (rot)
 − Schiene ──────────────────────────────────●──────│─── (blau)
 a–e:    5V GND 3V3  G4  G3  G2              │sw     │rot
 ═══ Mittelrille ════════════════════════════╪═══════╪══
 f–j:    G5  G6  G7  G8  G9 G10      C   B   E       │
                              │      │   │           │
                              └─[1 kΩ]───┘           │
                                     │               │
                                    (−)───BUZZER───(+)
                                     12              17
             BC547: flache Seite zu dir, Beine C-B-E von links nach rechts
```

### Checkliste vor dem Einstecken

1. [ ] USB-Kabel war beim Verkabeln abgezogen.
2. [ ] Bauart geklärt (Multimeter oder Beschreibung) und passende Variante gesteckt.
3. [ ] Variante A: Der Widerstand sitzt **zwischen** GPIO 10 und Buzzer – der Buzzer
       hängt **nicht** direkt am GPIO.
4. [ ] Variante B: Transistor-Typ abgelesen, Beine C-B-E in der richtigen
       Reihenfolge; 1 kΩ an der **Mitte** (Basis); Buzzer-Plus an **3V3**, nicht 5V.
5. [ ] Kein Kabel in Spalte 3 oben (5V).
6. [ ] Die Bauteilbeine berühren sich nicht gegenseitig (gerade bei den eng
       stehenden Transistorbeinen).

### Woran man erkennt, dass es klappt

- Direkt nach dem Einstecken: kurzer aufsteigender **Jubel-Jingle**.
- Taste **A**: „Alle meine Entchen“, **B**: kurzer Piep, **C**: trauriger Jingle,
  **B lang**: stumm an/aus („STUMM“ oben rechts).
- Das Display zeigt „Spielt: …“, solange eine Melodie läuft.

### Wenn nicht

| Symptom | Ursache / Prüfen |
|---|---|
| Völlig still, Display zeigt „Spielt“ | Buzzer-Beine in falschen Spalten, Widerstand nicht in Spalte 8 unten, GND-Kabel fehlt. Ist „STUMM“ an? → B lang drücken. |
| Nur ein Klicken statt Tönen | Vermutlich ein **aktiver** Buzzer (hat eigene Elektronik, spielt nur einen festen Ton) → anderen Buzzer nehmen. |
| Sehr leise | Variante A mit magnetischem Buzzer → Variante B. Oder Piezo hinter Transistor (Variante B) → Variante A. |
| Board startet neu / USB trennt beim Ton | Magnetischer Buzzer hängt direkt am GPIO → sofort abziehen, Variante B bauen. |
| Transistor wird warm | Beinbelegung falsch (C/E vertauscht, 2N2222 statt BC547?) → abziehen, prüfen. |

## Schritt 6 – Deep Sleep (keine neue Verdrahtung)

Die Taster an GPIO 3/4/5 wecken das Gerät aus dem Deep Sleep. Die internen Pull-ups
bleiben dabei aktiv, auf dem Breadboard ist nichts zu ändern.

Für das fertige Gerät empfiehlt Espressif zusätzlich je einen **10-kΩ-Widerstand
von jedem Taster-GPIO nach 3V3** (externe Pull-ups), weil das Wecken auf LOW damit
unempfindlicher gegen Störungen ist. Kommt beim Löten der Platine dazu.

## Schritt 7 – Akku (geplant – erst aufbauen, wenn Regler geprüft und Teile da sind)

### Das Prinzip

```
 [LiPo 3,7 V   ]──JST──[Adafruit Micro-Lipo]──BAT──[Schalter]──┬──|>|── 5V-Pin SuperMini
  250 mAh, mit          (lädt über eigene     GND              │ 1N5817     │
  Schutzplatine          USB-C-Buchse, 100 mA)  │              │            ▼
                                                │           220 kΩ    Spannungsregler auf
                                                │              ├── GPIO 0 (Messung)
                                                │           220 kΩ   dem Board → 3,3 V
                                                │              │
 GND ───────────────────────────────────────────┴──────────────┴── GND SuperMini
```

- **Laden** nur über die USB-C-Buchse des **Chargers** (am besten mit Schalter auf AUS).
  Er lädt mit 100 mA – schonend für den 250-mAh-Akku (max. 250 mA laut Datenblatt). Vor Tiefentladung und Kurzschluss
  schützt die **Schutzplatine im Akku** (gelber Bereich am Kabelende).
- **Akku → 5V-Pin:** Der 5V-Pin führt auf den Spannungsregler des SuperMini, der daraus
  3,3 V macht. Ein voller LiPo hat 4,2 V, ein leerer ca. 3,4 V – das reicht dem Regler,
  *wenn* es ein Typ mit kleinem Spannungsverlust ist (deshalb die Prüfung unten).
- **Warum die Diode?** Steckt das USB-Kabel am SuperMini (zum Flashen), liegen am 5V-Pin
  5 V. Ohne Diode würden diese 5 V ungebremst in den Akku drücken. Die Schottky-Diode
  lässt Strom nur vom Akku zum Board durch. Sie kostet ca. 0,2 V, das ist eingeplant.
- **Spannungsteiler (2 × 220 kΩ):** Der Messeingang verträgt nur ca. 2,5 V. Der Teiler
  halbiert die Akkuspannung (4,2 V → 2,1 V). Er sitzt **hinter** dem Schalter, damit er
  im ausgeschalteten Zustand keinen Strom zieht. Der 100-nF-Kondensator glättet die Messung.

### Messung 1 (geht schon jetzt): Hat das Board eine Diode am USB?

Nur USB-Kabel am Board, sonst nichts geändert. Multimeter auf **V=** (20-V-Bereich):
schwarze Spitze an **G**, rote an **5V**.

| Anzeige | Bedeutung |
|---|---|
| **4,6–4,8 V** | Board hat eine Diode zwischen USB und 5V-Pin. Unsere 1N5817 ist dann doppelte Sicherheit (bleibt trotzdem drin). |
| **5,0–5,2 V** | Keine Diode auf dem Board → unsere **1N5817 ist Pflicht**. |

**Ergebnis im Prototyp (2026-11-14): 5,1 V → die 1N5817 ist Pflicht.**
Ohne sie nie gleichzeitig Akku (Schalter EIN) und USB am Board anschließen.

### Vorher prüfen: Spannungsregler des SuperMini

Auf der Oberseite, nahe der USB-Buchse, sitzt ein kleiner Chip mit 5 (selten 3) Beinchen
und einem kurzen Aufdruck (z. B. „6211…“, „65…“, „662K“, „4A2D“). **Aufdruck ablesen oder
scharf fotografieren und Claude zeigen.** Davon hängt ab, wie weit der Akku leer werden
darf, bevor die 3,3 V einbrechen.

### Löten nötig

Der Adafruit-Charger hat Lötpunkte statt Stifte. Anlöten (oder eine kurze
Stiftleiste einlöten und Jumperkabel benutzen):
- ein rotes Kabel an **BAT**
- ein schwarzes Kabel an **GND**
- **5V** bleibt frei (das ist der Eingang von der USB-Buchse des Chargers).

Der Akku wird in die **JST-Buchse** des Chargers gesteckt.

### Verdrahtungstabelle (Breadboard)

| Von | Nach | Kabel / Bauteil |
|---|---|---|
| Akku | Charger-JST-Buchse | Stecker |
| Charger **BAT** | Spalte 13 oben (Schalter-Mitte) | Rot |
| Charger **GND** | obere Schiene **−** | Schwarz |
| Schalter (3 Beine) | Spalten 12, 13, 14 oben | Schalter-Beine |
| Spalte 14 oben | Spalte 17 oben | **Diode 1N5817**, **Ring (Kathode) in Spalte 17** |
| Spalte 17 oben | Spalte 3 oben (**5V-Pin**) | Rot |
| Spalte 14 oben | Spalte 10 oben (**GPIO 0**) | **Widerstand 220 kΩ** |
| Spalte 10 oben (GPIO 0) | obere Schiene **−** | **Widerstand 220 kΩ** |
| Spalte 10 oben (GPIO 0) | obere Schiene **−** | **Kondensator 100 nF** |

Ab jetzt ist Spalte 3 oben (5V) **belegt** – aber nur mit dem Kabel von der Diode.
Nach wie vor gilt: **nichts von 5V an einen GPIO oder an die 3V3-Schiene.**

```
 Spalte:   3   4   5   6   7   8   9  10  11  12  13  14  15  16  17
 − Schiene ──────●──────────────────────●●───────────────────────────── (blau)
                 │GND                   ││ 220k + 100nF
 a–e:     5V  GND 3V3  G4  G3  G2  G1  G0      [Schalter]              (oben)
           ▲                            ▲       12  13  14
           │                            │            ▲   │
           │                            └──[220 kΩ]──────┤
           │                                         │   └──|>|──● 17
           └──────────────── rot ───────────────────────────────┘
                                                     │ rot (BAT)
                                             [Charger] ── GND schwarz → − Schiene
                                                 │ JST
                                              [ LiPo ]
```

**Im Prototyp gesteckt (2026-11-17, Schritt 7b, noch ohne Akku):** Schalter in Reihe a
(EIN-Bein in Spalte 14, per Durchgangsprüfer bestimmt), Diode Reihe b, 220 kΩ 14→10 flach in
Reihe e. Test mit USB am Board: Spalte 17 = 5,1 V, Spalte 14 = 0 V (Diode sperrt richtig),
Spalte 10 = 0 V.

**Schritt 7c – erster Akkubetrieb (2026-11-17, beide USB ab, Akku halb voll):**

| Messpunkt | gemessen | Bewertung |
|---|---|---|
| BAT am Charger | 3,89 V | Referenz für die Akku-mV-Anzeige; ob das Laden klappt, ist noch offen |
| Spalte 14 (nach Schalter) | 3,89 V | Schalter ohne Verlust ✓ |
| Spalte 3 (5V-Pin, nach Diode) | 3,71 V | Diode verliert 0,18 V (Schottky bei kleinem Strom) ✓ |
| Spalte 5 (3V3) | 3,31 V | Regler „VAVF“ regelt sauber ✓ |
| Spalte 10 (Teiler) | 1,91 V | ≈ halbe Akkuspannung (Multimeter belastet etwas) ✓ |
| Eltern-Menü Akku-mV | 3786 mV | 104 mV (2,7 %) zu niedrig → `AKKU_TEILER` 2,0 → 2,055 (Firmware 0.27.2) |

Mit 0.27.2 zeigt das Eltern-Menü 3933 mV bei 3,89 V an BAT (+43 mV). Der ADC streut zwischen
Messungen um ca. ±1 %; Entscheidung: so lassen (Abschalten dann bei echten ~3,36 V,
der Regler liefert dort noch ca. 3,1 V – unkritisch).

### Checkliste vor dem ersten Einschalten

1. [ ] Schalter auf **AUS**, USB-Kabel am SuperMini **abgezogen**.
2. [ ] **JST-Polarität geprüft – VOR dem ersten Einstecken des Akkus:** Am Charger ist
       neben der JST-Buchse **+** und **−** aufgedruckt. Das **rote** Akkukabel muss auf
       der **+**-Seite landen. Stecker des Akkus daneben halten und vergleichen.
       Passt es nicht: **nicht einstecken!** (JST-Stecker verschiedener Hersteller sind
       oft verkehrt herum belegt – dann melden, die Kontakte lassen sich umstecken.)
       **Im Prototyp (2026-11-17): Akku-Stecker war verpolt → beide Kontakte im JST-Gehäuse
       getauscht (Zunge im Seitenfenster mit Nadel runterdrücken, Kontakt herausziehen,
       immer nur einer auf einmal, blanken Kontakt mit Klebeband sichern). Danach
       3,9 V positiv am Stecker gemessen.**
3. [ ] Nach dem Einstecken: Multimeter V=, rote Spitze an **BAT**, schwarze an **GND**
       des Chargers → **positiv** 3,6–4,2 V.
4. [ ] Diode: **Ring zeigt zur 5V-Seite** (Spalte 17 → Kabel zu Spalte 3).
5. [ ] Die beiden 220-kΩ-Widerstände (rot-rot-gelb) sitzen wie in der Tabelle;
       GPIO 0 hängt **nicht** direkt am Akku.
6. [ ] Keine blanken Akkukabel, die sich berühren können. LiPo nicht knicken oder
       durchstechen; nur auf nicht brennbarer Unterlage laden, nicht unbeaufsichtigt.
7. [ ] Mit dem Multimeter (Durchgangsprüfer) zwischen 5V-Spalte und −-Schiene:
       **kein Dauerton**.

### Erstes Einschalten und Messen

1. Schalter **EIN** (ohne USB). Muhli sollte starten.
2. Multimeter V= gegen GND messen:
   - 5V-Pin: Akkuspannung minus ca. 0,2 V (z. B. 3,9 V)
   - 3V3-Pin: **3,2–3,3 V**
   - GPIO 0: ca. **halbe Akkuspannung** (1,8–2,1 V)
3. In der Statusleiste rechts erscheint ein **Batterie-Symbol** mit Füllstand.

### Wenn nicht

| Symptom | Ursache / Prüfen |
|---|---|
| Nichts passiert | Akku leer oder Schutzplatine hat abgeschaltet → Charger per USB-C anstecken (Lade-LED leuchtet beim Laden, geht aus, wenn voll). Diode verkehrt herum? |
| 3V3-Pin deutlich unter 3,2 V | Regler braucht mehr Spannung als der Akku liefert → Regler-Typ klären |
| Kein Batterie-Symbol | Teiler fehlt/falsch, GPIO 0 misst unter 2,5 V × ½ → Verdrahtung Spalte 10/14 prüfen |
| Irgendetwas wird warm | **Sofort Schalter AUS**, Akku abziehen, Polarität prüfen |

### Strommessung (2026-11-17, Akku 3,89 V, Multimeter statt Schalter zwischen Spalte 13 und 14)

| Zustand | Strom |
|---|---|
| wach, Display an | 34,5 mA |
| Deep Sleep, Display aus | **0,47 mA** – erwartet waren 20–60 µA |

Etwa 0,4 mA zu viel. Verdächtig: Display-Modul (eigener Regler/Pull-ups), Onboard-LEDs, Regler „VAVF“.
Rechnung: 1 h Spielen pro Tag ≈ 35 mAh + 23 h Schlaf ≈ 11 mAh → Akku (250 mAh) hält ca. 5 Tage;
mit 30 µA Schlafstrom wären es ca. 7 Tage, ganz ohne Spielen 22 Tage statt mehrerer Monate.

**Test 2026-11-17:** Keine LED glimmt sichtbar. Display-VCC abgezogen → 0,46 mA (Display ist es
nicht). Hauptverdacht: die RGB-LED an GPIO 8 ist eine WS2812 („intelligente“ LED), deren Steuerchip
auch aus ca. 0,5–1 mA zieht – laut mischianti.org typisch für den „SuperMini Plus“
(Standard-SuperMini ca. 43 µA). Abhilfe nur durch Auslöten der LED (dann GPIO 8 mit 10 kΩ
nach 3V3 ziehen, weil Strapping-Pin).
**Entscheidung (2026-11-17):** LED bleibt drin – Schlafstrom 0,47 mA wird akzeptiert.

## Finaler Innenaufbau (Plan B, beschlossen 2026-11-18)

Gehäuse bleibt **22 mm** dick. Lötplatine EPLZON (Steckbrett-Layout, je 5 Löcher pro Spalte und
Hälfte verbunden, keine Stromschienen) wird **auf 11 Spalten gekürzt**. Darauf nur SuperMini,
Diode, Spannungsteiler, Kondensator, 100-Ω-Buzzer-Widerstand. Alles andere hängt an Kabeln.

Koordinaten: Mitte des Kuhkopfs = 0, x nach rechts, y nach oben (von vorne gesehen),
z = Tiefe (Rückwand innen z = 2, Display-Rückseite z ≈ 14,5).

| Teil | Lage x / y (mm) | z (mm) |
|---|---|---|
| Lötplatine (Lötseite nach hinten) | x −26…2, y −12,5…21 | 2–4,6 |
| SuperMini (mit Plastikleiste) auf Platinenspalten P1–P8, USB-C nach links | USB-Spitze 1 mm in der linken Wand | bis 11,3 |
| Akku 30×20×5 (hochkant, auf dem Boden) | x 2,6…22,6, y −13…17 | 2–7 |
| Buzzer Ø 11,8 × 9,2 | Mitte x 12, y 25 | 2–11,2 |
| Charger 23×19×7,3, USB-C nach unten | x ±11,5, y −32…−13 | 2–9,3 |
| Taster 8 mm auf eigenem Halter | x −14/0/14, y −22 | Halter 13,4–15 |
| Schalter | rechte Wand, y −5 (wie bisher) | |

Höchstes Teil SuperMini (11,3) → 3,2 mm Luft bis zum Display. Knapp: Breite (je 0,5–1,5 mm
zwischen Platine, Akku, Schalter), Platine oben links 0,6 mm zum Schraubdom.

Platinenspalten (P1 = USB-Seite), wie die Spalten 3–10 auf dem Steckbrett:

| Spalte | obere Hälfte | untere Hälfte |
|---|---|---|
| P1 | 5V | GPIO 5 |
| P2 | GND | GPIO 6 |
| P3 | 3V3 | GPIO 7 |
| P4 | GPIO 4 | GPIO 8 |
| P5 | GPIO 3 | GPIO 9 |
| P6 | GPIO 2 | GPIO 10 |
| P7 | GPIO 1 | GPIO 20 |
| P8 | GPIO 0 | GPIO 21 |
| P9–P11 | frei (Diode, Teiler, GND-Sammelpunkt) | frei (Buzzer-Widerstand) |

**Geändert 2026-11-18 nach einer Probe-Anordnung (Foto):** Akku oben quer (x ±15, y 12,8–32,8),
Platine links (x −26…0, y −21…12,5), Buzzer rechts Mitte (15, 5), Charger rechts unten
(x 4…27,5, y −21,5…−2,6, Lade-USB nach rechts), Schalter unten (Mitte x 10). Die Tabelle oben
ist damit überholt; Maße der Öffnungen in CLAUDE.md „Gehäuse“.

Ursprünglich geplante Gehäuse-Änderungen: Flash-USB-Schlitz links (ca. 12,5 × 7 mm, über der Trennebene), Lade-USB
unten an die Charger-Buchse, Schalllöcher hinter den Buzzer, Halter für 8-mm-Taster, Stege für
Platine/Akku/Charger.

Charger: Lötbrücke „500mA“ **offen lassen** (sonst 500 mA Ladestrom, Akku verträgt 250 mA).
Im Prototyp ist das GND-Kabel am Charger **blau**, BAT rot.

### Lötplan Platine (Stand 2026-11-18)

SuperMini 2 Löcher nach **unten** versetzt (dann je Spalte oben 4, unten 1 Loch frei).
Spalte P9 liegt halb unter dem SuperMini → bleibt **leer** (Teile dürfen darüber hinweg).

Knoten auf P10/P11:

| Knoten | Bedeutung | Was dort hineinkommt |
|---|---|---|
| P10 oben | **BAT geschaltet** (vom Schalter) | Kabel vom Schalter (EIN-Bein), Diode Anode, R1 |
| P11 oben | **Messpunkt** (→ GPIO 0) | R1, R2, Kondensator, Brücke zu P8 oben |
| P10 unten | **5V** hinter der Diode | Diode Kathode (Ring), Brücke zu P1 oben |
| P11 unten | **GND-Sammelpunkt** | R2, Kondensator, Brücke zu P2 oben, Buzzer − |

| Bauteil | Von | Nach | Montage |
|---|---|---|---|
| Diode 1N5817 | P10 oben | P10 unten (**Ring unten**) | flach über die Mittelrille |
| R1 220 kΩ | P10 oben | P11 oben | **stehend** (ca. 8 mm hoch), äußere Reihe |
| R2 220 kΩ | P11 oben | P11 unten | flach über die Mittelrille |
| C 100 nF | P11 oben | P11 unten | flach neben R2 (gleiche Knoten, dürfen sich berühren) |
| Brücke weiß | P11 oben | P8 oben (GPIO 0) | Vorderseite, äußerste Reihe, isoliert |
| Brücke rot | P10 unten | P1 oben (5V) | **Rückseite**, isoliert |
| Brücke schwarz | P11 unten | P2 oben (GND) | **Rückseite**, isoliert |

Lochbelegung (je Spalte und Hälfte Loch 1 = Platinenrand außen … Loch 5 = an der Mittelrille;
SuperMini-Pins oben in Loch 5, unten in Loch 2):

| Spalte | oben | unten |
|---|---|---|
| P1 | 5 Pin 5V, 4 rote Brücke (von hinten) | 2 Pin GPIO 5, 1 Taster C |
| P2 | 5 Pin GND, 4 schwarze Brücke (von hinten), 1 Display-GND, 2 Taster-GND, 3 Charger-GND | 2 Pin GPIO 6, 1 Display SDA |
| P3 | 5 Pin 3V3, 1 Display VCC | 2 Pin GPIO 7, 1 Display SCL |
| P4 | 5 Pin GPIO 4, 1 Taster B | 2 Pin GPIO 8 |
| P5 | 5 Pin GPIO 3, 1 Taster A | 2 Pin GPIO 9 |
| P6 | 5 Pin GPIO 2 | 2 Pin GPIO 10, 1 Buzzer (über 100 Ω) |
| P8 | 5 Pin GPIO 0, 3 weiße Brücke | 2 Pin GPIO 21 |
| P10 | 1 R1, 2 Schalter (Etappe 3), 3 frei (weiße Brücke läuft drüber), 5 Diode Anode | 5 Diode Kathode (Ring), 4 rote Brücke (von hinten) |
| P11 | 1 R1, 3 weiße Brücke, 4 Kondensator, 5 R2 | 5 R2, 4 Kondensator, 3 schwarze Brücke (von hinten), 2 Buzzer − (Etappe 3) |

Etappe 1 und 2 gelötet und geprüft (2026-11-18): Flashen klappt, 3V3 = 3,30 V am USB, Brücken
und Kurzschluss-Test ok, Diode 0,17 V / OL.
**Charger defekt (2026-11-20):** Lädt nicht. Gemessen: Charger-5V 5,1 V; BAT mit Akku 3,68 V mit
und ohne Lade-Kabel (kein Ladestrom); ohne Akku 4,3 V im Leerlauf, aber Muhli startet am Charger
allein nicht (liefert keinen Strom). Tausch: BAT (rot) und GND (blau) am alten Charger ablöten, an
den neuen anlöten, Lötbrücke „500mA“ offen, Akku einstecken (Rot auf +).

Etappe 3 (Kabel nach außen) gelötet (2026-11-18): Muhli läuft an USB und auf Akku, Tasten und
Ton gehen. Auf Akku: 5V-Pin (P10 unten) 3,7 V, 3V3 3,3 V, Eltern-Menü 3962 mV.

Ins Gehäuse eingebaut (2026-11-19). Das gedruckte Gehäuse wurde von Hand nachgearbeitet.

Kabel nach außen:

| Von Platine | Nach | Farbe |
|---|---|---|
| P3 oben (3V3) | Display VCC | Orange |
| P2 oben (GND) | Display GND | Gelb |
| P2 unten (GPIO 6) | Display SDA | Blau |
| P3 unten (GPIO 7) | Display SCL | Grün |
| P5 oben (GPIO 3) | Taster A | Grün |
| P4 oben (GPIO 4) | Taster B | Grün |
| P1 unten (GPIO 5) | Taster C | Grün |
| P2 oben (GND) | Taster-GND (auf dem Halter von Taster zu Taster weitergeführt) | Schwarz |
| P6 unten (GPIO 10) | 100 Ω **im Kabel** (Schrumpfschlauch) → Buzzer + | Orange |
| P11 unten (GND) | Buzzer − | Schwarz |
| P10 oben (BAT geschaltet) | Schalter EIN-Bein | Rot |
| – | Charger BAT → Schalter Mitte | Rot (vorhanden) |
| P2 oben (GND) | Charger GND | Blau (vorhanden) |

Belegung P2 oben: Brücke von P11, Display-GND, Taster-GND, Charger-GND = alle 4 Löcher.

## Schritt 29 – Elko für WLAN (nachrüsten auf der Platine)

> **Stand 2026-11-19: nicht eingebaut.** Der Test auf Akku ohne Elko lief ohne Brownout.
> Diese Anleitung nur benutzen, falls Muhli beim WLAN neu startet bzw. Info
> „WLAN aus (Brownout)“ zeigt.

Warum: Beim Senden zieht WLAN kurz ~0,3 A. Der Akku liefert höchstens 0,5 A, dazu kommen
Diode und Kabel – die Spannung am 5V-Pin kann kurz einbrechen, der ESP32 startet dann neu
(„Brownout“). Ein Elko (220 µF) direkt am 5V-Pin liefert diese kurzen Spitzen selbst.

Wohin: zwischen **5V** (hinter der Diode) und **GND**. Auf der Platine sind dafür zwei
nebeneinanderliegende freie Löcher da:

| Elko-Bein | Platine | Netz | Kabel |
|---|---|---|---|
| **+** (langes Bein, ohne Streifen) | **P10 unten, Loch 1** (Rand) | 5V (Diode Kathode, rote Brücke zum 5V-Pin) | keins – Bein direkt einlöten |
| **−** (kurzes Bein, Seite mit Streifen „−“) | **P11 unten, Loch 1** (Rand) | GND-Sammelpunkt | keins – Bein direkt einlöten |

```
 Platine unten (Loch 1 = Rand, Loch 5 = Mittelrille), Ansicht von vorne

          P10        P11
 Loch 5   Diode K    R2
 Loch 4   rote Br.   100 nF
 Loch 3   frei       schwarze Br.
 Loch 2   frei       Buzzer −
 Loch 1   [+]──────[−]      ← Elko 220 µF, Streifen zeigt zu P11
           │  ELKO  │
           └────────┘  (flach umgelegt, liegt über dem Rand / neben der Platine)
```

Wenn nach vorne kein Platz ist (Elko ist 7–11 mm hoch): Beine auf ca. 5 mm kürzen,
Elko **flach umlegen** (Beine um 90° biegen), sodass er neben bzw. über dem Platinenrand
liegt und nirgends gegen das Gehäuse drückt. Alternativ von der Rückseite einlöten.

### Checkliste vor dem Einschalten
- Schalter **AUS**, USB abgezogen.
- **Polarität:** Streifen („−“) auf dem Becher zeigt zu **P11**. Falsch herum kann ein Elko
  heiß werden und aufplatzen.
- Durchgangsprüfer: Elko + ↔ P10 unten Loch 5 (Diode, Ring) **piept**; Elko − ↔ P2 oben
  (GND) **piept**; Elko + ↔ Elko − **piept nicht dauerhaft** (ein kurzes Zirpen beim Anlegen
  ist normal – der Elko lädt sich über das Messgerät auf).
- Keine Lötbrücke zu P10 unten Loch 2 / P11 unten Loch 2 (Buzzer −) – die sind zwar
  ebenfalls 5V bzw. GND, aber sauber getrennt ist besser zu prüfen.

### Woran man erkennt, dass es klappt
- Muhli startet wie vorher (USB und Akku).
- Eltern-Menü → Info, Zeile 2: nach B „WLAN verbindet …“ → „Uhr v. WLAN hh:mm“ – **auf Akku**,
  ohne dass Muhli neu startet. Danach steht in der Zeile **nicht** „WLAN aus (Brownout)“.

### Wenn nicht
| Was | Prüfen |
|---|---|
| Muhli startet beim WLAN neu, Info zeigt „WLAN aus (Brownout)“ | Elko richtig angelötet? Spannung 5V-Pin auf Akku (sollte ≈ Akku − 0,2 V sein). Akku voll genug (≥ 3,7 V)? Sonst melden – dann Sendeleistung weiter senken. |
| Elko wird warm | Sofort ausschalten – falsch herum eingelötet. Neuen Elko richtig herum einsetzen. |
| Kurzschluss-Piepen dauerhaft | Lötbrücke zwischen P10 und P11 unten suchen und mit Entlötlitze trennen. |

## Schritt 32 – Eigene Platine (Variante A): Schaltplan

> **Stand 2026-12-04: Schaltplan fertig, ERC ohne Fehler. Platinenform und Platzierung
> freigegeben (48 × 54 mm, Display steckt auf der Platine, Akku dahinter mit Kabel durch einen
> Schlitz zur Charger-Buchse). Leiterbahnen und Beschriftung fertig, DRC ohne Fehler; Bestelldaten in
> `hardware/taschenpixel-platine/fertigung/`, noch nicht bestellt.** Am Gerät
> ändert sich nichts, bis die neue Platine gelötet ist. Details: README im Platinen-Ordner.

KiCad-Projekt: `hardware/taschenpixel-platine/taschenpixel-platine.kicad_pro`, PDF:
`hardware/taschenpixel-platine/taschenpixel-platine-schaltplan.pdf`. Bauteiltabelle, Abgleich mit dem
Lötplan oben und offene Punkte: `hardware/taschenpixel-platine/README.md`.

Die Verbindungen sind dieselben wie im „Lötplan Platine“ (Stand 2026-11-18/20). Statt Kabel und
Brücken gibt es Netze:

| Netz | Verbindet | Heute auf der Lochrasterplatine |
|---|---|---|
| AKKU | Charger BAT, Schalter Mitte, Messpunkt TP1 | rotes Kabel Charger → Schalter |
| AKKU_EIN | Schalter EIN-Bein, Diode Anode, R1 | P10 oben |
| +5V | Diode Kathode (Ring), 5V-Pin, Elko + (unbestückt), TP2 | P10 unten + rote Brücke |
| AKKU_MESS | R1, R2, 100 nF, GPIO 0 | P11 oben + weiße Brücke |
| +3V3 | 3V3-Pin, Display VCC, Pull-ups R3–R5, TP3 | P3 oben |
| GND | alles Masse, TP4 | P2 oben, P11 unten |
| TASTE_A/B/C | GPIO 3/4/5, Taster, Pull-up | Kabel zu den Tastern |
| SDA / SCL | GPIO 6 / GPIO 7, Display | Kabel zum Display |
| BUZZER / BUZZER_R | GPIO 10 → 100 Ω → Buzzer + | 100 Ω im Kabel |

Neu gegenüber heute: externe 10-kΩ-Pull-ups R3–R5 (Taster nach 3V3), Platz für den Elko C2
(220 µF, unbestückt), Messpunkte TP1 BAT (vor dem Schalter, misst auch bei AUS), TP2 5V,
TP3 3V3, TP4 GND, 4 Löcher für M2-Schrauben. Der Akku bleibt in der JST-Buchse des Chargers.
Display-Stecker J1: **VCC, GND, SCL, SDA** (Pin 1 = VCC an 3V3), wie der Aufdruck auf dem
Display (geprüft 2026-12-04).
