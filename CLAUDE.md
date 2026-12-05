# Taschenpixel

Taschenpixel: ein selbstgebautes Pixel-Haustier auf einem ESP32-C3 SuperMini mit 1,3"-OLED,
drei Tastern und Piezo-Buzzer, für Kinder ab etwa 7 Jahren (Lesen und Rechnen spielen mit).
Die Figur ist wählbar (Muhli die Kuh, Affi der Affe, siehe `figuren/README.md`).
Wer baut, muss kein Elektroniker sein: Jeder Hardware-Schritt braucht eine genaue Anleitung
(siehe „Regeln für Hardware-Schritte“).

Private Notizen (eigenes Gerät, Messwerte, Projektverlauf) gehören in `CLAUDE.local.md`
(steht in `.gitignore`), nicht hierher.

## Arbeitsweise

- In kleinen Schritten vorgehen, nach jedem Schritt auf das OK warten.
- Sprache: Deutsch (Doku, Kommentare, Ausgaben auf dem Display).
- `docs/spieldesign.md` ist die Referenz für Spielregeln und Figuren.
- Jede Verdrahtung zusätzlich in `docs/verdrahtung.md` festhalten.
- Einkäufe in `docs/einkaufsliste.md` pflegen.
- Lizenz: MIT (`LICENSE`), für Code, Inhalte und Platine.

### Stand

Fertig und auf dem Gerät getestet: Grundspiel (Pflege, Uhr und Ruhezeiten, Entwicklung in
5 Stufen mit 4 Varianten, tägliches Ritual), Eltern-Menü, Spielhalle mit 8 Minispielen,
Lesen (Text-Engine, Wunsch-Sprechblasen, „Was passt?“ Stufe 1–3, Lese-Abenteuer), Laden,
Energie, Akkubetrieb mit Akku-Anzeige, WLAN mit NTP-Uhr, Webseite im Heimnetz, Update übers
WLAN (OTA). Eigene Trägerplatine in `hardware/taschenpixel-platine/` (bestellfertig, noch nicht
gefertigt und gelötet). Figuren: Muhli (Standard), Affi (Platzhalterbilder, nur gebaut).

Gestrichen: Album und Accessoires im Laden – nicht mehr vorschlagen.

Die Abschnitte unten beschreiben die einzelnen Teile; „Schritt N“ ist die Reihenfolge, in der
sie entstanden sind.

### Spielteile im Detail

Lesen (Schritt 15): `Screen::Lesen` mit `View::lesen` (Abenteuer, Kapitel, Seite oder
`LESEN_TITEL`/`LESEN_ENDE`, Teil). Umbruch in `display` (`umbrechen`/`aufteilen`, Lese-Schrift
`helvR10`, 4 Zeilen à 16 px; mit Bild 100 px breit). `app` fragt `display::leseTeile()`,
um zu blättern; Verlauf (48 Seiten) für „zurück“. Display-Timeout beim Lesen 5 min.

Wünsche (Schritt 16): Bei einem Ruf mit 1/`WUNSCH_JEDER_N_TE_RUF` Chance ein Wunsch, der zur
Stimmung passt (`app::wunschPasst`: hungrig→hunger, traurig→laune/snack, müde, schmutzig,
krank). Sprechblasen-Symbol links neben der Figur; B auf dem Hauptbildschirm öffnet sie
(vor dem Menü). 3 Bilder zufällig auf A/B/C; falsch = durchgestrichen + NEIN, richtig →
Wirkung je Gruppe (Mahlzeit, `game::freude`, Snack, einschlafen, Putzen, Medizin) +
`game::wunschBonus()` (+1 Stern, `punkteLesen`). Wunsch verschwindet, wenn die Not
vorbei ist. Sätze: beim Tasten-Wecken 1 zu `SPRUCH_CHANCE_1_ZU`, nur fröhlich/normal,
6 s oder Taste. Platzhalter-Bilder `BILD_*` aus vorhandenen Symbolen (pad24/scale2).

„Was passt?“ (Schritt 17): Wortliste `content/woerter.md` (`## stufe N`, `- Text = bild`
oder `- Text = bild | falsch1, falsch2`) → `inhalte::Wort` (Generator lässt Zeilen mit
fehlendem Bild weg, Stufen lückenlos ab 1, je ≥ 3 verschiedene Bilder). Bild-Aliase im
Generator (`BILD_ALIAS`): `figur-*` → `FIG_KIND_*` (Display zeigt je nach Stufe `FIG_BABY_*` usw.),
`figur-ei`, `schule`. Figureneigene Wörter/Wünsche/Sätze in `figuren/<id>/content/woerter.md` bzw.
`wuensche.md` (gleiches Format, kommen hinter die gemeinsamen; Muhli: „Kuh“, „Heu“, „Muh!“). Spiel in `spiel_wp` (8 Aufgaben, falsche Bilder aus derselben Stufe,
bevorzugt von Sätzen mit gleichem ersten Wort). `State::lesestufe`/`guteRunden`:
`game::wasPasstRunde` zählt Runden mit ≥ 7 richtig (nicht zwingend hintereinander), nach 3
→ nächste Stufe (bis `inhalte::wortMaxStufe()`), +`punkteLesen`. Eltern-Menü „Lesestufe“
schaltet 1 → 2 → 1 (zählt gute Runden neu). Display-Timeout im Spiel wie beim Lesen 5 min.

