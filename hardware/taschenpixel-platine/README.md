# Taschenpixel-Platine (Schritt 32, Variante A)

Trägerplatine für die fertigen Module: ESP32-C3 SuperMini und Adafruit Micro-Lipo Charger
USB-C (4410). Alle anderen Teile haben Beinchen (THT). Die Platine ist der feste Kern, die
Gehäuse (Kuhkopf, Affe, …) werden an sie angepasst.

**Stand 2026-12-05: Schaltplan fertig (ERC 0 Fehler / 0 Warnungen), Platzierung, Leiterbahnen
(Freerouting) und Beschriftung fertig, DRC 0 Fehler / 0 Warnungen (Platine = Schaltplan).
Fertigungsdaten + Bestellhilfe in `fertigung/`. Noch nicht gefertigt und gelötet – also
ungetestet.**

## Dateien

| Datei | Inhalt |
|---|---|
| `taschenpixel-platine.kicad_pro` | KiCad-10-Projekt (öffnen in KiCad) |
| `taschenpixel-platine.kicad_sch` | Schaltplan (eine Seite, A4) |
| `taschenpixel-platine-schaltplan.pdf` | Schaltplan als PDF zum Ansehen |
| `stueckliste.csv` | Stückliste aus KiCad (Referenz, Wert, Footprint, Anzahl, unbestückt) |
| `lib/taschenpixel.kicad_sym` | eigene Symbole: `ESP32-C3_SuperMini`, `Adafruit_MicroLipo_USB-C` |
| `lib/taschenpixel.pretty/` | eigene Footprints: SuperMini, Charger 4410 |
| `lib/3d/*.wrl`, `lib/make_3d_models.py` | einfache Klötzchen-3D-Modelle für die eigenen Footprints (Skript erzeugt sie neu) |
| `vorschau/platzierung-*.png` | 3D-Ansichten der Platzierung (mit/ohne Display, von der Seite, von hinten) |
| `vorschau/3d-probe-*.png` | ältere grobe Probe-Anordnung (60 × 52 mm), überholt |
| `sym-lib-table`, `fp-lib-table` | binden die eigenen Bibliotheken ins Projekt ein |
| `taschenpixel-platine.kicad_pcb` | Platine: Umriss, Bauteile, Leiterbahnen, GND-Flächen |
| `lib/platzierung.py` | setzt Umriss und Positionen (alle Maße an einer Stelle); mit KiCads Python ausführen |
| `lib/leiterbahnen.py` | bereitet das Verlegen mit Freerouting vor und gießt danach die GND-Flächen (Ablauf unter „Leiterbahnen“) |
| `lib/beschriftung.py` | Bestückungsdruck: Werte und Aufgaben statt Referenzen, Rückseite mit Name/Version |
| `fertigung/taschenpixel-platine-jlcpcb.zip`, `fertigung/gerber/` | Gerber + Bohrdaten für JLCPCB |
| `fertigung/BESTELLEN.md` | Bestellhilfe: Einstellungen bei JLCPCB Schritt für Schritt |
| `vorschau/platine-vorne-unbestueckt.png`, `-hinten-` | so sieht die leere Platine aus (Beschriftung) |
| `vorschau/leiterbahnen-vorne.png`, `-hinten.png` | Kupfer Oberseite (rot) und Unterseite (blau, gespiegelt = von hinten gesehen) |

## Bauteile

