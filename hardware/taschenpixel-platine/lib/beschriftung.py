"""Bestückungsdruck (Silkscreen) der Taschenpixel-Platine (Schritt 32, Teil 4).

Statt der Referenzen (R1, C2, …) stehen auf der Platine die Werte und Aufgaben, damit beim
Löten klar ist, was wohin gehört: 220k, 10k, 1N5817, Pin-Namen am Display-Stecker, Messpunkte
BAT/5V/3V3/GND, Taster A/B/C. Hinten: Name, Version und der Platz für JLCPCBs Auftragsnummer.

Koordinaten wie in platzierung.py. Läuft nach leiterbahnen.py (… flaechen).
Aufruf: $KICAD_PY lib/beschriftung.py taschenpixel-platine.kicad_pcb
"""
import sys

import pcbnew

OX, OY = 100.0, 100.0
STRICH = 0.15
LINKS, MITTE, RECHTS = (pcbnew.GR_TEXT_H_ALIGN_LEFT, pcbnew.GR_TEXT_H_ALIGN_CENTER,
                        pcbnew.GR_TEXT_H_ALIGN_RIGHT)

# Text, x, y, Höhe, Breite, Drehung, Ausrichtung
VORNE = [
    # Display-Buchse: Pin-Namen über den Pins, Name links daneben
    ("VCC", -3.81, 24.4, 0.8, 0.6, 0, MITTE),
    ("GND", -1.27, 24.4, 0.8, 0.6, 0, MITTE),
    ("SCL", 1.27, 24.4, 0.8, 0.6, 0, MITTE),
    ("SDA", 3.81, 24.4, 0.8, 0.6, 0, MITTE),
    ("Display", -5.9, 22.5, 1.0, 0.9, 0, RECHTS),
    # Module
    ("SuperMini", -11.0, 11.0, 1.2, 1.0, 0, MITTE),
    ("USB", -21.0, 11.0, 1.0, 0.9, 90, MITTE),
    ("Charger 4410", 12.0, -5.5, 1.2, 1.0, 0, MITTE),
    ("USB", 21.6, -7.5, 1.0, 0.9, 90, MITTE),
    ("Akku", -4.0, -9.4, 0.8, 0.7, 0, MITTE),
    # Widerstände, Kondensatoren, Diode (Wert auf dem Bauteil)
    ("220k", -18.19, -6.0, 0.9, 0.8, 0, MITTE),
    ("220k", -18.19, -2.5, 0.9, 0.8, 0, MITTE),
    ("10k", -14.0, -26.5, 0.9, 0.8, 0, MITTE),
    ("10k", 0.0, -26.5, 0.9, 0.8, 0, MITTE),
    ("10k", 14.0, -26.5, 0.9, 0.8, 0, MITTE),
    ("100Ω", 1.8, 8.81, 0.9, 0.8, 90, MITTE),
    ("100n", -10.75, -0.4, 0.8, 0.7, 0, MITTE),
    ("220µF", -7.7, -13.5, 0.8, 0.7, 0, RECHTS),
    ("1N5817", -17.0, -9.5, 0.8, 0.6, 0, MITTE),
    ("Ein/Aus", -21.0, -23.2, 0.8, 0.65, 0, MITTE),
    # Messpunkte, rechtsbündig links neben dem Pad
    ("BAT", 21.1, 5.0, 0.9, 0.8, 0, RECHTS),
    ("5V", 21.1, 8.0, 0.9, 0.8, 0, RECHTS),
    ("3V3", 21.1, 11.0, 0.9, 0.8, 0, RECHTS),
    ("GND", 21.1, 14.0, 0.9, 0.8, 0, RECHTS),
    # Taster
    ("A", -14.0, -21.0, 1.2, 1.1, 0, MITTE),
    ("B", 0.0, -21.0, 1.2, 1.1, 0, MITTE),
    ("C", 14.0, -21.0, 1.2, 1.1, 0, MITTE),
]
HINTEN = [
    # im Feld zwischen den Stiftreihen des SuperMini (dort sind keine Pads)
    ("Taschenpixel", -12.6, 14.5, 1.0, 0.75, 0, MITTE),
    ("v0.1  2026-12", -12.6, 12.0, 1.0, 0.8, 0, MITTE),
    # JLCPCB druckt seine Auftragsnummer an diese Stelle (beim Bestellen „Specify a location“)
    ("JLCJLCJLCJLC", -12.6, 8.5, 0.8, 0.7, 0, MITTE),
]


def kicad(x, y):
    return pcbnew.VECTOR2I(pcbnew.FromMM(OX + x), pcbnew.FromMM(OY - y))


def text(board, lage, t, x, y, h, w, winkel, ausrichtung):
    p = pcbnew.PCB_TEXT(board)
    p.SetText(t)
    p.SetLayer(lage)
    p.SetTextSize(pcbnew.VECTOR2I(pcbnew.FromMM(w), pcbnew.FromMM(h)))
    p.SetTextThickness(pcbnew.FromMM(STRICH))
    p.SetHorizJustify(ausrichtung)
    p.SetVertJustify(pcbnew.GR_TEXT_V_ALIGN_CENTER)
    p.SetTextAngleDegrees(winkel)
    if lage == pcbnew.B_SilkS:
        p.SetMirrored(True)
    p.SetPosition(kicad(x, y))
    board.Add(p)


def main(pfad):
    board = pcbnew.LoadBoard(pfad)
    # alte Texte weg
    for d in list(board.GetDrawings()):
        if isinstance(d, pcbnew.PCB_TEXT) and d.GetLayer() in (pcbnew.F_SilkS, pcbnew.B_SilkS):
            board.Delete(d)
    for fp in board.GetFootprints():
        # Referenzen nicht drucken (stehen in der README/Lötanleitung)
        fp.Reference().SetVisible(False)
        # Umrisse der Module ragen über die Platinenkante → nur in der Fertigungsansicht
        if fp.GetReference() in ("U1", "U2"):
            for g in fp.GraphicalItems():
                if g.GetLayer() == pcbnew.F_SilkS:
                    g.SetLayer(pcbnew.F_Fab)
    for eintrag in VORNE:
        text(board, pcbnew.F_SilkS, *eintrag)
    for eintrag in HINTEN:
        text(board, pcbnew.B_SilkS, *eintrag)
    board.Save(pfad)
    print(len(VORNE), "Texte vorne,", len(HINTEN), "hinten")


if __name__ == "__main__":
    main(sys.argv[1])