Abenteuer (Schritt 18): Menü „Geschichte“ → `Screen::Buch` (Kapitel lesen / Nochmal lesen /
Forscherbuch). Fortschritt im `game::State` (`abenteuerNr`, `kapitelGelesen`, `kapitelFrei`,
`freiTag`, `schaetze`, `wahlGemacht`/`wahlC`). `app::abenteuerPruefen`: einmal pro Tag zur
`uhr::kapitelZeit` (keine Ruhezeit, an Schultagen ab Schulende) ein Kapitel, max. 2 ungelesen
(erster Tag mit Uhr zählt nicht – Kapitel 1 ist von Anfang an frei). Dann Ruf, Sprechblase
„Ich habe ein neues Abenteuer erlebt!“, Buch-Symbol `SYM_BUCH` in der Statusleiste. Nur echte
Abenteuer (`inhalte::echteAbenteuer()`), Test-Kapitel nur über das Eltern-Menü. Am Kapitelende
„Jetzt kommt eine Frage.“ → `Screen::LeseFrage` (Bilder zufällig auf A/B/C). Falsch →
durchgestrichen, „Lies nochmal nach!“, zurück zur letzten Seite (C blättert), danach 1 statt
2 Sterne. Richtig → `Screen::Merksatz` (Sterne + Merksatz mit dem richtigen Frage-Bild),
`game::kapitelGeschafft` (+Laune, Pflege-/Lesepunkte). Letztes Kapitel → `Screen::Schatz`,
`schaetze` Bit 0 = Forscherhut (`ACC_HUT` auf Muhlis Kopf), nächstes Abenteuer.
Nochmal lesen: ohne Sterne/Fortschritt. Lesestelle in `RTC_DATA_ATTR` (`leseGemerkt`,
`verlauf`): nach dem Deep Sleep geht es an derselben Seite/Frage weiter (nicht nach Strom weg).
Entscheidungen werden gespeichert, das Textformat kennt aber noch keine Seiten, die davon
abhängen („Weißt du noch, die Höhle?“) – kommt, wenn eine Geschichte das braucht.

Hüpfer (Schritt 19): `spiel_hu`, eigene Physik mit `dt` aus `millis()` (Sprung aus
`HU_SPRUNG_HOEHE`/`HU_SPRUNG_DAUER`), Hindernisse `HIND_KAKTUS` 8×12 / `HIND_PFUETZE` 16×4,
Abstand 1–2 s Laufzeit, Tempo +3 px/s alle 5 s. Springen per Flanke von
`input::isPressed(B)` in `app::update` (sofort beim Drücken, nicht erst beim Loslassen).
Treffer-Rechteck nur der Körper (`figur::KOERPER_*`). Nach Treffer 1,5 s Schutz (blinkt).
Rekord in Metern; Sterne = Meter / `HU_METER_PRO_STERN` (`spielBeenden` mit `teiler`).
Ende-Bildschirm ignoriert Tasten in der ersten Sekunde (sonst beendet der letzte Sprung-Druck ihn).

Melodie-Memory (Schritt 20): `spiel_mm`, Töne `melodies::MEMORY_FREQ` (C6/E6/G6), Formen
Dreieck/Kreis/Quadrat in `display::knopfForm`. Vorspielen zeitgesteuert aus `phaseStart`
(Ton wird je Runde kürzer bis `MM_TON_MIN_MS`), Tasten per Flanke von `input::isPressed` in
`app::update` (wie Hüpfer, damit auch lange Drücke zählen). Fehler → richtiger Knopf blinkt,
dann Ende. Punkte = geschaffte Runden, Spielhalle zeigt 4 Spiele in 10-px-Zeilen.

Obstregen (Schritt 21): `spiel_or`, A/C *gehalten* (`input::isPressed`) = laufen,
Teile `OBST_APFEL/BIRNE/KIRSCHE/STEIN` (8×8) fallen von oben, Fall- und Abstandstempo
steigen linear über `OR_DAUER_MS`. Fang-Rechteck = Kopf (`figur::FANG_*`). Stein → −1 Obst,
`OR_BENOMMEN_MS` stillstehen (traurig, Sternchen). Sterne = Obst / `OR_OBST_PRO_STERN`.
Spielhalle: 5 Spiele, Liste scrollt (4 Zeilen sichtbar, „n/5“ oben rechts).

Laden (Schritt 22): `game::Ware` (Möhre, Apfel, Kuchen, Lolly, Stand, Wiese, Weltraum,
Unterwasser), Preise in `balance::LADEN_PREISE` (Stand = Sterne pro Ertrag; Name „Hofladen“ und
Stand-Texte „Milch“ in `figur::LADEN`/`STAND*`).
`game::kaufen`: Leckerei → `State::vorrat[]` (max. `LECKEREI_MAX`), Hintergrund →
`hintergruende`-Bit + gleich ausgewählt (schon gekauft: nur auswählen). Essen-Menü zeigt
Mahlzeit, Snack und Leckereien mit Vorrat (`app::essenDa`), je 2 pro Seite.
`game::leckereiEssen`: Möhre/Apfel Hunger +1, Laune +1; Kuchen = Snack + Laune 2.
Ess-Animation zeigt `View::essenArt`. Hintergründe in `display::hintergrund()` nur am Rand
und am Boden (Muhli-Bereich x 36–92 frei, sonst scheint es durch). Menü „Mehr“: Laden,
Hintergrund (B wechselt durch gekaufte), Ton an/aus.

