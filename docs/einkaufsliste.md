# Einkaufsliste

## Für Schritt 2–4 (jetzt bestellen)

| Menge | Bezeichnung (Suchbegriff) | Wofür | Worauf achten |
|---|---|---|---|
| 1 | **Breadboard 830 Kontakte** („Steckbrett 830“, Full Size) | Aufbau ohne Löten | Lieber 2 Stück, sie sind billig |
| 1 Set | **Dupont-Jumperkabel, Stecker–Stecker (male–male), 10–20 cm**, gemischte Farben | Verbindungen auf dem Breadboard | Mind. Rot, Schwarz, Blau, Gelb, Grün, Orange im Set |
| 1 Set | **Dupont-Jumperkabel, Buchse–Stecker (female–male), 20 cm** | Display anschließen, falls dessen Stiftleiste nicht ins Breadboard soll | |
| 10 | **Taster 6×6 mm THT, 4-polig** („Tactile Push Button 6x6“), Schafthöhe **13 mm** | 3 Spieltasten (+ Reserve) | Lange Schäfte (13 mm) passen später besser durchs Gehäuse; „THT“ = mit Beinchen zum Stecken |
| 2 | **Passiver Piezo-Schallwandler** („Piezo Buzzer passiv“, ca. 12 mm, 3–5 V) | Töne/Melodien | Muss **passiv** sein (aktive spielen nur einen festen Piepton). Ideal: echter **Piezo**, nicht „magnetisch/elektromagnetisch“ – dazu mehr in Schritt 4 |
| 1 | **Widerstands-Sortiment, Metallfilm 1/4 W, E12** (z. B. 600 Stück, 10 Ω–1 MΩ) | Buzzer-Vorwiderstand, später Akku-Spannungsteiler | |
| 5 | **NPN-Transistor BC547** (oder 2N2222) | Reserve, falls der Buzzer doch magnetisch ist | Kostet Cent-Beträge, spart eine Nachbestellung. Achtung: 2N2222 hat umgekehrte Beinfolge |
| 5 | **Diode 1N4148** | Schutzdiode bei magnetischem Buzzer | Nur nötig bei Variante B (siehe verdrahtung.md) |
| 1 | **Einfaches Digital-Multimeter** mit **Durchgangsprüfer (Piepser)** | Kurzschlüsse finden, Spannungen messen | Sehr empfohlen – wird in den Checklisten benutzt |

### Nur nötig, wenn die Stiftleisten am SuperMini noch nicht eingelötet sind

| Menge | Bezeichnung | Hinweis |
|---|---|---|
| 1 | **Lötkolben/Lötstation, temperaturgeregelt** (z. B. 60 W, ca. 330 °C), mit feiner Spitze | Keine ungeregelten Billig-Kolben |
| 1 | **Lötzinn 0,8 mm mit Flussmittelkern**, bleifrei (Sn99Cu1 o. ä.) oder Sn60Pb40 | |
| 1 | Messing-Spitzenreiniger („Lötspitzenreiniger Messingwolle“) | |
| – | Schutzbrille | Zinn kann spritzen, gerade wenn Kinder zuschauen |

Viele Displays kommen ebenfalls mit losen Stiftleisten – gleich mit prüfen.

## Für Schritt 7 (Akkubetrieb)

| Menge | Bezeichnung (Suchbegriff) | Wofür | Worauf achten |
|---|---|---|---|
| 1 | **LiPo-Akku LP502030, 3,7 V 250 mAh** (20,5 × 32 × 5,3 mm, 5 g), **mit PCM** und Stecker **JST-PHR-02** (Modell A25494-LP502030-PCM-LD) | Stromquelle | Passt: max. Ladestrom 250 mA (Charger lädt mit 100 mA), Dauerlast 0,25 A, Spitze 0,5 A. Stecker passt in die JST-PH-Buchse des Chargers – **Polarität trotzdem prüfen**. |
| 1 | **Adafruit Micro-Lipo Charger USB-C** (Adafruit-Produkt **4410**, Chip MCP73831) | Akku laden | Lädt ab Werk mit **100 mA** – schonend für den 250-mAh-Akku (ca. 3 h Ladezeit). **Entschieden 2026-11-14.** Hat eine **JST-PH-Buchse** für den Akku und Lötpunkte **5V / GND / BAT**. Gibt es bei deutschen Maker-Shops (z. B. Berrybase, Eckstein). **Nicht** das TP4056-Modul: das lädt fest mit 1 A, für 500 mAh zu viel. |
| 1 | **JST-PH 2.0 Stecker mit Kabel, 2-polig** (nur falls der Akku ohne JST-PH-Stecker kommt) | Akku an den Charger | **Polarität prüfen**, siehe verdrahtung.md |
| 3 | **Mini-Schiebeschalter SS12D00G3** (1P2T, 3 Beine, 2,54 mm Raster) | Ein/Aus | Passt ins Breadboard, später ins Gehäuse |
| 5 | **Schottky-Diode 1N5817** | Schutz: USB-Strom vom Board darf nicht in den Akku fließen | Ring = Kathode |
| 2 | **Widerstand 220 kΩ** (rot-rot-gelb) | Spannungsteiler für die Akku-Messung | Ist im Widerstands-Sortiment enthalten |
| 1 | **Keramikkondensator 100 nF** (Aufdruck „104“) | glättet die Messung | Oft im Sortiment „Keramikkondensatoren“ |