| Ref. | Wert | Footprint | Netze | Bemerkung |
|---|---|---|---|---|
| U1 | ESP32-C3 SuperMini | `taschenpixel:ESP32-C3_SuperMini_THT` (2 × 8, 2,54 mm, Reihen 15,24 mm auseinander) | siehe Pinbelegung unten | Modul mit eingelöteten Stiftleisten direkt in die Platine löten |
| U2 | Adafruit Micro-Lipo USB-C (4410) | `taschenpixel:Adafruit_MicroLipo_USB-C_4410` (5 Lötpunkte, 2,54 mm) | 5 = BAT → AKKU, 4 = GND; 5V, D−, D+ frei | über 5-polige Stiftleiste aufgelötet; Lötbrücke „500mA“ offen lassen |
| SW4 | C&K OS102011MA1QN1 (Ein/Aus, abgewinkelt) | `Button_Switch_THT:SW_Slide_SPDT_Angled_CK_OS102011MA1Q` (3 Beine, 2 mm, + 2 Haltebeine) | 2 (Mitte) = AKKU, 3 = AKKU_EIN, 1 frei | Hebel zeigt seitlich aus der Platine (2026-12-04). Ersetzt den SS12D00G3 vom Steckbrett |
| D1 | 1N5817 | `Diode_THT:D_DO-41_SOD81_P10.16mm_Horizontal` | A = AKKU_EIN, K = +5V | **Ring (Kathode) zur 5V-Seite** |
| R1, R2 | 220 kΩ | `R_Axial_DIN0207_…_P7.62mm_Horizontal` | R1: AKKU_EIN – AKKU_MESS, R2: AKKU_MESS – GND | Teiler 1:2 für GPIO 0 |
| C1 | 100 nF | `C_Disc_D3.8mm_W2.6mm_P2.50mm` | AKKU_MESS – GND | Keramik, Aufdruck „104“ |
| C2 | 220 µF 10 V | `CP_Radial_D6.3mm_P2.50mm` | +5V – GND | **unbestückt (DNP)**, nur bei WLAN-Brownout einlöten |
| R3, R4, R5 | 10 kΩ | `R_Axial_DIN0207_…_P7.62mm_Horizontal` | +3V3 – TASTE_A/B/C | **neu:** externe Pull-ups |
| SW1, SW2, SW3 | Taster 6 × 6 × **17 mm** | `Button_Switch_THT:SW_PUSH_6mm_H13mm` (gleiche Beinchen) | TASTE_A/B/C – GND | A links, B Mitte, C rechts; 17 mm hoch (2026-12-04) |
| R6 | 100 Ω | `R_Axial_DIN0207_…_P7.62mm_Horizontal` | BUZZER – BUZZER_R | bisher im Kabel, jetzt auf der Platine |
| BZ1 | Piezo passiv 12 mm | `Buzzer_Beeper:Buzzer_12x9.5RM7.6` | + = BUZZER_R, − = GND | Beinabstand 7,6 mm (gemessen 2026-12-04) |
| J1 | Display SH1106 I2C | `PinSocket_1x04_P2.54mm_Vertical` (Buchsenleiste 8,5 mm, Display steckt direkt drauf) | 1 +3V3 (VCC), 2 GND, 3 SCL, 4 SDA | Reihenfolge wie Aufdruck am Display (geprüft 2026-12-04) |
| TP1–TP4 | BAT, 5V, 3V3, GND | `TestPoint_THTPad_D2.0mm_Drill1.0mm` | AKKU, +5V, +3V3, GND | **neu:** Messpunkte; TP1 sitzt vor dem Schalter (misst den Akku auch bei AUS, z. B. beim Laden) |
| H1–H4 | M2 | `MountingHole_2.2mm_M2` | – | **neu:** Befestigungslöcher, Gehäuse bekommen Dome |

Pinbelegung U1 (wie `include/pins.h`): GPIO 6 = SDA, GPIO 7 = SCL, GPIO 3/4/5 = Taster A/B/C,
GPIO 10 = Buzzer, GPIO 0 = AKKU_MESS, 5V-Pin = +5V (hinter D1), 3V3-Pin versorgt Display und
Pull-ups. Frei (No-Connect): GPIO 1 (Reserve), GPIO 2/8/9 (Strapping), GPIO 20/21 (UART).

## Abgleich mit docs/verdrahtung.md (Lötplan Stand 2026-11-18/20)