Entwicklung V2 (Schritt 23): `Stufe` Ei, Baby, Kind, Jung, Erwachsen (bei Muhli Heuballen, Baby-Kälbchen,
Kälbchen, Jungkuh, Kuh – Namen in `figur::STUFEN`). Grenzen nach
Alter in `balance.h` (`BABY_BIS_SEK` 1 Tag, `KIND_BIS_SEK` 3 Tage, `JUNG_BIS_SEK`
7 Tage), Wechsel in `game::minute()` (auch im Schlaf, eine Stufe pro Minute). Beim Wechsel zur
Kuh legt `varianteBerechnen()` die Variante fest (meiste Punkte: Lesen → Forscherkuh,
Spiele → Sportkuh, Kuscheln → Kuschelkuh, Snacks → Vielfraß-Kuh; Gleichstand in dieser
Reihenfolge, ohne Punkte Kuschelkuh). Eltern-Menü „Werte setzen“ → Stufe Kuh berechnet sie auch.
Sprites `FIG_JUNG_*`, `FIG_ERW_*` (gleiche Kopf-/Maul-Geometrie wie `FIG_KIND_*`; die Kuh hat Körper
und Euter seitlich), Varianten als Overlay `FIG_VAR_*` + `FIG_VAR_*_MASKE` (erst Maske mit Farbe 0,
dann Bild; Versatz in `sprites::FIG_VARIANTEN`, bei HOP_2/SLEEP 1 px tiefer).
`display::figurZeichnen()` zeichnet Muhli mit Variante, Kuhglocke (ab Kälbchen) und Hut –
überall benutzen, wo Muhli erscheint. Status-Seite zeigt bei der Kuh den Variantennamen.

Rechen-Hüpfer (Schritt 24): `spiel_rh`, Aufgaben aus `game::aufgabeStellen(stufe, zufall)`
(rein, am Mac getestet): 1 Plus bis 10, 2 Plus bis 20, 3 Plus/Minus bis 20, 4 Plus/Minus
bis 100 (2 von 3 Aufgaben mit Zehnerübergang), 5 Einmaleins (2–10 × 1–10), 6 gemischt
(+, −, ×). Nie negativ, keine „+ 0“. Falsche Antworten wie typische Fehler: ±1…3, ab Stufe 4
auch ±10, beim Mal eine Reihe daneben (±a/±b). `State::rechenstufe`, Eltern-Menü
„Rechenstufe“ (1 → … → 6 → 1, kein automatischer Aufstieg). Display-Timeout 5 min. 8 Aufgaben, richtige Zahl hüpft, falsch →
richtige invertiert, gewählte durchgestrichen.

Schnell-Drücker (Schritt 25): `spiel_sd`, 5 Runden, „Warte …“ 1,5–4,5 s zufällig, dann
„JETZT!“ (Bildschirm hell). B per Flanke in `app::update` → `druecken(now)`, Zeit ab
`jetztUm` (die Anzeige kommt bis zu einem Frame = 50 ms später, das ist in der Zeit mit
drin). Zu früh → „Ausgetrickst!“ (Muhli wackelt kichernd), nach 2 s → „Zu langsam!“.
Sterne je Runde < 350 / 500 / 1000 ms → 3 / 2 / 1. Rekord = kleinste Zeit:
`game::spielBeendenBestzeit` (gleiche Wirkung wie `spielBeenden`, gemeinsam in `spielWirkung`).

Flatter-Vogel (Schritt 26): `spiel_fv`, Erklärung vorab (A startet, C zurück). B per Flanke
→ `flattern` (Steiggeschwindigkeit −`FV_FLATTERN`), Schwerkraft `FV_SCHWERKRAFT`. Boden/
Decke halten nur auf. Röhren alle `FV_ABSTAND` px, Lücke `FV_LUECKE_START` → −1 px pro
geschaffter Röhre bis `FV_LUECKE_MIN`. 3 Leben, Treffer → `FV_SCHUTZ_MS` blinken und
durchfliegen. Sprites `VOGEL_1/2` 16×12. Spielhalle hat damit 8 Spiele = alle Plätze in
`State::rekord[8]` (static_assert) – für ein 9. Spiel `rekord` vergrößern (STATE_VERSION!).

„Was passt?“ Stufe 3 (Schritt 27): zusammengesetzte Bilder unter `## bilder` in
`content/woerter.md` (`- id = 32x32: TEIL x,y + TEIL x,y`). `tools/make_content.py` liest dafür
die Bitmaps aus `src/sprites.h` (`sprite_pixel`), legt die Teile per ODER übereinander und
schreibt sie als `sprites::ZB_<ID>` in `inhalte_daten.h`. Teile: `TEIL_KATZE` 16×12,
`TEIL_TISCH` 16×16, `OBST_APFEL`. Sprite-Namen in Großbuchstaben sind überall als Bild-id
erlaubt. Stufe 3 gibt die falschen Bilder fest vor (sonst passen evtl. zwei). Positionen
(auf/unter/neben), Anzahl (1–4 Äpfel), „nicht“. Tisch steht in allen Bildern gleich hoch.

Energie (Schritt 28): `ENERGIE_MIN_PRO_HERZ_SCHLAF` 15, `SPIELE_PRO_ENERGIE` 2 (Zähler
`State::spieleOhneEnergie`). Lolly = `Leckerei::Lolly`/`Ware::Lolly` (8 ★), Vorrat in
`State::lollies` (`vorrat[]` hat nur 3 Plätze → immer `game::vorrat(l)` benutzen). Wirkung:
Energie +`LOLLY_ENERGIE`, sonst wie `snack()`, zählt aber `LOLLY_SNACKS` = 2 Snacks → 2 Lollies
in < 1 h = krank. Erreicht Muhli im Schlaf außerhalb der Ruhezeiten volle Energie, meldet
`game::ausgeschlafen()` das einmal; `app::ausgeschlafenPruefen` weckt sie (nur mit gestellter
Uhr, sonst könnte es Nacht sein), Display an, `JUBEL`. Energie 0 beim Spielstart → Sprechblase
(`View::spruchText`) „Ich bin müde! Mach das Licht aus oder gib mir einen Lolly.“

