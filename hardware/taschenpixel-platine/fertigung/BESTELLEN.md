# Platine bei JLCPCB bestellen (Bestellhilfe)

Datei zum Hochladen: **`taschenpixel-platine-jlcpcb.zip`** (in diesem Ordner). Sie enthält die
Gerber-Dateien (Kupfer, Lötstopplack, Bestückungsdruck vorne/hinten, Umriss) und die Bohrdaten.
Die einzelnen Dateien liegen zusätzlich in `gerber/`.

Erzeugt am 2026-12-05 aus `taschenpixel-platine.kicad_pcb` (DRC: 0 Fehler, 0 Warnungen; gegenüber 2026-12-04
nur der neue Projektname „Taschenpixel“ auf der Rückseite).
Nach jeder Änderung an der Platine neu erzeugen (Befehle in der README, Abschnitt „Fertigung“).

## Schritt für Schritt

1. Auf jlcpcb.com anmelden, **„Order now“ / „Add gerber file“** und die ZIP-Datei hochladen.
2. JLCPCB erkennt selbst: **2 Lagen, 48 × 54 mm**. Prüfen, dass es so dasteht.
3. Einstellungen (alles, was hier nicht steht, auf dem Vorschlag lassen):

| Einstellung | Wert | Warum |
|---|---|---|
| Base Material | FR-4 | Standard |
| Layers | 2 | |
| PCB Qty | 5 | kleinste Menge; Reserve für Affe & Co. |
| Product Type | Industrial/Consumer electronics | |
| Different Design | 1 | |
| Delivery Format | Single PCB | keine Nutzen |
| PCB Thickness | **1.6** | Standard; passt zu den Schraubendomen |
| PCB Color | nach Geschmack (Grün ist meist am schnellsten) | |
| Silkscreen | White | |
| Surface Finish | **LeadFree HASL** | bleifrei, weil Kinder das Gerät anfassen; lässt sich gut löten |
| Outer Copper Weight | 1 oz | |
| Via Covering | Tented | |
| Board Outline Tolerance | ±0.2 mm (Regular) | |
| Confirm Production file | No | |
| Mark on PCB / Remove Order Number | **Specify a location** | Die Auftragsnummer kommt hinten an die Stelle „JLCJLCJLCJLC“ (unter dem SuperMini) |
| Flying Probe Test | Fully Test | elektrischer Test, meist ohne Aufpreis |
| Castellated Holes, Edge Plating, Gold Fingers | No | |
| PCB Assembly | **aus** | Du lötest selbst |
| SMT-Stencil | **aus** | keine SMD-Teile |

4. In der Vorschau (Gerber Viewer bei JLCPCB) kurz prüfen:
   - Umriss mit runden Ecken und dem **rechteckigen Kabelschlitz** in der Mitte,
   - 4 Schraubenlöcher in den Ecken,
   - vorne die Beschriftung (220k, 10k, BAT/5V/3V3/GND, A/B/C, Display VCC GND SCL SDA),
   - hinten „Taschenpixel v0.1“ und „JLCJLCJLCJLC“.
5. Versand wählen und bestellen. Kosten: Die 5 Platinen selbst sind bei dieser Größe meist sehr
   günstig; der Versand macht den größeren Teil aus. Den genauen Preis zeigt JLCPCB im Warenkorb.

## Was nicht auf der Platine ist

Alle Bauteile lötest du selbst ein – was dafür fehlt, steht in `docs/einkaufsliste.md`
unter „Schritt 32“. Die Lötanleitung kommt als eigener Schritt, wenn die Platinen da sind.