| Verbindung heute (Lochraster + Kabel) | Schaltplan | ✓ |
|---|---|---|
| Charger BAT → Schalter Mitte | U2/5 → SW4/2 (Netz AKKU) | ✓ |
| Charger GND → P2 oben (GND) | U2/4 → GND | ✓ |
| Charger 5V bleibt frei | U2/1 No-Connect | ✓ |
| Schalter EIN-Bein → P10 oben (BAT geschaltet) | SW4/3 → AKKU_EIN | ✓ |
| Diode P10 oben → P10 unten, Ring unten, rote Brücke → 5V-Pin | D1 A = AKKU_EIN, K = +5V = U1/9 | ✓ |
| R1 220 kΩ P10 oben → P11 oben | R1: AKKU_EIN → AKKU_MESS | ✓ |
| R2 220 kΩ und C 100 nF P11 oben → P11 unten (GND) | R2, C1: AKKU_MESS → GND | ✓ |
| weiße Brücke P11 oben → P8 oben (GPIO 0) | AKKU_MESS = U1/16 (GPIO 0) | ✓ |
| schwarze Brücke P11 unten → P2 oben (GND) | ein gemeinsames GND-Netz | ✓ |
| Display VCC ← P3 oben (3V3), GND ← P2 oben | J1/1 = +3V3, J1/2 = GND | ✓ |
| Display SDA ← GPIO 6, SCL ← GPIO 7 | J1/4 = U1/2 (GPIO 6), J1/3 = U1/3 (GPIO 7) | ✓ |
| Taster A/B/C ← GPIO 3/4/5, andere Seite GND | SW1/SW2/SW3 → U1/13, U1/12, U1/1; Gegenseite GND | ✓ |
| GPIO 10 → 100 Ω (im Kabel) → Buzzer +, Buzzer − → GND | U1/6 → R6 → BZ1/1, BZ1/2 → GND | ✓ |
| Elko 220 µF (Schritt 29, nicht eingebaut) zwischen 5V hinter der Diode und GND | C2 +5V/GND, DNP | ✓ |
| – | **neu:** R3–R5 Pull-ups, TP1–TP4, H1–H4 | neu |

Keine Abweichung in den Verbindungen. Neu sind nur die Teile aus der Vorgabe (Pull-ups,
Elko-Platz, Messpunkte, Löcher).

## Offene Punkte vor dem Layout

1. ✅ **Display-Pinfolge** geklärt (Aufdruck am Display, 2026-12-04):
   **VCC, GND, SCL, SDA**. J1 ist so angeschlossen. Beim Layout darauf achten, dass Pin 1 von J1
   zum VCC-Stift des Displays zeigt.
2. ✅ **SuperMini-Umriss** (2026-12-04): Die Platine ragt **2,5 mm** über die Stifte
   (ab Mitte der ersten Stiftreihe auf der USB-Seite gerechnet). Footprint und 3D-Modell sind
   angepasst: Umriss 18 × 22,52 mm von y −2,5 bis +20,02 mm (Pin 1 = 0); auf der anderen Seite
   bleiben damit ca. 2,2 mm. Die USB-C-Buchse steht ca. 1 mm weiter vor.
3. ✅ **Buzzer-Beinabstand** (2026-12-04): **7,6 mm**, passt zum Footprint
   `Buzzer_12x9.5RM7.6`.
4. ✅ **Schiebeschalter:** jetzt der abgewinkelte C&K OS102011MA1QN1 mit KiCads fertigem
   Footprint (Bohrungen 0,9 mm für die Beinchen, 1,5 mm für die Haltebeine).
5. **Charger-Befestigung:** siehe „Entscheidungen“ unten.
6. **Firmware (später):** Mit externen Pull-ups kann die IDF-Option
   `ESP_SLEEP_GPIO_ENABLE_INTERNAL_RESISTORS` aus. Muss nicht, schadet aber auch nicht.

## Platinenform und Platzierung (2026-12-04, freigegeben)