Hinweis Schriften: Die U8g2-`_tf`-Schriften enthalten nur Latin-1. „“ … – fehlen →
das Build-Skript ersetzt „“ durch »« (deutsche Buch-Typografie), … durch ..., – durch -.

### Regeln für Hardware-Schritte

Jeder Schritt, bei dem verdrahtet wird, enthält:
- Verdrahtungstabelle: Bauteil-Pin → Board-Pin, mit Kabelfarben-Vorschlag
- ASCII-Skizze des Breadboard-Aufbaus
- Checkliste vor dem Einstecken (VCC an **3V3**, nicht 5V; keine Kurzschlüsse; …)
- Woran man erkennt, dass es klappt, und was man prüft, wenn nicht

## Hardware

| Teil | Details |
|---|---|
| Board | ESP32-C3 SuperMini, USB-C, 4 MB Flash, RISC-V, 3,3-V-Logik |
| Display | 1,3" OLED, 128×64, I2C, Controller **SH1106** (nicht SSD1306!), meist Adresse 0x3C |
| Taster | 3 Stück, gegen GND, interne Pull-ups |
| Buzzer | passiver Piezo-Buzzer (braucht PWM-Ton, kein Gleichstrom) |
| Gehäuse | 3D-gedruckt, je Figur eigenes Gehäuse, an die Platine geschraubt (STL + Anleitung in `hardware/gehaeuse/<figur>/`) |
| Strom | LiPo 250 mAh, Lademodul Adafruit Micro-Lipo USB-C (4410), Ein/Aus-Schalter, Diode 1N5817 vor dem 5V-Pin |

### ESP32-C3-Eigenheiten (gegen Datenblatt geprüft)

- **Deep-Sleep-Wakeup per GPIO nur an GPIO 0–5** (die Pins im RTC-Spannungsbereich).
  Taster müssen dort hängen.
- **Strapping-Pins: GPIO 2, 8, 9.** Ihr Pegel beim Einschalten entscheidet den
  Boot-Modus. GPIO 9 = BOOT-Taste (LOW beim Start → Download-Modus),
  GPIO 8 = blaue Onboard-LED (muss beim Start HIGH sein). Nicht für Taster nutzen.
- **GPIO 18/19 = USB D−/D+.** Tabu, sonst geht Flashen/Serial nicht mehr.
  (Beim SuperMini ohnehin nicht herausgeführt.)
- GPIO 12–17 hängen intern am Flash-Chip, nicht herausgeführt.
- **ADC:** ADC1 an GPIO 0–4 ist nutzbar. ADC2 (GPIO 5) liefert beim C3 laut
  Errata unzuverlässige Werte → nicht verwenden. Messbereich mit 11/12 dB Dämpfung
  bis ca. 2,5 V → Akku (max. 4,2 V) braucht einen Spannungsteiler 1:2.
- GPIO 4–7 sind auch JTAG-Pins; da wir über USB debuggen, frei verwendbar.
- GPIO 20/21 = UART0 RX/TX. Der Boot-ROM gibt beim Start Text auf GPIO 21 aus →
  frei lassen bzw. nur für unkritische Dinge nutzen.
- Serial läuft über den eingebauten USB-Controller (kein CH340 o. ä.), daher die
  Build-Flags `ARDUINO_USB_MODE=1` und `ARDUINO_USB_CDC_ON_BOOT=1`.
  **Achtung:** Steckt USB, aber niemand liest die Ausgaben, blockiert jedes `Serial.print`
  bis zu 2 s (20 × 100 ms Timeout) → Tasten reagieren nicht. Deshalb in `setup()`
  `Serial.setTxTimeoutMs(0)` (gefunden 2026-11-14 bei Zeitraffer ×60).
- Max. ca. 40 mA pro GPIO, Logikpegel 3,3 V. **Nie 5 V auf einen GPIO.**

### Pinbelegung (verbindlich, im Code in `include/pins.h`)

Physische Lage auf dem SuperMini (USB-Buchse oben, Bauteilseite zu dir;
**immer mit der Beschriftung auf dem eigenen Board abgleichen**):

```
            ┌──[USB-C]──┐
  GPIO 5  ──┤ 5      5V ├── 5V
  GPIO 6  ──┤ 6     GND ├── GND
  GPIO 7  ──┤ 7     3V3 ├── 3V3
  GPIO 8  ──┤ 8       4 ├── GPIO 4
  GPIO 9  ──┤ 9       3 ├── GPIO 3
  GPIO 10 ──┤ 10      2 ├── GPIO 2
  GPIO 20 ──┤ 20      1 ├── GPIO 1
  GPIO 21 ──┤ 21      0 ├── GPIO 0
            └───────────┘
```

