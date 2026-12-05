#!/usr/bin/env python3
"""Wandelt die Lese-Inhalte aus content/ in C-Daten um (src/inhalte_daten.h).

Läuft automatisch vor jedem `pio run` (tools/pio_content.py). Von Hand:
    python3 tools/make_content.py            → schreibt src/inhalte_daten.h
    python3 tools/make_content.py --pruefen  → nur prüfen, nichts schreiben

Format der Abenteuer (content/abenteuer/*.md), siehe Abschnitt „Textformat“ in
content/abenteuer/01-giftige-tiere.md:
    ## Kapitel N: Titel      beginnt ein Kapitel
    ### s1                   eine Seite (Text = 1–2 kurze Sätze)
    [bild: id]               Bild 24×24 (Sprite BILD_<ID> in src/sprites.h)
    wahl:                    Entscheidung, danach
    A: Text -> s7            … Option A (max. 16 Zeichen) mit Ziel-Seite
    C: Text -> s7b           … Option C
    weiter: s8               Sprung (nach einer Abzweigung wieder zusammen)
    ende                     Seitenfolge zu Ende, danach kommt die Frage
    ### frage                Fragetext, dann „+ bild“ (richtig) und 2× „- bild“
    ### merksatz             Satz fürs Forscherbuch

Fehler (Build bricht ab): unbekanntes Sprungziel, Wahl-Text zu lang, Frage ohne
genau 1 richtiges + 2 falsche Bilder, Zeichen, die das Display nicht kann.
Warnungen (Build läuft weiter): fehlendes Bild (Platzhalter „?“), nie erreichte Seite,
sehr langer Seitentext.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONTENT = ROOT / "content"
OUT = ROOT / "src" / "inhalte_daten.h"
SPRITES = ROOT / "src" / "sprites.h"


def figur_ordner():
    """Ordner der Figur: --figur figuren/<id> (pio_content.py gibt ihn aus platformio.ini weiter),
    sonst figuren/muhli."""
    if "--figur" in sys.argv:
        return ROOT / sys.argv[sys.argv.index("--figur") + 1]
    return ROOT / "figuren" / "muhli"


def sprite_text():
    """src/sprites.h + die Bilder der Figur (figur_sprites.h)."""
    return (SPRITES.read_text(encoding="utf-8")
            + (figur_ordner() / "figur_sprites.h").read_text(encoding="utf-8"))

WAHL_MAX = 16
SEITE_WARN = 60

# Die U8g2-Schriften (_tf) können nur Latin-1. Typografische Zeichen ersetzen:
ERSATZ = {
    "„": "»", "“": "«", "”": "«", "‚": "'", "‘": "'", "’": "'",
    "…": "...", "–": "-", "—": "-", " ": " ",
}


class Fehler(Exception):
    pass


def bereinigen(text, wo, fehler):
    for alt, neu in ERSATZ.items():
        text = text.replace(alt, neu)
    for z in text:
        if ord(z) > 255:
            fehler.append(f"{wo}: Zeichen „{z}“ kann das Display nicht anzeigen")
    return text


def c_string(text):
    """C-String-Literal; Latin-1-Zeichen bleiben UTF-8 (U8g2 drawUTF8)."""
    raus = text.replace("\\", "\\\\").replace('"', '\\"')
    # Hex-Escapes vermeiden, damit nachfolgende Buchstaben nicht mitgelesen werden:
    return '"' + raus + '"'


def bilder_vorhanden():
    namen = set(re.findall(r"const Sprite (\w+) =", sprite_text()))
    return namen


# Bild-IDs, die auf vorhandene Sprites zeigen statt auf ein eigenes BILD_* (32×32 Figur usw.).
# FIG_* sind die Bilder der Figur (figuren/<id>/figur_sprites.h); das Display zeigt sie in der
# aktuellen Stufe (display::figurWieJetzt).
BILD_ALIAS = {
    "figur-schlaeft": "FIG_KIND_SLEEP", "figur-isst": "FIG_KIND_EAT", "figur-froh": "FIG_KIND_HAPPY",
    "figur-traurig": "FIG_KIND_SAD", "figur-links": "FIG_KIND_LINKS",
    "figur-rechts": "FIG_KIND_RECHTS", "figur-ei": "FIG_EI_1", "schule": "SCHULHAUS",
}


# Zusammengesetzte Bilder aus content/woerter.md (## bilder): id → Sprite-Name ZB_…
ZUSAMMEN = {}


def bild_name(bild_id):
    roh = bild_id.strip()
    if re.fullmatch(r"[A-Z][A-Z0-9_]*", roh):  # Sprite-Name direkt, z. B. TEIL_KATZE
        return roh
    bid = roh.lower()
    if bid in ZUSAMMEN:
        return ZUSAMMEN[bid]
    if bid in BILD_ALIAS:
        return BILD_ALIAS[bid]
    return "BILD_" + bid.upper().replace("-", "_")


def sprite_pixel():
    """Alle Bitmaps (sprites.h + Figur): Name → (Breite, Höhe, Zeilen als Listen von 0/1)."""
    text = sprite_text()
    arrays = {m.group(1): [int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]{2})", m.group(2))]
              for m in re.finditer(r"const unsigned char (\w+) \[\] PROGMEM = \{(.*?)\};", text, re.S)}
    out = {}
    for m in re.finditer(r"const Sprite (\w+) = \{(\w+), (\d+), (\d+)\};", text):
        name, arr, w, h = m.group(1), m.group(2), int(m.group(3)), int(m.group(4))
        daten = arrays.get(arr, [])
        bpr = (w + 7) // 8
        zeilen = []
        for y in range(h):
            zeile = []
            for x in range(w):
                b = daten[y * bpr + x // 8] if y * bpr + x // 8 < len(daten) else 0
                zeile.append(1 if b & (0x80 >> (x % 8)) else 0)
            zeilen.append(zeile)
        out[name] = (w, h, zeilen)
    return out


def platzhalter_fuellen(text):
    """Text so lang, wie er auf dem Display etwa wird: {name} = Name der Figur, {kind} = ein
    längerer Kindername (der echte steht in include/persoenlich.h und kommt erst auf dem Gerät dazu)."""
    return text.replace("{name}", "Muhli").replace("{kind}", "Kindername")


def lies_zusammengesetzt(datei, bilder, fehler):
    """## bilder in content/woerter.md:
    - id = BxH: TEIL x,y + TEIL x,y …   (Teile werden übereinandergelegt, ODER)
    Gibt eine Liste (Sprite-Name, Breite, Höhe, Zeilen) zurück und trägt die ids in ZUSAMMEN ein."""
    ergebnis = []
    if not datei.exists():
        return ergebnis
    pixel = None
    im_abschnitt = False
    for nr, roh in enumerate(datei.read_text(encoding="utf-8").splitlines(), 1):
        z = roh.strip()
        wo = f"{datei.name}:{nr}"
        if z.startswith("## "):
            im_abschnitt = z[3:].strip().lower() == "bilder"
            continue
        if not im_abschnitt or not z.startswith("- "):
            continue
        m = re.match(r"^- ([\w-]+)\s*=\s*(\d+)x(\d+)\s*:\s*(.+)$", z)
        if not m:
            fehler.append(f"{wo}: Bild nicht verstanden (Format: „- id = 32x32: TEIL x,y + TEIL x,y“)")
            continue
        bid, w, h = m.group(1).lower(), int(m.group(2)), int(m.group(3))
        if w % 8 or w > 32 or h > 32:
            fehler.append(f"{wo}: Größe {w}x{h}: Breite muss ein Vielfaches von 8 sein, max. 32x32")
            continue
        if pixel is None:
            pixel = sprite_pixel()
        bild = [[0] * w for _ in range(h)]
        for teil in m.group(4).split("+"):
            tm = re.match(r"^\s*([\w-]+)\s+(-?\d+)\s*,\s*(-?\d+)\s*$", teil)
            if not tm:
                fehler.append(f"{wo}: Teil „{teil.strip()}“ nicht verstanden (Format: „TEIL x,y“)")
                continue
            name, dx, dy = bild_name(tm.group(1)), int(tm.group(2)), int(tm.group(3))
            if name not in pixel:
                fehler.append(f"{wo}: Teil {tm.group(1)} gibt es nicht in src/sprites.h")
                continue
            tw, th, tz = pixel[name]
            for y in range(th):
                for x in range(tw):
                    if tz[y][x]:
                        if 0 <= x + dx < w and 0 <= y + dy < h:
                            bild[y + dy][x + dx] = 1
                        else:
                            fehler.append(f"{wo}: Teil {tm.group(1)} ragt aus dem Bild ({w}x{h})")
                            break
                else:
                    continue
                break
        sname = "ZB_" + bid.upper().replace("-", "_")
        ZUSAMMEN[bid] = sname
        bilder.add(sname)
        ergebnis.append((sname, w, h, bild))
    return ergebnis


def lies_abenteuer(datei, fehler, warnungen):
    zeilen = datei.read_text(encoding="utf-8").splitlines()
    titel = datei.stem
    for z in zeilen:
        if z.startswith("# "):
            titel = z[2:].strip()
            break
    titel = re.sub(r"^(Abenteuer \d+|Test):\s*", "", titel)
    schatz = ""
    for z in zeilen:
        m = re.match(r"^\*\*Schatz am Ende:\*\*\s*([^(]+)", z)
        if m:
            schatz = m.group(1).strip()
            break

    kapitel = []
    kap = None
    block = None  # ("seite", id) | ("frage",) | ("merksatz",) | None

    def neue_seite(sid):
        s = {"id": sid, "text": [], "bild": None, "wahl": [], "weiter": None, "ende": False,
             "wahl_offen": False}
        kap["seiten"].append(s)
        return s

    seite = None
    for nr, roh in enumerate(zeilen, 1):
        z = roh.strip()
        wo = f"{datei.name}:{nr}"
        m = re.match(r"^## Kapitel (\d+):\s*(.+)$", z)
        if m:
            kap = {"nr": int(m.group(1)), "titel": m.group(2).strip(), "seiten": [],
                   "frage": None, "merksatz": None, "wo": wo}
            kapitel.append(kap)
            block = None
            continue
        if z.startswith("## "):  # anderer Abschnitt (Bilderliste, Faktencheck …)
            kap = None
            block = None
            continue
        if kap is None or z == "" or z == "---":
            continue
        if z.startswith("### "):
            name = z[4:].strip()
            if name == "frage":
                kap["frage"] = {"text": [], "bilder": [], "wo": wo}
                block = ("frage",)
            elif name == "merksatz":
                kap["merksatz"] = []
                block = ("merksatz",)
            else:
                seite = neue_seite(name)
                seite["wo"] = wo
                block = ("seite",)
            continue
        if block is None:
            continue

        if block[0] == "seite":
            m = re.match(r"^\[bild:\s*([\w-]+)\s*\]$", z)
            if m:
                seite["bild"] = m.group(1)
            elif z == "wahl:":
                seite["wahl_offen"] = True
            elif re.match(r"^[AC]:", z) and seite["wahl_offen"]:
                m = re.match(r"^([AC]):\s*(.+?)\s*->\s*(\S+)$", z)
                if not m:
                    fehler.append(f"{wo}: Wahl-Zeile nicht verstanden: {z}")
                    continue
                text = bereinigen(m.group(2), wo, fehler)
                if len(text) > WAHL_MAX:
                    fehler.append(f"{wo}: Wahl-Text „{text}“ hat {len(text)} Zeichen (max. {WAHL_MAX})")
                seite["wahl"].append({"taste": m.group(1), "text": text, "ziel": m.group(3), "wo": wo})
            elif z.startswith("weiter:"):
                seite["weiter"] = z.split(":", 1)[1].strip()
            elif z == "ende":
                seite["ende"] = True
            else:
                seite["text"].append(bereinigen(z, wo, fehler))
        elif block[0] == "frage":
            f = kap["frage"]
            m = re.match(r"^([+-])\s*([\w-]+)$", z)
            if m:
                f["bilder"].append((m.group(1) == "+", m.group(2)))
            else:
                f["text"].append(bereinigen(z, wo, fehler))
        elif block[0] == "merksatz":
            kap["merksatz"].append(bereinigen(z, wo, fehler))

    # Prüfen und Sprungziele auflösen
    for kap in kapitel:
        kname = f"{datei.name} Kapitel {kap['nr']}"
        seiten = kap["seiten"]
        if not seiten:
            fehler.append(f"{kname}: keine Seiten")
            continue
        index = {s["id"]: i for i, s in enumerate(seiten)}
        if len(index) != len(seiten):
            fehler.append(f"{kname}: doppelte Seiten-ID")
        for i, s in enumerate(seiten):
            s["text"] = " ".join(s["text"])
            if not s["text"]:
                fehler.append(f"{s['wo']}: Seite {s['id']} hat keinen Text")
            if len(platzhalter_fuellen(s["text"])) > SEITE_WARN:
                warnungen.append(f"{s['wo']}: Seite {s['id']} ist lang ({len(s['text'])} Zeichen)"
                                 " – wird auf 2 Bildschirme verteilt")
            if s["wahl_offen"]:
                tasten = sorted(w["taste"] for w in s["wahl"])
                if tasten != ["A", "C"]:
                    fehler.append(f"{s['wo']}: Wahl braucht genau eine A- und eine C-Zeile")
                s["wahl"].sort(key=lambda w: w["taste"])
                for w in s["wahl"]:
                    if w["ziel"] not in index:
                        fehler.append(f"{w['wo']}: Sprungziel {w['ziel']} gibt es nicht")
                    w["ziel_i"] = index.get(w["ziel"], 0)
                s["weiter_i"] = None
            elif s["ende"]:
                s["weiter_i"] = None
            elif s["weiter"]:
                if s["weiter"] not in index:
                    fehler.append(f"{s['wo']}: weiter: {s['weiter']} gibt es nicht")
                s["weiter_i"] = index.get(s["weiter"])
            else:
                s["weiter_i"] = i + 1 if i + 1 < len(seiten) else None
        # erreichbar?
        gesehen, offen = set(), [0]
        while offen:
            i = offen.pop()
            if i is None or i in gesehen:
                continue
            gesehen.add(i)
            s = seiten[i]
            offen += [w.get("ziel_i") for w in s["wahl"]] + [s.get("weiter_i")]
        for i, s in enumerate(seiten):
            if i not in gesehen:
                warnungen.append(f"{s['wo']}: Seite {s['id']} wird nie erreicht")
        # Frage und Merksatz
        f = kap["frage"]
        if f is None:
            fehler.append(f"{kname}: ### frage fehlt")
        else:
            f["text"] = " ".join(f["text"])
            richtig = [b for ok, b in f["bilder"] if ok]
            falsch = [b for ok, b in f["bilder"] if not ok]
            if len(richtig) != 1 or len(falsch) != 2:
                fehler.append(f"{f['wo']}: Frage braucht 1× „+ bild“ und 2× „- bild“")
        if not kap["merksatz"]:
            fehler.append(f"{kname}: ### merksatz fehlt")
        else:
            kap["merksatz"] = " ".join(kap["merksatz"])

    return {"titel": titel, "kapitel": kapitel, "datei": datei.name, "schatz": schatz}


BEDUERFNISSE = ["hunger", "laune", "snack", "muede", "schmutzig", "krank"]
WUNSCH_WARN = 40


def zeilen(dateien):
    """(Datei, Zeilennummer, Zeile) aus allen vorhandenen Dateien nacheinander."""
    for datei in dateien:
        if datei.exists():
            for nr, roh in enumerate(datei.read_text(encoding="utf-8").splitlines(), 1):
                yield datei, nr, roh


def lies_wuensche(dateien, fehler, warnungen):
    """content/wuensche.md (+ figuren/<id>/content/wuensche.md): Gruppen (## hunger …) mit
    Wünschen (### Text, + / - Bilder) und ## saetze mit „- Text“-Zeilen."""
    wuensche, saetze = [], []
    gruppe, wunsch, vorige = None, None, None
    for datei, nr, roh in zeilen(dateien):
        if datei != vorige:  # neue Datei: Gruppe beginnt von vorn
            gruppe, wunsch, vorige = None, None, datei
        z = roh.strip()
        wo = f"{datei.name}:{nr}"
        if z.startswith("## "):
            name = z[3:].strip().lower()
            gruppe = name if name in BEDUERFNISSE or name == "saetze" else None
            wunsch = None
            continue
        if gruppe is None or not z:
            continue
        if gruppe == "saetze":
            if z.startswith("- "):
                saetze.append(bereinigen(z[2:].strip(), wo, fehler))
            continue
        if z.startswith("### "):
            wunsch = {"text": bereinigen(z[4:].strip(), wo, fehler), "gruppe": gruppe,
                      "bilder": [], "wo": wo}
            wuensche.append(wunsch)
            if wunsch["text"].startswith("{kind}"):
                fehler.append(f"{wo}: Wunsch darf nicht mit {{kind}} anfangen (ohne Kindernamen "
                              "bliebe der Satz ohne Anfang)")
            if len(platzhalter_fuellen(wunsch["text"])) > WUNSCH_WARN:
                warnungen.append(f"{wo}: Wunsch ist lang ({len(wunsch['text'])} Zeichen) – "
                                 "über den Bildern ist nur Platz für 2 Zeilen")
            continue
        m = re.match(r"^([+-])\s*([\w-]+)$", z)
        if m and wunsch is not None:
            wunsch["bilder"].append((m.group(1) == "+", m.group(2)))
    for w in wuensche:
        if sorted(ok for ok, _ in w["bilder"]) != [False, False, True]:
            fehler.append(f"{w['wo']}: Wunsch braucht 1× „+ bild“ und 2× „- bild“")
    for g in BEDUERFNISSE:
        if not any(w["gruppe"] == g for w in wuensche):
            warnungen.append(f"wuensche.md: keine Wünsche für „{g}“")
    return wuensche, saetze


WORT_WARN = 30


def lies_woerter(dateien, bilder, fehler, warnungen):
    """content/woerter.md (+ figuren/<id>/content/woerter.md): ## stufe N, darunter
    „- Text = bild“ oder „- Text = bild | f1, f2“."""
    woerter = []
    stufe, vorige = None, None
    for datei, nr, roh in zeilen(dateien):
        if datei != vorige:
            stufe, vorige = None, datei
        z = roh.strip()
        wo = f"{datei.name}:{nr}"
        if z.startswith("## "):
            m = re.match(r"^## stufe (\d+)$", z, re.I)
            stufe = int(m.group(1)) if m else None
            if m and not 1 <= stufe <= 9:
                fehler.append(f"{wo}: Stufe {stufe} gibt es nicht (1–9)")
                stufe = None
            continue
        if stufe is None or not z.startswith("- "):
            continue
        m = re.match(r"^- (.+?)\s*=\s*([\w-]+)\s*(?:\|\s*([\w-]+)\s*,\s*([\w-]+))?\s*$", z)
        if not m:
            fehler.append(f"{wo}: Zeile nicht verstanden (Format: „- Text = bild“): {z}")
            continue
        text = bereinigen(m.group(1).strip(), wo, fehler)
        ids = [m.group(2)] + [x for x in (m.group(3), m.group(4)) if x]
        fehlen = [b for b in ids if bild_name(b) not in bilder]
        if fehlen:
            warnungen.append(f"{wo}: „{text}“ weggelassen – Bild fehlt noch: {', '.join(fehlen)}")
            continue
        if len(text) > WORT_WARN:
            warnungen.append(f"{wo}: „{text}“ ist lang ({len(text)} Zeichen) – über den Bildern "
                             "ist nur Platz für 2 Zeilen")
        if len(ids) == 3 and len({bild_name(b) for b in ids}) != 3:
            fehler.append(f"{wo}: die drei Bilder müssen verschieden sein")
        woerter.append({"text": text, "bild": ids[0], "falsch": ids[1:], "stufe": stufe, "wo": wo})
    for st in sorted({w["stufe"] for w in woerter}):
        verschieden = {bild_name(w["bild"]) for w in woerter if w["stufe"] == st}
        if len(verschieden) < 3:
            fehler.append(f"woerter.md: Stufe {st} braucht mindestens 3 verschiedene Bilder")
    stufen = sorted({w["stufe"] for w in woerter})
    if stufen and stufen != list(range(1, len(stufen) + 1)):
        fehler.append(f"woerter.md: Stufen müssen bei 1 anfangen und lückenlos sein ({stufen})")
    return woerter


def erzeuge(abenteuer, bilder, warnungen, wuensche=(), saetze=(), woerter=(), zusammen=()):
    fehlende = set()

    def bild_ref(bid):
        if bid is None:
            return "nullptr"
        name = bild_name(bid)
        if name not in bilder:
            fehlende.add(bid)
            return "&sprites::BILD_FEHLT"
        return f"&sprites::{name}"

    out = ['// ERZEUGT von tools/make_content.py aus content/ – nicht von Hand ändern!',
           '// Texte ändern: die .md-Dateien in content/ bearbeiten, dann `pio run`.',
           '#pragma once', '#include "inhalte.h"', '#include "sprites.h"', '']
    if zusammen:  # zusammengesetzte Bilder (## bilder in woerter.md) als echte Sprites
        out += ['// Zusammengesetzte Bilder aus content/woerter.md (## bilder)', 'namespace sprites {']
        for sname, w, h, zeilen in zusammen:
            daten = []
            for zeile in zeilen:
                for i in range(0, w, 8):
                    b = 0
                    for bit, v in enumerate(zeile[i:i + 8]):
                        if v:
                            b |= 0x80 >> bit
                    daten.append(b)
            arr = sname.lower() + "_bits"
            out.append(f"const unsigned char {arr}[] PROGMEM = {{")
            for i in range(0, len(daten), 16):
                out.append("  " + ", ".join(f"0x{b:02x}" for b in daten[i:i + 16]) + ",")
            out.append("};")
            out.append(f"const Sprite {sname} = {{{arr}, {w}, {h}}};")
        out += ['}  // namespace sprites', '']
    out += ['namespace inhalte {', 'namespace daten {', '']
    ab_eintraege = []
    for ai, ab in enumerate(abenteuer):
        kap_eintraege = []
        for kap in ab["kapitel"]:
            p = f"a{ai}k{kap['nr']}"
            zeilen = []
            for s in kap["seiten"]:
                if s["wahl"] and len(s["wahl"]) == 2:
                    wahl = "{" + ", ".join(
                        f"{{{c_string(w['text'])}, {w['ziel_i']}}}" for w in s["wahl"]) + "}"
                    n_wahl = 2
                else:
                    wahl = "{}"
                    n_wahl = 0
                weiter = s["weiter_i"] if s["weiter_i"] is not None else "ENDE"
                zeilen.append(f"    {{{c_string(s['text'])}, {bild_ref(s['bild'])}, {weiter}, "
                              f"{n_wahl}, {wahl}}},  // {s['id']}")
            out.append(f"const Seite {p}_seiten[] = {{")
            out += zeilen
            out.append("};")
            f = kap["frage"] or {"text": "", "bilder": []}
            bilder3 = [b for _, b in f["bilder"]][:3] + [None] * (3 - len(f["bilder"][:3]))
            richtig = next((i for i, (ok, _) in enumerate(f["bilder"]) if ok), 0)
            frage = (f"{{{c_string(f['text'])}, {{{', '.join(bild_ref(b) for b in bilder3)}}}, "
                     f"{richtig}}}")
            kap_eintraege.append(
                f"    {{{c_string(bereinigen_titel(kap['titel']))}, {p}_seiten, "
                f"{len(kap['seiten'])}, {frage}, {c_string(kap['merksatz'] or '')}}},")
        out.append(f"const Kapitel a{ai}_kapitel[] = {{")
        out += kap_eintraege
        out.append("};")
        out.append("")
        test = "true" if ab.get("test") else "false"
        schatz = c_string(bereinigen_titel(ab.get("schatz", "")))
        ab_eintraege.append(f"    {{{c_string(ab['titel'])}, a{ai}_kapitel, {len(ab['kapitel'])}, {test}, "
                            f"{schatz}}},"
                            f"  // {ab['datei']}")
    out.append("const Abenteuer abenteuer[] = {")
    out += ab_eintraege
    out.append("};")
    out.append(f"constexpr uint8_t ABENTEUER_ANZAHL = {len(abenteuer)};")
    out.append("")
    out.append("// Wünsche aus content/wuensche.md (Spieldesign 7.1)")
    out.append("const Wunsch wuensche[] = {")
    for w in wuensche:
        b = [bid for _, bid in w["bilder"]][:3]
        b += [None] * (3 - len(b))
        richtig = next((i for i, (ok, _) in enumerate(w["bilder"]) if ok), 0)
        gruppe = w["gruppe"].capitalize()
        out.append(f"    {{{c_string(w['text'])}, Beduerfnis::{gruppe}, "
                   f"{{{', '.join(bild_ref(x) for x in b)}}}, {richtig}}},")
    out.append("};")
    out.append(f"constexpr uint8_t WUNSCH_ANZAHL = {len(wuensche)};")
    out.append("const char* const saetze[] = {")
    out += [f"    {c_string(s)}," for s in saetze] or ['    "",']
    out.append("};")
    out.append(f"constexpr uint8_t SATZ_ANZAHL = {len(saetze)};")
    out.append("")
    out.append("// „Was passt?“ aus content/woerter.md (Spieldesign 7.3)")
    out.append("const Wort woerter[] = {")
    for w in woerter:
        f = [bild_ref(x) for x in w["falsch"]] or ["nullptr", "nullptr"]
        out.append(f"    {{{c_string(w['text'])}, {bild_ref(w['bild'])}, {{{', '.join(f)}}}, "
                   f"{w['stufe']}}},")
    if not woerter:
        out.append("    {\"\", &sprites::BILD_FEHLT, {nullptr, nullptr}, 0},")
    out.append("};")
    out.append(f"constexpr uint8_t WORT_ANZAHL = {len(woerter)};")
    out.append(f"constexpr uint8_t WORT_MAX_STUFE = {max((w['stufe'] for w in woerter), default=0)};")
    out += ["", "}  // namespace daten", "}  // namespace inhalte", ""]
    if fehlende:
        warnungen.append(f"{len(fehlende)} Bilder fehlen noch (Platzhalter „?“): "
                         + ", ".join(sorted(fehlende)))
    return "\n".join(out)


def bereinigen_titel(t):
    f = []
    return bereinigen(t, "Titel", f)


def main():
    fehler, warnungen = [], []
    # Echte Abenteuer zuerst (Reihenfolge = Dateiname), Test-Kapitel aus content/test/ dahinter
    dateien = sorted((CONTENT / "abenteuer").glob("*.md"))
    tests = sorted((CONTENT / "test").glob("*.md"))
    abenteuer = [lies_abenteuer(d, fehler, warnungen) for d in dateien]
    abenteuer += [dict(lies_abenteuer(d, fehler, warnungen), test=True) for d in tests]
    figur_inhalte = figur_ordner() / "content"
    wuensche, saetze = lies_wuensche([CONTENT / "wuensche.md", figur_inhalte / "wuensche.md"],
                                     fehler, warnungen)
    bilder = bilder_vorhanden()
    zusammen = lies_zusammengesetzt(CONTENT / "woerter.md", bilder, fehler)
    woerter = lies_woerter([CONTENT / "woerter.md", figur_inhalte / "woerter.md"], bilder, fehler,
                           warnungen)
    code = erzeuge(abenteuer, bilder, warnungen, wuensche, saetze, woerter, zusammen)

    for w in warnungen:
        print(f"  Hinweis: {w}")
    if fehler:
        for f in fehler:
            print(f"  FEHLER: {f}")
        print(f"Inhalte: {len(fehler)} Fehler – bitte in content/ korrigieren.")
        return 1
    seiten = sum(len(k["seiten"]) for a in abenteuer for k in a["kapitel"])
    print(f"Inhalte: {len(abenteuer)} Abenteuer, "
          f"{sum(len(a['kapitel']) for a in abenteuer)} Kapitel, {seiten} Seiten, "
          f"{len(wuensche)} Wünsche, {len(saetze)} Sätze, {len(woerter)} Wörter – ok")
    if "--pruefen" not in sys.argv:
        alt = OUT.read_text(encoding="utf-8") if OUT.exists() else ""
        if alt != code:  # nur bei Änderung schreiben (sonst kompiliert pio jedes Mal neu)
            OUT.write_text(code, encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
