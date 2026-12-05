"""Platinenform und Platzierung der Taschenpixel-Platine (Schritt 32, Teil 2).

Setzt Umriss, Bauteilpositionen und das Display-Ansichtsmodell an J1 in
taschenpixel-platine.kicad_pcb.

Koordinaten unten wie im Gehäuse: Mitte der Platine = (0, 0), x nach rechts, y nach OBEN,
Ansicht von vorne (Bauteilseite). Umrechnung nach KiCad: (100 + x, 100 - y).

Danach immer lib/leiterbahnen.py laufen lassen (die Bahnen passen sonst nicht mehr).
Aufruf mit KiCads Python (pcbnew), z. B.:
  $KICAD_PY lib/platzierung.py taschenpixel-platine.kicad_pcb
"""
import sys
import pcbnew

SYS_FP = "/Applications/KiCad/KiCad.app/Contents/SharedSupport/footprints"
# Footprints, die sich seit dem Übernehmen aus dem Schaltplan geändert haben (ref: lib, name, Wert).
# Der Schaltplan nennt sie schon; hier werden sie auf der Platine getauscht, Netze bleiben.
FUSSABDRUCK = {
    "SW4": ("Button_Switch_THT", "SW_Slide_SPDT_Angled_CK_OS102011MA1Q", "OS102011MA1QN1 (Ein/Aus)"),
}
# Taster 6 × 6 × 17 mm (2026-12-04): gleicher Footprint wie H13, nur das 3D-Modell
# wird für die Ansicht in der Höhe gestreckt.
TASTER_HOEHE = 17.0

OX, OY = 100.0, 100.0
BREITE, OBEN, UNTEN = 48.0, 25.5, -28.5   # Platine x -24 … 24, y -28,5 … 25,5
ECKE_R = 3.0
# Kabelschlitz für den Akku (Akku liegt hinter der Platine, 2026-12-04): Stecker und
# Kabel kommen von hinten durch den Schlitz und stecken vorne in der JST-Buchse des Chargers.
# x -7,5 … -0,5, y -8,5 … -3,5 (7 × 5 mm, groß genug für den JST-PH-Stecker).
SCHLITZ = (-7.5, -8.5, -0.5, -3.5)

# ref: (x, y, Drehung) – Position = Ursprung des Footprints (meist Pin 1)
PLATZ = {
    # Module
    "U1": (-21.5, 3.38, 90),      # SuperMini, USB-C zeigt nach links (Platinenkante)
    "U2": (17.05, -14.46, 180),   # Charger, USB-C zeigt nach rechts, JST nach links
    "J1": (-3.81, 22.5, 90),      # Buchsenleiste fürs Display, Pin 1 (VCC) links
    # Akku-Teil links unten
    # Ein/Aus abgewinkelt (2026-12-04): Körper 0,3 mm vor der linken Kante (Aufdruck nicht über die Kante), Hebel
    # zeigt 4 mm nach links über den Rand → seitlich durchs Gehäuse bedienbar.
    # Pins von oben nach unten: 1 (frei), 2 (AKKU), 3 (AKKU_EIN) bei y -15 / -17 / -19.
    "SW4": (-21.5, -15.0, 270),
    "D1": (-11.5, -9.5, 180),     # Pin 1 = Kathode (Ring) rechts bei x -11,5, Anode links
    "R1": (-22.0, -6.0, 0),
    "R2": (-22.0, -2.5, 0),
    "C1": (-12.0, -2.5, 0),
    "C2": (-5.25, -13.5, 0),      # Elko, unbestückt
    # Buzzer rechts oben (unter dem Display, 9,5 mm hoch)
    "BZ1": (7.2, 13.0, 0),
    # R6 zwischen SuperMini und Buzzer (unter dem Display); am rechten Rand braucht die
    # Beschriftung der Messpunkte den Platz (2026-12-04)
    "R6": (1.8, 5.0, 90),
    # Messpunkte am rechten Rand
    "TP1": (22.5, 5.0, 0),
    "TP2": (22.5, 8.0, 0),
    "TP3": (22.5, 11.0, 0),
    "TP4": (22.5, 14.0, 0),
    # Taster unten, 14 mm Abstand, Mitte y -21 (Ursprung = Pin 1, Körpermitte +3,25/+2,25)
    "SW1": (-14 - 3.25, -21 + 2.25, 0),
    "SW2": (0 - 3.25, -21 + 2.25, 0),
    "SW3": (14 - 3.25, -21 + 2.25, 0),
    # Pull-ups liegend direkt unter ihrem Taster
    "R3": (-14 - 3.81, -26.5, 0),
    "R4": (0 - 3.81, -26.5, 0),
    "R5": (14 - 3.81, -26.5, 0),
    # Befestigungslöcher M2
    "H1": (-21.5, 23.0, 0),
    "H2": (21.5, 23.0, 0),
    "H3": (-21.5, -25.5, 0),
    "H4": (21.5, -25.5, 0),
}