| GPIO | Funktion | Begründung |
|---|---|---|
| 6 | I2C SDA (Display) | Kein Strapping-, USB- oder Weck-Pin. Die weckfähigen Pins 0–5 bleiben für Taster/ADC frei. |
| 7 | I2C SCL (Display) | wie GPIO 6; liegt direkt daneben → kurze, ordentliche Leitungen. |
| 3 | Taster A (links) | weckfähig (0–5), kein Strapping-Pin |
| 4 | Taster B (Mitte/OK) | weckfähig, kein Strapping-Pin |
| 5 | Taster C (rechts) | weckfähig; als ADC2-Pin für Messungen ohnehin unbrauchbar → ideal für einen Taster |
| 10 | Buzzer (PWM) | normaler GPIO ohne Sonderfunktion; Weck-Pins werden nicht verbraucht |
| 0 | Akkuspannung (ADC1_CH0), reserviert | ADC1 nötig (GPIO 0–4); kein Strapping-Pin |
| 1 | Reserve | weckfähig + ADC1 → z. B. ein 4. Taster |
| 2 | frei lassen | Strapping-Pin (muss beim Booten HIGH sein) |
| 8 | Onboard-LED (blau, LOW = an) | Strapping-Pin, nur als Status-LED |
| 9 | BOOT-Taste | Strapping-Pin |
| 20, 21 | frei | UART0, Boot-Meldungen auf 21 |

Stromversorgung von Peripherie: **immer 3V3**, nie 5V (5V ist direkt die
USB-Spannung bzw. später der Lademodul-Ausgang).

## Software

- PlatformIO, Arduino-Framework, Env `supermini` (`platformio.ini`).
  PlatformIO Core z. B. per `uv tool install platformio` oder `pipx install platformio`.
- Plattform: **pioarduino** 55.03.312 (Arduino-Core 3.3.12, ESP-IDF 5.5.5), nicht die
  offizielle `espressif32` – deren RISC-V-Toolchain ist nur x86 und läuft auf dem
  Apple-Silicon-Mac nicht („Bad CPU type“). Daher gelten die APIs von Arduino-Core **3.x**
  (z. B. `ledcAttach()` statt `ledcSetup()/ledcAttachPin()`).
- **Partitionen:** `min_spiffs.csv` (seit Schritt 29): 2 × 1,875 MB für die Firmware (OTA),
  NVS unverändert bei 0x9000 (Spielstand bleibt). Mit WLAN ist die Firmware ca. 1,16 MB groß.
- Display: U8g2 mit SH1106-Konstruktor
  (`U8G2_SH1106_128X64_NONAME_F_HW_I2C`), Pins aus `pins.h` per `Wire.begin(SDA, SCL)`.
- Befehle:
  - Kompilieren: `pio run`
  - Flashen: `pio run -t upload`
  - Serial Monitor: `pio device monitor`
- Findet pio das Board nicht, nimmt es am Mac den Bluetooth-Port
  (`/dev/cu.Bluetooth-Incoming-Port`, „No serial data received“). `upload_port` mit `*` löst pio
  nicht auf → Port per `--upload-port /dev/cu.usbmodem…` übergeben, wenn das Board wach ist.
- Board erscheint am Mac als `/dev/cu.usbmodem*` (USB-ID 303A:1001 „USB JTAG/serial debug unit“).
- Eigene Einstellungen (nicht im Repo): `include/wlan_geheim.h` (WLAN, Webseiten-Passwort) und
  `include/persoenlich.h` (Name des Kindes), Vorlagen `*.beispiel.h`.

### Update übers WLAN (ab Firmware 0.30)

Gerät im Eltern-Menü auf „WLAN an“ stellen, dann entweder auf `http://<figur>.local` (Muhli:
`http://muhli.local`) unten
„Firmware-Update“ (Datei `.pio/build/supermini/firmware.bin`) oder
`TASCHENPIXEL_PASSWORT='…' pio run -e ota -t upload`. Die Partitionstabelle ändert sich nur per USB.

### Webseite gestalten

Richtung „Stall im Morgenlicht“ (interface-design, 2026-11-19): Tokens nach dem Hof benannt
(`--hafermilch` Grund, `--stroh` Karten, `--fleck` Schrift, `--heu` Akzent/Sterne, `--euter`
Herzen, `--weide` gut, `--achtung`), Tiefe nur über 1-px-Ringe (`--kante`), Radius 8/14/20,
Abstände in 4er-Schritten, Überschriften `ui-rounded`, Zahlen `tabular-nums`. Blickfang: das
Live-Display; Signaturen: Pixel-Herzen, Stufen-Pfad mit Countdown, Varianten-Waage,
Melk-Serie als 7 Flaschen. Keine externen Schriften/Skripte (offline im Heimnetz).

### Upload klappt nicht? (BOOT-Taster-Trick)

1. BOOT-Taste (beschriftet „B“ oder „BOOT“) gedrückt halten.
2. Kurz RESET („R“/„RST“) drücken und loslassen.
3. BOOT loslassen → Board ist im Download-Modus, Upload erneut starten.
4. Nach dem Upload einmal RESET drücken, damit das neue Programm startet.

Auch nötig, wenn ein Programm nach dem Start sofort in den Deep Sleep geht – dann
verschwindet der USB-Port und der Upload findet das Board nicht.

### Flashen mit Deep Sleep (ab Schritt 6)

Im Deep Sleep ist USB aus → kein Port, kein Upload, kein Serial Monitor.
- **Vor dem Flashen eine Taste drücken** (A/B/C): Das Board ist dann 30 s wach.
  In dieser Zeit `pio run -t upload` starten. Danach läuft es wieder 30 s (Kaltstart).