Koordinaten wie im Gehäuse: Platinenmitte = 0, x nach rechts, y nach oben, Ansicht von vorne.

- **Platine 48 × 54 mm** (x −24 … 24, y −28,5 … 25,5), Ecken R 3, 2 Lagen.
- **4 Löcher M2** bei x ±21,5 / y +23 und −25,5 (Lochabstand 43 × 48,5 mm).
- **Display als „Deck“:** steckt mit seinen Stiften in der Buchsenleiste J1 (oben Mitte, Pin 1 =
  VCC links). Die Stiftreihe liegt 1,4 mm unter der oberen Display-Kante (gemessen), also
  Display-Mitte bei y 6,9; das Display überdeckt x −18 … 18, y −10,1 … 23,9.
  Darunter liegen SuperMini, Buzzer und ein Teil des Chargers.
- **SuperMini** links oben, USB-C zeigt nach **links** über den Rand (zum Flashen).
- **Charger** rechts Mitte, USB-C zeigt nach **rechts** über den Rand (zum Laden). Seine
  JST-Buchse zeigt zur Platinenmitte; dort bleibt Platz für den Akku-Stecker.
- **Taster A/B/C** unten bei x −14 / 0 / 14, y −21 (wie am Kuhkopf), Pull-ups direkt darunter.
- **Ein/Aus-Schalter** abgewinkelt am linken Rand bei y −15: Der Hebel ragt 4 mm über die
  Platinenkante (bis x −27,9) und wird seitlich durch einen Schlitz im Gehäuse bedient.
- **Akku-Teil** links unten: Diode, Teiler, 100 nF. Elko C2 unten Mitte.
- **Buzzer** rechts oben unter dem Display, R6 (100 Ω) zwischen SuperMini und Buzzer,
  Messpunkte TP1–TP4 (BAT, 5V, 3V3, GND) am rechten Rand neben dem Display.

Höhen ab Platinenoberseite:

| Teil | Höhe |
|---|---|
| SuperMini (auf seiner Stiftleiste, mit USB-C) | 6,7 mm |
| Charger (auf 5er-Stiftleiste, JST) | ca. 7,3 mm |
| Buzzer | 9,5 mm |
| Elko C2 (stehend, außerhalb des Displays) | ca. 11 mm |
| Display: Buchsenleiste 8,5 + Stift-Plastik 2,5 → Display-Platine | 11,0 … 12,6 mm |
| Display-Glas vorne | 14,5 mm |
| Ein/Aus-Schalter (liegend) | ca. 3,5 mm |
| Taster 6 × 6 × 17 mm | 17 mm → 2,5 mm über dem Glas; bei 2 mm Frontwand stehen sie 0,5 mm vor |

- **Akku hinter der Platine** (2026-12-04). Stecker und Kabel kommen durch den
  **Kabelschlitz** 7 × 5 mm (x −7,5 … −0,5, y −8,5 … −3,5) nach vorne und stecken direkt in der
  JST-Buchse des Chargers, die zum Schlitz zeigt. Der Schlitz liegt unter dem Display: Zum
  Ein- und Ausstecken des Akkus das Display abziehen.

Rückseite (Bild `vorschau/platzierung-hinten.png`): nur Lötstellen und Beinchen (Beinchen nach
dem Löten auf ca. 1,5 mm kürzen). Der Akku darf die Lötstellen nicht berühren: dazwischen
doppelseitiges Schaumklebeband (ca. 1 mm) oder Kapton-Band, besser eine Mulde in der Rückschale.

Tiefe von vorne nach hinten:

| Lage | mm |
|---|---|
| Display-Glas bis Platinenoberseite | 14,5 |
| Platine | 1,6 |
| Beinchen + Schaumband | 2,5 |
| Akku LP502030 | 5,0 |
| **innen zusammen** | **ca. 23,6** |
| mit 2-mm-Wänden vorne und hinten | **ca. 28** |

Das Gehäuse wird damit ca. 28 mm tief (Kuhkopf heute 22 mm).