def p(x, y):
    return pcbnew.VECTOR2I(pcbnew.FromMM(OX + x), pcbnew.FromMM(OY - y))


def linie(board, a, b):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_SEGMENT)
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(pcbnew.FromMM(0.1))
    s.SetStart(p(*a))
    s.SetEnd(p(*b))
    board.Add(s)


def bogen(board, start, mitte, ende):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_ARC)
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(pcbnew.FromMM(0.1))
    s.SetArcGeometry(p(*start), p(*mitte), p(*ende))
    board.Add(s)


def umriss(board):
    for d in list(board.GetDrawings()):
        if d.GetLayer() == pcbnew.Edge_Cuts:
            board.Delete(d)
    l, r, o, u, R = -BREITE / 2, BREITE / 2, OBEN, UNTEN, ECKE_R
    k = R * (1 - 2 ** -0.5)
    linie(board, (l + R, o), (r - R, o))
    linie(board, (r, o - R), (r, u + R))
    linie(board, (r - R, u), (l + R, u))
    linie(board, (l, u + R), (l, o - R))
    bogen(board, (r - R, o), (r - k, o - k), (r, o - R))
    bogen(board, (r, u + R), (r - k, u + k), (r - R, u))
    bogen(board, (l + R, u), (l + k, u + k), (l, u + R))
    bogen(board, (l, o - R), (l + k, o - k), (l + R, o))
    x0, y0, x1, y1 = SCHLITZ
    linie(board, (x0, y0), (x1, y0))
    linie(board, (x1, y0), (x1, y1))
    linie(board, (x1, y1), (x0, y1))
    linie(board, (x0, y1), (x0, y0))


def fussabdruecke_tauschen(board):
    for ref, (lib, name, wert) in FUSSABDRUCK.items():
        alt = board.FindFootprintByReference(ref)
        if alt.GetFPID().GetLibItemName() == name:
            continue
        neu = pcbnew.FootprintLoad(f"{SYS_FP}/{lib}.pretty", name)
        neu.SetFPID(pcbnew.LIB_ID(lib, name))
        neu.SetReference(ref)
        neu.SetValue(wert)
        for f in alt.GetFields():
            if f.GetName() not in ("Reference", "Value", "Footprint"):
                neu.SetField(f.GetName(), f.GetText())
        neu.SetPath(alt.GetPath())
        for pad in neu.Pads():
            alt_pad = alt.FindPadByNumber(pad.GetNumber()) if pad.GetNumber() else None
            if alt_pad is not None:
                pad.SetNet(alt_pad.GetNet())
        board.Delete(alt)
        board.Add(neu)


def main(pfad):
    board = pcbnew.LoadBoard(pfad)
    fussabdruecke_tauschen(board)
    for fp in list(board.GetFootprints()):
        ref = fp.GetReference()
        if ref not in PLATZ:
            raise SystemExit(f"keine Position für {ref}")
        x, y, rot = PLATZ[ref]
        fp.SetOrientationDegrees(0)
        fp.SetPosition(p(x, y))
        fp.SetOrientationDegrees(rot)
        if ref in ("SW1", "SW2", "SW3"):
            modelle = fp.Models()
            for i in range(len(modelle)):
                m = modelle[i]
                m.m_Scale = pcbnew.VECTOR3D(1, 1, TASTER_HOEHE / 13.0)
                modelle[i] = m   # SWIG liefert Kopien → zurückschreiben
        if ref == "J1":
            modelle = fp.Models()
            pfade = [m.m_Filename for m in modelle]
            ziel = "${KIPRJMOD}/lib/3d/Display_SH1106_auf_J1.wrl"
            if ziel not in pfade:
                m = pcbnew.FP_3DMODEL()
                m.m_Filename = ziel
                modelle.push_back(m)
    umriss(board)
    board.Save(pfad)
    print("Platzierung gespeichert:", len(PLATZ), "Teile")


if __name__ == "__main__":
    main(sys.argv[1])