- Klappt das nicht: BOOT-Taster-Trick (oben).
- Ohne jemanden am Gerät: auf das nächste Timer-Wecken warten (alle 15 min, nur ~0,5 s wach) –
  dafür reicht `pio` nicht, nur esptool direkt mit Port-Polling.
  **Dabei nie `firmware.factory.bin` ab 0x0 schreiben** – das überschreibt die
  NVS-Partition (0x9000) und löscht den Spielstand. Stattdessen die einzelnen Images
  an ihre Adressen schreiben (wie `pio run -t upload`).
- Serial-Ausgaben direkt nach dem Wecken gehen meist verloren, weil sich USB erst
  neu verbinden muss.

### Code-Struktur

Module getrennt halten (je `.h`/`.cpp` in `src/`). Datenfluss:
`input` → `app` (entscheidet) → `game_state` / `sound`; `display` zeichnet nur `app::View`.

| Modul | Aufgabe |
|---|---|
| `input` | Taster, Entprellung, kurzer/langer Druck (Ereignis-Queue) |
| `sound` | Buzzer, Melodien nicht-blockierend; Melodien als Daten in `melodies.h` |
| `game_state` | Spielregeln und Werte (Herzen 0–4, Alter, Schlaf). Kein Display/Sound! Struct `game::State` = alles, was gespeichert wird |
| `balance.h` | **Alle** Zahlenwerte (Raten, Zeiten, Startwerte) – Vorgabe aus spieldesign.md |
| `version.h` | Firmware-Version (im Eltern-Menü „Info“). Bei jedem geflashten Schritt hochzählen |
| `app` | Bedienung (Spieldesign Abschnitt 3/6): Menü, Bildschirme, Einmal-Animationen, Ruf, Display-Timeout |
| `display` | Zeichnen mit U8g2 (Layout Spieldesign Abschnitt 2) |
| `figur` | **Figur** (Schritt 33, Übersicht `figuren/README.md`): `figuren/<id>/figur.h`, gewählt über `-Ifiguren/<id>` in `platformio.ini` (Env `supermini` = Muhli, Env `affi` = Affi; Tests: `FIGUR=figuren/<id> sh test/run.sh`; Vorschaubild: `python3 tools/figur_vorschau.py figuren/<id>`). `figur::ID` = Spielstand-Namespace und Hostname (nie ändern, sonst ist der Spielstand weg), `NAME`, `STUFEN[]`, `VARIANTEN[]`, `LAUT`, `NOCH_IM_EI`, Ritual- und Laden-Texte, `KOERPER_*`/`FANG_*`. Ohne Arduino. Muhli = Standard. Bilder: `figuren/<id>/figur_sprites.h`. Figureneigene Inhalte in `figuren/<id>/content/`. Webseite-Texte `STUFEN_KURZ`, `VARIANTE_ARTIKEL`, `RITUAL_SERIE`, `PRODUKT_MEHRZAHL`, `BELOHNUNG_*` |
| `inhalte` | Lese-Inhalte: Typen in `inhalte.h`, Daten in `inhalte_daten.h` (**erzeugt**, nicht im Git, von `tools/make_content.py` aus `content/abenteuer/*.md`, `content/test/*.md`, `content/woerter.md`, `content/wuensche.md` und `figuren/<id>/content/`, läuft per `extra_scripts` vor jedem `pio run`; Fehler brechen den Build ab). Fehlende Bilder → `BILD_FEHLT` („?“) + Hinweis. `{name}` → `inhalte::NAME`, `{kind}` → `KIND_NAME` aus `include/persoenlich.h` (nicht weitergeben, Vorlage `persoenlich.beispiel.h`; leer → `{kind}` fällt samt Komma davor weg, Sätze/Wörter, die mit `{kind}` beginnen, lässt das Spiel aus: `inhalte::brauchtKind`) beim Zeichnen (`inhalte::mitName`) |
| `sprites.h` | Gemeinsame Bitmaps, **erzeugt** von `tools/make_placeholder_sprites.py` (image2cpp-Format, siehe `docs/sprites.md`); bindet am Ende `figur_sprites.h` ein: Bilder der Figur (`FIG_*`, Varianten-Tabelle, Zubehör-Lage, Ritual-Bilder), **erzeugt** von `figuren/<id>/sprites.py` (nutzt die Hilfsfunktionen des gemeinsamen Skripts). `tools/make_content.py --figur figuren/<id>` kennt beide (`pio_content.py` gibt die Figur aus den build_flags weiter) |
| `battery` | Akkuspannung über Teiler 2×220 kΩ an GPIO 0 (`analogReadMilliVolts`, ×2). < 2,5 V = kein Akku (kein Symbol). < 3,4 V und nicht am USB des Boards (`HWCDC::isPlugged()`) → „Akku leer“, speichern, Deep Sleep **ohne** Timer |
| `storage` | `game::State` als Blob in `Preferences` (Namespace = `figur::ID`, bei Muhli `muhli`), nur bei Änderung. **Bei jeder Änderung an `game::State` `STATE_VERSION` hochzählen.** Neue Felder nur hinten anhängen und `STATE_VORHER_*` (Version, `sizeof`, Offset des ersten neuen Felds) setzen – dann übernimmt `load()` den Stand der Vorgänger-Version, statt ihn zu verwerfen |
| `uhr` | Uhrzeit über die Systemzeit (`settimeofday`, Zeitzone `CET-1CEST,M3.5.0,M10.5.0/3`). Gültig ab 2025, sonst „--:--“ und keine Ruhezeiten. Läuft im Deep Sleep weiter; nach Strom weg unbekannt. Beim Stellen `power::uhrVerstellt()` aufrufen. Hält den `zeitplan::Plan` (im Flash, Key `plan`, `PLAN_VERSION`) |
| `zeitplan` | Ruhezeiten ohne Arduino (testbar): Schlafenszeit (über Mitternacht), Schulzeit an Schultagen, Schule an/Ferien |
| `wlan` | Uhrzeit per WLAN/NTP (Schritt 29). Zugang in `include/wlan_geheim.h` (nicht weitergeben, Vorlage `wlan_geheim.beispiel.h`; leerer Name = kein WLAN). Nur kurz an: nach Kaltstart und dann alle 24 h beim Aufwachen, nach Fehlschlag frühestens nach 1 h, auf Akku erst ab `WLAN_MIN_MV`. Sendeleistung 8,5 dBm. Überschreibt `sntp_sync_time` (weak in ESP-IDF): die NTP-Zeit wird erst in `wlan::update` per `uhr::stellenUtc` gesetzt, zusammen mit `power::uhrVerstellt` (sonst zählt der Sprung als Spielzeit). Nach Brownout-Reset kein WLAN bis zum nächsten Kaltstart. `main` schläft nicht, solange `wlan::beschaeftigt()`. Eltern-Menü Info Zeile 2 zeigt den Zustand, B dort = Uhr jetzt holen |
| `web` | Webseite (Schritt 30/31): `WebServer` Port 80, `/` = Seite aus **`web/index.html`** (von `tools/make_web.py` per gzip nach `src/web_seite.h`, läuft mit `pio_content.py` vor jedem Build; ohne Gerät ansehen: Datei im Browser öffnen oder `?demo` → Testdaten), `/api/bild` = Hauptbildschirm als 1024 Bytes (`display::abbild`, Live-Bild oben auf der Seite, alle 0,7 s), `POST /update` → `ota`, `/api/zustand` = JSON mit Werten, Sammeln (`produkte`, `ritualSerie`, `belohnung`), Abenteuer, Rekorden (`game::spielName`), Uhr, Akku und `figur` (Stufen-/Variantennamen, Artikel, Ritual-Texte, `serieZiel` aus `figur.h` – die Seite hat keine Figurennamen fest im HTML). Basic Auth Benutzer `eltern`, Passwort `WEB_PASSWORT` aus `wlan_geheim.h` (leer = offen). Läuft nur im Web-Modus von `wlan` (`webAn`/`webAus`, mDNS `<figur::ID>.local`, bei Muhli `muhli.local`, holt dabei auch die Uhr). Eltern-Menü „WLAN an“ → `Screen::ElternWlan`; C oder `WEB_AUS_NACH_MS` (10 min) ohne Taste und ohne Seitenaufruf → WLAN aus. Seitenaufrufe zählen in `app` wie Tastendrücke |
| `ota` | Firmware-Update (Schritt 31): Upload über die Webseite (`POST /update`, `Update`-Lib, Größe aus Kopfzeile `X-Groesse`) oder ArduinoOTA aus `pio` (Env `ota`, Port 3232, Passwort = `WEB_PASSWORT`, aus `TASCHENPIXEL_PASSWORT`). Nur wenn `stromOk()` (Kabel oder ≥ `OTA_MIN_MV`). Rückfall: `verifyRollbackLater()` → true, die neue Firmware gilt erst nach `OTA_PRUEF_MS` (20 s) Laufzeit oder beim sauberen Einschlafen als gut (`gutMarkieren`, vor jedem `power::schlafen`!), vorher Neustart → Bootloader nimmt die alte. Merker in `RTC_NOINIT_ATTR`: nach dem Update-Neustart öffnet `app::webOeffnen()` gleich wieder „WLAN an“. OLED zeigt den Fortschritt (`display::updateFortschritt`) |
| `power` | Deep Sleep (Wecken: Taster GPIO 3/4/5 auf LOW, Timer alle 15 min). `vergangeneSekunden()` misst Zeit über die RTC-Systemzeit, Marke in `RTC_DATA_ATTR` → wach + Schlaf lückenlos. Bei Kaltstart (Strom weg/RESET/Flash) ist die verstrichene Zeit unbekannt → 0 |