Warum nicht TP4056? Ein Akku sollte höchstens mit seiner Kapazität pro Stunde
geladen werden (250 mAh → laut Datenblatt max. 250 mA). Das
TP4056-Modul lädt fest mit 1 A; das ließe sich nur durch Tauschen eines winzigen
SMD-Widerstands ändern. Der Adafruit-Charger lädt ab Werk mit 100 mA. Den
Tiefentladeschutz übernimmt die Schutzplatine im Akku plus unsere Software-Abschaltung.

## Für Schritt 29 (WLAN)

**Vorerst nicht nötig** (2026-11-19: WLAN auf Akku läuft ohne Elko). Nur kaufen, falls später
„Brownout“ auftaucht.

| Menge | Bezeichnung (Suchbegriff) | Wofür | Worauf achten |
|---|---|---|---|
| 1 | **Elektrolytkondensator (Elko) 220 µF, 10 V** (oder 16 V), radial, möglichst klein (z. B. 6,3 × 7 mm) | Puffert die WLAN-Sendespitzen (~0,3 A), damit die Spannung nicht einbricht | **Gepolt!** Der Streifen mit „−“ auf dem Becher und das kürzere Bein = Minus. 6,3 V reicht knapp (USB = 5,1 V), 10 V ist sicherer. Oft im „Elko-Sortiment“. |

## Ersatz: Charger defekt (2026-11-20) – ✅ bestellt

| Menge | Bezeichnung (Suchbegriff) | Wofür | Worauf achten |
|---|---|---|---|
| 1 (besser 2) | **Adafruit Micro-Lipo Charger USB-C** (Adafruit-Produkt **4410**) | Ersatz für den eingebauten Charger, der nicht mehr lädt | Gleiches Modell wie bisher → passt an dieselbe Stelle im Gehäuse. Lötbrücke „500mA“ **offen lassen**. Ein zweites Stück als Reserve spart beim nächsten Mal das Warten. |

## Für Schritt 32 (eigene Platine)

Die Platine selbst: bei JLCPCB nach `hardware/taschenpixel-platine/fertigung/BESTELLEN.md`. Dazu diese Teile – **neu** = muss gekauft werden, sonst aus den Vorräten oben
prüfen:

| Menge | Bezeichnung (Suchbegriff) | Wofür | Worauf achten |
|---|---|---|---|
| 5 (3 + Reserve) | **neu:** **Taster 6 × 6 × 17 mm THT, 4-polig** („Tactile Switch 6x6x17“) | Spieltasten A/B/C | Gesamthöhe **17 mm** ab Platine, damit sie vorne neben dem Display herausschauen |
| 2 (1 + Reserve) | **neu:** **Schiebeschalter C&K OS102011MA1QN1** (abgewinkelt, „right angle slide switch“) | Ein/Aus, seitlich am Gehäuse | Genau diese Bauform: 3 Beine im **2-mm**-Raster + 2 Haltebeine, Hebel zeigt zur Seite. Der SS12D00G3 passt nicht |
| 2 (1 + Reserve) | **neu:** **Buchsenleiste 1 × 4, 2,54 mm, gerade** („Female Header 1x4“), Höhe 8,5 mm | Steckplatz fürs Display (J1) | Die übliche Höhe ist 8,5 mm – genau damit ist das Display geplant. Alternativ eine lange Leiste kürzen |
| 2 | **Stiftleiste 1 × 40, 2,54 mm, gerade, zum Abbrechen** | SuperMini (2 × 8) und Charger (1 × 5) auf die Platine stecken | Nur nötig, wenn die Module nicht schon Stiftleisten haben bzw. für neue Module |
| 3 | Widerstand **10 kΩ** (braun-schwarz-orange) | neue Pull-ups an den Tastern | aus dem Widerstands-Sortiment |
| 2 | Widerstand **220 kΩ** (rot-rot-gelb) | Akku-Messung | aus dem Sortiment |
| 1 | Widerstand **100 Ω** (braun-schwarz-braun) | Buzzer | aus dem Sortiment |
| 1 | **Keramikkondensator 100 nF** („104“) | Akku-Messung | Der bisherige steckt im alten Aufbau – Reserve prüfen, sonst nachkaufen |
| 1 | **Schottky-Diode 1N5817** | Akku-Schutz | 5 gekauft, Reserve da |
| 1 | **Passiver Piezo** 12 mm | Töne | 2 gekauft, einer ist noch übrig |
| – | Elko 220 µF | **nicht bestücken** | Platz ist vorgesehen, nur falls einmal „Brownout“ auftaucht |
| je 1 | SuperMini, Charger 4410, Display, Akku | die Module | Entweder aus dem jetzigen Muhli umziehen oder neu kaufen (dann läuft das alte Gerät weiter) |
| 4 | Schraube **M2 × 16**, Zylinder- oder Linsenkopf (Kopf höchstens 4,2 mm Ø) | Gehäuse zusammenschrauben (durch die Platine) | Gleiche Schrauben wie beim alten Kuhkopf; siehe `hardware/gehaeuse/muhli/README.md` |
