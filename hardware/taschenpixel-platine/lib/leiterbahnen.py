"""Leiterbahnen der Taschenpixel-Platine (Schritt 32, Teil 3) – Vorbereitung und GND-Flächen.

Verlegt werden die Bahnen von Freerouting (2.6.0, Java 25 im Docker-Container). Ablauf:

  1. vorbereiten: alte Bahnen, Durchkontaktierungen und Flächen löschen, Sperrflächen um die
     Schraubenlöcher (kein Kupfer unter dem Schraubenkopf) anlegen.
  2. Freerouting ohne GND laufen lassen (über den KiCAD-MCP-Server, Werkzeug `autoroute`,
     oder von Hand, siehe README „Leiterbahnen“).
  3. flaechen: GND als Kupferfläche auf beiden Lagen gießen.

Aufruf mit KiCads Python, z. B.:
  $KICAD_PY lib/leiterbahnen.py vorbereiten taschenpixel-platine.kicad_pcb
  $KICAD_PY lib/leiterbahnen.py flaechen taschenpixel-platine.kicad_pcb
"""
import math
import sys

import pcbnew

sys.path.insert(0, __file__.rsplit("/", 1)[0])
from platzierung import BREITE, OBEN, UNTEN, PLATZ, SCHLITZ  # noqa: E402

OX, OY = 100.0, 100.0
SCHRAUBE_FREI = 2.0          # Radius ohne Bahnen um die M2-Löcher (Schraubenkopf Ø 3,8)
SCHLITZ_RAND = 0.5           # Abstand der Bahnen zum Kabelschlitz (wie zur Platinenkante)
LAGEN = (pcbnew.F_Cu, pcbnew.B_Cu)


def kicad(x, y):
    return pcbnew.VECTOR2I(pcbnew.FromMM(OX + x), pcbnew.FromMM(OY - y))


def lagen():
    s = pcbnew.LSET()
    for lage in LAGEN:
        s.AddLayer(lage)
    return s


def sperrflaeche(board, name, punkte):
    """Keine Bahnen und Durchkontaktierungen in diesem Vieleck (GND-Fläche darf hinein)."""
    z = pcbnew.ZONE(board)
    z.SetIsRuleArea(True)
    z.SetLayerSet(lagen())
    z.SetDoNotAllowTracks(True)
    z.SetDoNotAllowVias(True)
    z.SetDoNotAllowZoneFills(False)
    z.SetDoNotAllowPads(False)
    z.SetDoNotAllowFootprints(False)
    z.SetZoneName(name)
    umriss = pcbnew.SHAPE_POLY_SET()
    umriss.NewOutline()
    for x, y in punkte:
        umriss.Append(kicad(x, y))
    z.SetOutline(umriss)
    board.Add(z)


def vorbereiten(board):
    for t in list(board.GetTracks()):
        board.Delete(t)
    for z in list(board.Zones()):
        board.Remove(z)
    r = SCHRAUBE_FREI / math.cos(math.pi / 16)   # Vieleck außen um den Kreis
    for ref in ("H1", "H2", "H3", "H4"):
        x, y, _ = PLATZ[ref]
        sperrflaeche(board, f"Schraube {ref}",
                     [(x + r * math.cos(2 * math.pi * k / 16), y + r * math.sin(2 * math.pi * k / 16))
                      for k in range(16)])
    # Freerouting hält zum Schlitz (Innenausschnitt) nur den normalen Kupferabstand ein
    x0, y0, x1, y1 = SCHLITZ
    d = SCHLITZ_RAND
    sperrflaeche(board, "Kabelschlitz",
                 [(x0 - d, y0 - d), (x1 + d, y0 - d), (x1 + d, y1 + d), (x0 - d, y1 + d)])


def flaechen(board):
    """GND-Fläche auf beiden Lagen über die ganze Platine (Kante und Schlitz spart KiCad aus)."""
    for z in list(board.Zones()):
        if not z.GetIsRuleArea():
            board.Remove(z)
    gnd = board.GetNetsByName()["/GND"]
    l, r, o, u = -BREITE / 2, BREITE / 2, OBEN, UNTEN
    for lage in LAGEN:
        z = pcbnew.ZONE(board)
        z.SetLayer(lage)
        z.SetNet(gnd)
        z.SetLocalClearance(pcbnew.FromMM(0.3))
        z.SetMinThickness(pcbnew.FromMM(0.25))
        z.SetThermalReliefGap(pcbnew.FromMM(0.5))
        z.SetThermalReliefSpokeWidth(pcbnew.FromMM(0.5))
        z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
        umriss = z.Outline()
        umriss.NewOutline()
        for x, y in ((l, o), (r, o), (r, u), (l, u)):
            umriss.Append(kicad(x, y))
        board.Add(z)
    pcbnew.ZONE_FILLER(board).Fill(board.Zones())


def main(schritt, pfad):
    board = pcbnew.LoadBoard(pfad)
    {"vorbereiten": vorbereiten, "flaechen": flaechen}[schritt](board)
    board.Save(pfad)
    print(schritt, "fertig")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