Ablauf Schlaf: Display nach 30 s ohne Taste aus → `app::schlafBereit()` (kein Ton,
keine Taste unten) → speichern → Deep Sleep. Timer-Wecken: Display bleibt aus, Zeit
wird verrechnet, ruft Muhli → Display an, sonst sofort wieder schlafen. Taster-Wecken:
Display an, der Weckdruck selbst löst nichts aus (`input::begin` ignoriert gehaltene Tasten).
Wecken per Taste nutzt die internen Pull-ups (bleiben im Schlaf an, IDF-Option
`ESP_SLEEP_GPIO_ENABLE_INTERNAL_RESISTORS`). Espressif empfiehlt für Low-Wecken externe
10-kΩ-Pull-ups – für das fertige Gerät erwägen (dann die IDF-Option abschalten).

Die Spielregeln lassen sich ohne Board testen: `game_state.cpp` und `zeitplan.cpp` haben
keine Arduino-Abhängigkeit. Tests in `test/*_test.cpp` (je ein kleines Programm mit `assert`),
alle starten mit `sh test/run.sh` (eins: `sh test/run.sh kuh`). Nach Änderungen an den
Spielregeln laufen lassen und für neue Regeln einen Test dazulegen. Kein `pio test`.

### Stand gegenüber docs/spieldesign.md

Umgesetzt (Grundgerüst, Schritt 5): Layout mit Status-/Menüleiste und 8 Symbolen,
Tastenbelegung (A weiter, B ok, B lang Kuscheln, C zurück, C lang Ton), Herzen für
Hunger/Laune/Energie/Sauberkeit, Stimmungen mit Animation, Ruf (max. 1 pro 15 min),
Essen (direkt Mahlzeit), Licht/Schlafen, Status-Seiten, Display aus nach 30 s.