### Entscheidungen

1. ✅ **Akku:** hinter der Platine (2026-12-04), Kabel durch den Schlitz, siehe oben.
2. ✅ **Taster-Höhe:** 6 × 6 × 17 mm (2026-12-04). Footprint bleibt, das 3D-Modell ist
   für die Ansicht gestreckt. Ob sie 0,5 mm oder mehr vorstehen, legt später die Frontwand fest.
3. ✅ **Ein/Aus-Schalter:** abgewinkelt, seitlich am linken Rand (2026-12-04). Welche
   Hebelstellung EIN ist, beim Löten mit dem Messgerät prüfen und auf die Platine drucken.
4. ✅ **Display-Lage:** Stiftreihe 1,4 mm unter der oberen Kante (gemessen 2026-12-04).
5. **Charger-Halt:** Er hängt nur an der 5er-Stiftleiste. Die andere Seite liegt frei auf (bei
   Bedarf ein Tropfen Heißkleber oder ein 2,5-mm-Abstandshalter im Eckloch).

## Leiterbahnen (2026-12-04)

Verlegt mit **Freerouting 2.6.0** (aus der KiCad-Erweiterung, `~/Documents/KiCad/10.0/3rdparty/
plugins/app_freerouting_kicad-plugin/jar/`), das Java 25 braucht und deshalb im Docker-Container
`eclipse-temurin:25-jre` läuft. Alle Bahnen gerade oder im 45°-Winkel. Neu erzeugen, z. B. nach
einer Änderung an der Platzierung:

`$KICAD_PY` = ein Python, das KiCads `pcbnew` laden kann (z. B. KiCads eigenes Python oder ein
venv mit `--system-site-packages` davon).

1. `$KICAD_PY lib/platzierung.py taschenpixel-platine.kicad_pcb`
2. `$KICAD_PY lib/leiterbahnen.py vorbereiten taschenpixel-platine.kicad_pcb`
   (alte Bahnen und Flächen weg, Sperrflächen um Schraubenlöcher und Kabelschlitz)
3. Freerouting ohne GND: KiCAD-MCP-Server `reload_board`, dann `autoroute` mit
   `excludeNets: ["/GND"]` und dem Jar oben. **Vorher `reload_board`**, sonst nimmt der Server
   einen alten Stand der Platine aus seinem Speicher.
4. `$KICAD_PY lib/leiterbahnen.py flaechen taschenpixel-platine.kicad_pcb`
5. DRC: `kicad-cli pcb drc --schematic-parity taschenpixel-platine.kicad_pcb`

| Netzklasse | Netze | Bahnbreite |
|---|---|---|
| Versorgung | AKKU, AKKU_EIN, +5V (GND als Fläche) | 0,5 mm (bis ca. 1 A) |
| 3V3 | +3V3 | 0,4 mm |
| Default | Signale (SDA, SCL, Taster, Buzzer, Akku-Messung) | 0,3 mm |

- Abstand Kupfer–Kupfer 0,2 mm, Kupfer–Kante/Schlitz 0,5 mm, 2 mm um die Schraubenlöcher
  frei (Schraubenkopf). Durchkontaktierungen 0,6 mm / Bohrung 0,3 mm (JLCPCB-Standard).
  Freerouting hält zum Schlitz nur den normalen Kupferabstand ein, deshalb die Sperrfläche.
- **GND** ist eine Kupferfläche auf beiden Seiten (Abstand 0,3 mm, Lötpads mit Wärmestegen,
  damit sie sich mit dem Lötkolben gut löten lassen). Wo zwei Bahnen zu eng beieinander liegen,
  lässt KiCad die Fläche weg (weiße Felder im Bild) – das ist nur optisch.
- Ergebnis: 3 Durchkontaktierungen, alle Bahnen 0°/45°/90°. DRC (alle Schweregrade): 0 Fehler,
  0 Warnungen, 0 offene Verbindungen, Platine stimmt mit dem Schaltplan überein.