Eltern-Menü (Schritt 8): A + C 3 s von überall (`input` meldet `Press::Combo`, A/C
lösen dabei selbst nichts aus). Zeitraffer liegt in `RTC_DATA_ATTR` (übersteht Deep
Sleep, Kaltstart → ×1); Statusleiste zeigt „x10“/„x60“, solange er an ist.

Pflege (Schritt 9): Essen-Untermenü (Mahlzeit/Snack), Snack = Laune +1 und +1 kg, 4 Snacks
kurz hintereinander → krank (1 Gabe Medizin). Häufchen 60–120 min (Wachzeit) nach einer
Mahlzeit, je −1 Sauberkeit, max. 4, liegen links/rechts am Rand. ≥ 2 Häufchen 2 h liegen →
krank (2 Gaben). Krank/Häufchen/Hunger 0 lassen die Laune schneller sinken. Ruf-Gründe:
hungrig, traurig, müde, schmutzig (Sauberkeit 0), krank. Unbeantworteter Ruf nach 15 min
→ Laune −1, danach keine Strafe mehr, bis eine Taste gedrückt wird. Im Schlaf frieren
Häufchen-Countdown, Snack-Abbau und Gewicht ein.

Ruhezeiten (Schritt 10): `app::spielzeit()` verrechnet die Zeit minutenweise und fragt
für jede echte Minute `uhr::ruheBei()`. Übergänge in `app::ruheWechsel()` (Merker
`letzteRuhe` in `RTC_DATA_ATTR`): Schlafenszeit beginnt → `game::einschlafen()`, endet
oder Schule beginnt → `game::aufwachen()`. Nachts sinkt nichts (schlafend lädt Energie),
in der Schule friert alles ein, Muhli ist durch das Schulhaus ersetzt, nur Status geht.
Keine Rufe und keine Ruf-Strafe in Ruhezeiten. Zeitraffer wirkt nur auf die Spielzeit,
die Ruhezeiten richten sich immer nach der echten Uhr.

Entwicklung (Schritt 11): Stufe im `game::State`, Alter-Grenzen in `balance.h`
(Heuballen 5 min, Baby bis 1 Tag). Der Heuballen friert alle Werte ein und schlüpft erst,
wenn `app::entwicklungPruefen()` es erlaubt (Display an, Hauptbildschirm, wach, keine
Ruhezeit) – das Kind soll es sehen. Baby → Kälbchen passiert in `game::advance` (auch im
Schlaf); `neueStufe` merkt sich, dass die Glitzer-Animation noch zu zeigen ist.
Baby: Hunger alle 80 min, Energie alle 100 min. Pflegepunkte (Mahlzeit, Kuscheln,
Putzen, Medizin) und je Variante (Kuscheln, Snacks; Spiele/Lesen später) werden nur
gezählt; die Kuh-Varianten kommen in V2. Eltern-Menü „Werte setzen“ hat eine Zeile „Stufe“.
Sprites: `FIG_BABY_*` = Kälbchen ohne Hörner, tiefer; `FIG_EI_1/2` (Heuballen) 24×24; `SYM_GLITZER`.

Melken (Schritt 12; im Code seit 0.33 allgemein „Ritual“, Texte in `figur::RITUAL*`, `PRODUKT_*`,
`BELOHNUNG*`, Bilder `sprites::FIG_RITUAL`/`FIG_PRODUKT`/`FIG_BELOHNUNG`): `v.ritualFaellig` = Uhr
gültig, Fenster (`zeitplan::ritualFenster`: Ende Schlafenszeit bis 10:00, an Schultagen auch
Schulende bis 15:00), ab Stufe Kind, wach, keine Ruhezeit, heute nicht erledigt. Dann Eimer oben
rechts und einmal am Tag `GLOCKE` (weckt das Display). B auf dem ersten Menüsymbol startet
`Screen::Ritual` (A/C abwechselnd, `RITUAL_DRUECKE`, gleiche Hand zweimal zählt nicht, B = zurück).
Ergebnis: `State::produkte` +1 (Flasche), Laune +1, `ritualSerie`. Minute `ritualSchluss` nicht
erledigt → Laune −1 einmal pro Tag, Serie 0. Serie 7 → `State::belohnung` (Kuhglocke unter dem Maul,
Ruf klingt als `GLOCKE`). Tage = `zeitplan::tagNummer` (Tage seit 1970). Status-Seite 3 zeigt
Ritual-Infos.

Spielhalle (Schritt 13): Liste der Spiele (`game::Spiel`), Rekord je Spiel in
`State::rekord[8]` (Platz für spätere Spiele). Jedes Minispiel ein eigenes Modul
(`spiel_lr` = „Links oder Rechts?“: `start/taste/update/weiter/zustand`, Display zeichnet
nach `zustand()`). Am Ende `game::spielBeenden()`: Sterne (mind. 1), Laune +1,
Energie −1, −1 kg (nicht unter Start), `punkteSpiele`, Rekord. Energie 0 → „Müde!“
(`View::hinweis`). Das Baby darf schon spielen (bewusst so, auch in spieldesign.md). Lange Drücke werden in Melken/Spiel ignoriert (sonst schaltet C lang
den Ton um). Zufall: `esp_random()`.

Noch offen:
Eltern-Menü: Lautstärke, Schultage einzeln wählen.