- Regel „mindestens 1 Wärmesteg“ statt 2 (Projekt-Einstellung), falls ein Pad nur einen Steg
  bekommt.
- Bahnen laufen auch unter SuperMini, Charger und Buzzer durch. Das ist in Ordnung: Die Module
  sitzen 2,5 mm hoch auf ihren Stiftleisten, und der Lötstopplack isoliert.

## Beschriftung und Fertigung (2026-12-04)

`lib/beschriftung.py` (nach `leiterbahnen.py flaechen`): Referenzen ausgeblendet, stattdessen
Werte auf den Bauteilen (220k, 10k, 100Ω, 100n, 220µF, 1N5817), Pin-Namen an der Display-Buchse
(VCC GND SCL SDA), Messpunkte BAT/5V/3V3/GND, Taster A/B/C, „Ein/Aus“, „USB“ an beiden Buchsen,
„Akku“ am Kabelschlitz. Rückseite: „Taschenpixel v0.1 2026-12“ und `JLCJLCJLCJLC` (dort
druckt JLCPCB seine Auftragsnummer). Die Modul-Umrisse von SuperMini/Charger stehen nur in der
Fertigungsansicht, weil die USB-Buchsen über die Kante ragen.

Fertigungsdaten neu erzeugen (im Ordner `hardware/taschenpixel-platine/`):

```
K=/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli
rm -rf fertigung/gerber && mkdir -p fertigung/gerber
$K pcb export gerbers -o fertigung/gerber/ -l F.Cu,B.Cu,F.Mask,B.Mask,F.Silkscreen,B.Silkscreen,Edge.Cuts --no-x2 --subtract-soldermask --check-zones taschenpixel-platine.kicad_pcb
$K pcb export drill -o fertigung/gerber/ --format excellon --drill-origin absolute --excellon-zeros-format decimal -u mm --excellon-oval-format alternate --excellon-separate-th --generate-map --map-format gerberx2 taschenpixel-platine.kicad_pcb
(cd fertigung/gerber && rm -f ../taschenpixel-platine-jlcpcb.zip && zip -q ../taschenpixel-platine-jlcpcb.zip *)
```

Schaltplan-PDF: `$K sch export pdf -o taschenpixel-platine-schaltplan.pdf taschenpixel-platine.kicad_sch`.
Vorschaubilder der leeren Platine: eine Kopie der Platine ohne 3D-Modelle (`fp.Models().clear()` per
pcbnew) mit `$K pcb render --side top|bottom -w 1568 -h 1568 --quality high` rendern.

Bohrungen: 69 durchkontaktiert (0,3 Vias; 0,8 Widerstände/Kondensatoren; 0,9 Schalter; 1,0
Stiftleisten/Buzzer/Messpunkte; 1,1 Taster/Diode; 1,5 Haltebeine Schalter), 4 ohne Kupfer
(2,2 mm, M2).

## Charger 4410 – Maße (aus Adafruits Platinendatei)

Quelle: `Adafruit USB C microlipo charger.brd` im Repo adafruit/Adafruit-MicroLipo-PCB.
- Platine 22,86 × 19,05 mm (0,9" × 0,75"), Ecken R 2,54. Produktseite: 24,0 × 19,0 × 7,2 mm
  mit Buchsen.
- 5 Lötpunkte in einer Reihe, Raster 2,54 mm, Bohrung 1,0 mm, Pad Ø 1,78 mm, Mitte 2,54 mm von
  der Längskante. Reihenfolge: **5V, D−, D+, GND, BAT**. Erster Punkt 6,35 mm von der USB-Seite.
- USB-C an der kurzen Seite links (steht ca. 1,1 mm über), JST-PH an der kurzen Seite rechts.
- 4 Ecklöcher Ø 2,5 mm (durchkontaktiert), je 2,54 mm von den Kanten.
- Lötbrücke „500mA“ (Ladestrom); offen = 100 mA.
