#include "game_state.h"

#include "balance.h"
#include "figur.h"

namespace game {
namespace {

State s;
zeitplan::Ruhe aktuelleRuhe = zeitplan::Ruhe::Keine;  // nicht gespeichert: kommt von der Uhr
bool vollGeschlafen = false;  // siehe ausgeschlafen()

uint8_t plus(uint8_t v, uint8_t d) { return v + d > balance::HERZEN_MAX ? balance::HERZEN_MAX : v + d; }
uint8_t minus(uint8_t v, uint8_t d) { return v < d ? 0 : v - d; }

uint32_t alterMinuten() { return s.alterSekunden / 60; }

void krankWerden(uint8_t gaben) {
  if (s.krank) return;
  s.krank = true;
  s.medizinNoetig = gaben;
}

// Unbeantworteter Ruf: einmal Laune abziehen, danach nicht mehr, bis das Kind reagiert.
void rufAuswerten() {
  if (!s.rufOffen || alterMinuten() - s.letzterRuf < balance::RUF_UNBEANTWORTET_MIN) return;
  s.rufOffen = false;
  if (!s.rufStrafeVerbraucht) {
    s.rufStrafeVerbraucht = true;
    s.laune = minus(s.laune, balance::RUF_UNBEANTWORTET_LAUNE);
  }
}

// Häufchen, Snacks verdauen, Gewicht, krank durch liegen gelassene Häufchen.
void verdauung() {
  if (s.haeufchenInMin > 0 && --s.haeufchenInMin == 0 && s.haeufchen < balance::HAEUFCHEN_MAX) {
    s.haeufchen++;
    s.sauberkeit = minus(s.sauberkeit, balance::HAEUFCHEN_SAUBERKEIT);
  }

  if (s.haeufchen >= balance::KRANK_AB_HAEUFCHEN) {
    if (!s.krank && ++s.haeufchenLiegenMin >= balance::KRANK_NACH_MIN) {
      krankWerden(balance::MEDIZIN_GABEN_HAEUFCHEN);
    }
  } else {
    s.haeufchenLiegenMin = 0;
  }

  if (s.snacks > 0 && ++s.snackMin >= balance::SNACK_ABBAU_MIN) {
    s.snackMin = 0;
    s.snacks--;
  }

  if (s.gewicht > balance::START_GEWICHT && ++s.gewichtMin >= balance::GEWICHT_ABBAU_MIN) {
    s.gewichtMin = 0;
    s.gewicht--;
  }
}

// Eine Minute Spielzeit verrechnen.
void minute() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return;  // wartet aufs Schlüpfen
  // Älter werden (auch im Schlaf): Baby → Kälbchen → Jungkuh → Kuh
  static constexpr uint32_t BIS[] = {0, balance::BABY_BIS_SEK, balance::KIND_BIS_SEK,
                                     balance::JUNG_BIS_SEK};
  if (s.stufe < static_cast<uint8_t>(Stufe::Erwachsen) && s.alterSekunden >= BIS[s.stufe]) {
    s.stufe++;
    s.neueStufe = true;
    if (s.stufe == static_cast<uint8_t>(Stufe::Erwachsen)) s.variante = static_cast<uint8_t>(varianteBerechnen());
  }
  if (aktuelleRuhe == zeitplan::Ruhe::Schule) return;  // im Kindergarten friert alles ein
  if (aktuelleRuhe == zeitplan::Ruhe::Keine) rufAuswerten();  // Ruhezeit kostet keine Laune

  if (s.schlaeft) {
    // Beim Schlafen frieren alle Werte ein, nur die Energie lädt.
    if (s.energie < balance::HERZEN_MAX &&
        ++s.energieMin >= balance::ENERGIE_MIN_PRO_HERZ_SCHLAF) {
      s.energieMin = 0;
      s.energie = plus(s.energie, 1);
      if (s.energie >= balance::HERZEN_MAX && aktuelleRuhe == zeitplan::Ruhe::Keine) {
        vollGeschlafen = true;
      }
    }
    return;
  }
  if (aktuelleRuhe == zeitplan::Ruhe::Nacht) return;  // nachts wach (Licht an): nichts sinkt

  verdauung();

  const bool baby = s.stufe == static_cast<uint8_t>(Stufe::Baby);
  if (++s.hungerMin >= (baby ? balance::HUNGER_MIN_PRO_HERZ_BABY : balance::HUNGER_MIN_PRO_HERZ)) {
    s.hungerMin = 0;
    s.hunger = minus(s.hunger, 1);
  }

  const bool unwohl = s.hunger == 0 || s.haeufchen > 0 || s.krank;
  const uint16_t launeTakt =
      unwohl ? balance::LAUNE_MIN_PRO_HERZ_UNWOHL : balance::LAUNE_MIN_PRO_HERZ;
  if (++s.launeMin >= launeTakt) {
    s.launeMin = 0;
    s.laune = minus(s.laune, 1);
  }

  if (++s.energieMin >=
      (baby ? balance::ENERGIE_MIN_PRO_HERZ_BABY : balance::ENERGIE_MIN_PRO_HERZ)) {
    s.energieMin = 0;
    s.energie = minus(s.energie, 1);
  }
}

}  // namespace

void reset() {
  s = State{};
  s.hunger = balance::START_HUNGER;
  s.laune = balance::START_LAUNE;
  s.energie = balance::START_ENERGIE;
  s.sauberkeit = balance::START_SAUBERKEIT;
  s.gewicht = balance::START_GEWICHT;
  s.letztesKuscheln = UINT32_MAX;  // noch nie
  s.letzterRuf = UINT32_MAX;
  s.lesestufe = 1;
  s.kapitelFrei = 1;  // das erste Kapitel gibt es sofort
  s.rechenstufe = 1;
}

void restore(const State& saved) { s = saved; }

const State& state() { return s; }

uint32_t advance(uint32_t seconds, zeitplan::Ruhe ruhe) {
  aktuelleRuhe = ruhe;
  // Das Alter läuft immer weiter (auch im Schlaf). Die Werte werden in ganzen
  // Minuten verrechnet; angebrochene Sekunden werden aufgehoben. Das Alter wird
  // Minute für Minute mitgezählt, damit z. B. Ruf-Abstände auch bei langen
  // Sprüngen (Deep Sleep, Zeitraffer) zur richtigen Minute passen.
  const uint32_t start = s.alterSekunden;
  const uint32_t rest = s.sekundenRest;
  const uint32_t total = rest + seconds;
  const uint32_t minutes = total / 60;
  s.sekundenRest = total % 60;
  for (uint32_t i = 0; i < minutes; i++) {
    s.alterSekunden = start + (i + 1) * 60 - rest;
    minute();
  }
  s.alterSekunden = start + seconds;
  return minutes;
}

Result mahlzeit() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Result::KeineWirkung;
  if (s.schlaeft) return Result::Schlaeft;
  if (s.hunger >= balance::HERZEN_MAX) return Result::Satt;
  s.hunger = plus(s.hunger, balance::MAHLZEIT_HUNGER);
  s.hungerMin = 0;
  s.pflegepunkte++;
  if (s.haeufchenInMin == 0) {  // nächstes Häufchen in 1–2 h (pseudo-zufällig, ohne Zufallsquelle)
    constexpr uint16_t spanne =
        balance::HAEUFCHEN_NACH_MIN_SPAETESTENS - balance::HAEUFCHEN_NACH_MIN_FRUEHESTENS + 1;
    s.haeufchenInMin = balance::HAEUFCHEN_NACH_MIN_FRUEHESTENS + (alterMinuten() * 37) % spanne;
  }
  return Result::Ok;
}

Result snack() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Result::KeineWirkung;
  if (s.schlaeft) return Result::Schlaeft;
  s.laune = plus(s.laune, balance::SNACK_LAUNE);
  s.launeMin = 0;
  s.gewicht = s.gewicht + balance::SNACK_GEWICHT > balance::GEWICHT_MAX
                  ? balance::GEWICHT_MAX
                  : s.gewicht + balance::SNACK_GEWICHT;
  s.gewichtMin = 0;
  if (s.snacks < 255) s.snacks++;
  s.punkteSnacks++;
  s.snackMin = 0;
  if (!s.krank && s.snacks >= balance::SNACKS_KRANK) {
    krankWerden(balance::MEDIZIN_GABEN_SNACKS);
    return Result::Krank;
  }
  return Result::Ok;
}

Result kuscheln() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Result::KeineWirkung;
  if (s.schlaeft) return Result::Schlaeft;
  const uint32_t jetzt = alterMinuten();
  if (s.letztesKuscheln != UINT32_MAX &&
      jetzt - s.letztesKuscheln < balance::KUSCHELN_PAUSE_MIN) {
    return Result::KeineWirkung;  // Animation ja, Laune nein
  }
  s.letztesKuscheln = jetzt;
  s.laune = plus(s.laune, balance::KUSCHELN_LAUNE);
  s.launeMin = 0;
  s.pflegepunkte++;
  s.punkteKuscheln++;
  return Result::Ok;
}

Result putzen() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Result::KeineWirkung;
  if (s.haeufchen == 0 && s.sauberkeit >= balance::HERZEN_MAX) return Result::KeineWirkung;
  s.haeufchen = 0;
  s.haeufchenLiegenMin = 0;
  s.sauberkeit = balance::HERZEN_MAX;
  s.pflegepunkte++;
  return Result::Ok;
}

Result medizin() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Result::KeineWirkung;
  if (s.schlaeft) return Result::Schlaeft;
  if (!s.krank) return Result::KeineWirkung;
  if (s.medizinNoetig > 1) {
    s.medizinNoetig--;
    return Result::Ok;  // hilft schon etwas, noch eine Gabe nötig
  }
  s.pflegepunkte++;
  s.krank = false;
  s.medizinNoetig = 0;
  s.snacks = 0;
  s.haeufchenLiegenMin = 0;
  return Result::Geheilt;
}

zeitplan::Ruhe ruhe() { return aktuelleRuhe; }

void einschlafen() {
  if (s.schlaeft) return;
  s.schlaeft = true;
  s.energieMin = 0;
}

void aufwachen() {
  if (!s.schlaeft) return;
  s.schlaeft = false;
  s.energieMin = 0;
}

bool ausgeschlafen() {
  const bool b = vollGeschlafen && s.schlaeft;
  vollGeschlafen = false;
  return b;
}

bool ritualMoeglich() {
  return s.stufe >= static_cast<uint8_t>(Stufe::Kind) && !s.schlaeft &&
         aktuelleRuhe == zeitplan::Ruhe::Keine;
}

bool ritualErledigt(uint16_t heute) { return s.ritualTag == heute; }

Result ritual(uint16_t heute) {
  if (!ritualMoeglich() || ritualErledigt(heute)) return Result::KeineWirkung;
  s.ritualSerie = s.ritualTag + 1 == heute && s.ritualSerie < 255 ? s.ritualSerie + 1 : 1;
  s.ritualTag = heute;
  if (s.produkte < 65535) s.produkte++;
  s.laune = plus(s.laune, balance::RITUAL_LAUNE);
  s.launeMin = 0;
  s.pflegepunkte++;
  if (!s.belohnung && s.ritualSerie >= balance::RITUAL_SERIE_BELOHNUNG) {
    s.belohnung = true;
    return Result::Belohnung;
  }
  return Result::Ok;
}

void ritualVergessen(uint16_t heute) {
  if (s.stufe < static_cast<uint8_t>(Stufe::Kind)) return;
  if (ritualErledigt(heute) || s.vergessenTag == heute) return;
  s.vergessenTag = heute;
  s.ritualSerie = 0;
  s.laune = minus(s.laune, balance::RITUAL_VERGESSEN_LAUNE);
}

bool bimmelnFaellig(uint16_t heute) {
  return ritualMoeglich() && !ritualErledigt(heute) && s.gebimmeltTag != heute;
}

void bimmelnMerken(uint16_t heute) { s.gebimmeltTag = heute; }

void freude() {
  s.laune = plus(s.laune, 1);
  s.launeMin = 0;
  s.pflegepunkte++;
}

void wunschBonus() {
  if (s.sterne < balance::STERNE_MAX) s.sterne++;
  s.punkteLesen++;
}

Result spielenMoeglich() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Result::KeineWirkung;
  if (s.schlaeft) return Result::Schlaeft;
  if (s.energie == 0) return Result::Muede;
  return Result::Ok;
}

namespace {
// Was jedes Spiel bewirkt: Sterne (mind. SPIEL_MIN_STERNE), Laune +, Energie −, etwas schlanker
uint16_t spielWirkung(uint32_t neu) {
  if (neu < balance::SPIEL_MIN_STERNE) neu = balance::SPIEL_MIN_STERNE;
  const uint32_t summe = s.sterne + neu;
  s.sterne = summe > balance::STERNE_MAX ? balance::STERNE_MAX : static_cast<uint16_t>(summe);
  s.laune = plus(s.laune, balance::SPIEL_LAUNE);
  s.launeMin = 0;
  if (++s.spieleOhneEnergie >= balance::SPIELE_PRO_ENERGIE) {  // jedes 2. Spiel macht müde
    s.spieleOhneEnergie = 0;
    s.energie = minus(s.energie, balance::SPIEL_ENERGIE);
    s.energieMin = 0;
  }
  if (s.gewicht >= balance::START_GEWICHT + balance::SPIEL_GEWICHT) s.gewicht -= balance::SPIEL_GEWICHT;
  s.pflegepunkte++;
  s.punkteSpiele++;
  return static_cast<uint16_t>(neu);
}
}  // namespace

SpielErgebnis spielBeenden(Spiel spiel, uint16_t punkte, uint8_t sternePro, uint16_t teiler) {
  SpielErgebnis e{};
  e.sterne = spielWirkung(static_cast<uint32_t>(punkte) * sternePro / (teiler ? teiler : 1));
  const uint8_t i = static_cast<uint8_t>(spiel);
  if (i < 8 && punkte > s.rekord[i]) {
    e.rekord = s.rekord[i] > 0 || punkte > 0;  // erster Versuch mit 0 ist kein Rekord
    s.rekord[i] = punkte;
  }
  return e;
}

SpielErgebnis spielBeendenBestzeit(Spiel spiel, uint16_t sterne, uint16_t bestzeitMs) {
  SpielErgebnis e{};
  e.sterne = spielWirkung(sterne);
  const uint8_t i = static_cast<uint8_t>(spiel);
  if (i < 8 && bestzeitMs > 0 && (s.rekord[i] == 0 || bestzeitMs < s.rekord[i])) {
    e.rekord = true;
    s.rekord[i] = bestzeitMs;
  }
  return e;
}

uint8_t lesestufe() { return s.lesestufe < 1 ? 1 : s.lesestufe; }

void lesestufeSetzen(uint8_t stufe) {
  s.lesestufe = stufe < 1 ? 1 : stufe;
  s.guteRunden = 0;
}

bool wasPasstRunde(uint8_t richtige, uint8_t maxStufe) {
  s.punkteLesen++;  // Lesen zählt (auch) für die Forscherkuh
  if (richtige < balance::WP_AUFSTIEG_AB) return false;
  if (s.guteRunden < 255) s.guteRunden++;
  if (s.guteRunden < balance::WP_AUFSTIEG_RUNDEN || lesestufe() >= maxStufe) return false;
  lesestufeSetzen(lesestufe() + 1);
  return true;
}

bool kapitelFreischalten(uint16_t heute, uint8_t kapitelAnzahl) {
  if (heute == 0 || heute == s.freiTag) return false;
  if (s.freiTag == 0) {  // erster Tag mit Uhr: nur merken, das erste Kapitel ist schon frei
    s.freiTag = heute;
    return false;
  }
  if (s.kapitelFrei >= kapitelAnzahl || kapitelWartend() >= balance::LESEN_MAX_WARTEND) return false;
  s.kapitelFrei++;
  s.freiTag = heute;
  return true;
}

uint8_t kapitelWartend() {
  return s.kapitelFrei > s.kapitelGelesen ? s.kapitelFrei - s.kapitelGelesen : 0;
}

KapitelErgebnis kapitelGeschafft(bool ersterVersuch, uint8_t kapitelAnzahl) {
  KapitelErgebnis e{};
  e.sterne = ersterVersuch ? balance::LESEN_STERNE_RICHTIG : balance::LESEN_STERNE_NACHGELESEN;
  const uint32_t summe = s.sterne + e.sterne;
  s.sterne = summe > balance::STERNE_MAX ? balance::STERNE_MAX : static_cast<uint16_t>(summe);
  s.punkteLesen++;
  s.pflegepunkte++;
  s.laune = plus(s.laune, 1);
  s.launeMin = 0;
  if (s.kapitelGelesen < 255) s.kapitelGelesen++;
  if (s.kapitelFrei < s.kapitelGelesen) s.kapitelFrei = s.kapitelGelesen;
  if (s.kapitelGelesen >= kapitelAnzahl) {  // Abenteuer zu Ende: Schatz, nächstes Abenteuer
    e.schatz = true;
    if (s.abenteuerNr < 8) s.schaetze |= 1u << s.abenteuerNr;
    s.abenteuerNr++;
    s.kapitelGelesen = 0;
    s.kapitelFrei = 0;  // das erste Kapitel des nächsten Abenteuers kommt morgen
    s.wahlGemacht = 0;
    s.wahlC = 0;
  }
  return e;
}

void wahlMerken(uint8_t kapitel, bool c) {
  if (kapitel >= 16) return;
  s.wahlGemacht |= 1u << kapitel;
  if (c) {
    s.wahlC |= 1u << kapitel;
  } else {
    s.wahlC &= ~(1u << kapitel);
  }
}

bool forscherhut() { return s.schaetze & 1u; }

static_assert(sizeof(balance::LADEN_PREISE) / sizeof(balance::LADEN_PREISE[0]) ==
                  static_cast<uint8_t>(Ware::Count),
              "LADEN_PREISE passt nicht zu Ware");
static_assert(static_cast<uint8_t>(Ware::Stand) == static_cast<uint8_t>(Leckerei::Count),
              "Leckereien stehen in Ware vorne");

uint16_t preis(Ware w) { return balance::LADEN_PREISE[static_cast<uint8_t>(w)]; }

namespace {
uint8_t& vorratPlatz(Leckerei l) {
  return l == Leckerei::Lolly ? s.lollies : s.vorrat[static_cast<uint8_t>(l)];
}

void sterneDazu(uint16_t n) {
  const uint32_t summe = s.sterne + n;
  s.sterne = summe > balance::STERNE_MAX ? balance::STERNE_MAX : static_cast<uint16_t>(summe);
}
}  // namespace

Result kaufen(Ware w) {
  const uint16_t p = preis(w);
  if (w == Ware::Stand) {  // Flasche gegen Sterne tauschen
    if (s.produkte == 0) return Result::KeineWirkung;
    s.produkte--;
    sterneDazu(p);
    return Result::Ok;
  }
  if (w >= Ware::Wiese) {  // Hintergrund
    const uint8_t h = static_cast<uint8_t>(w) - static_cast<uint8_t>(Ware::Wiese) + 1;
    if (!(s.hintergruende & (1u << h))) {
      if (s.sterne < p) return Result::ZuTeuer;
      s.sterne -= p;
      s.hintergruende |= 1u << h;
    }
    s.hintergrund = h;
    return Result::Ok;
  }
  uint8_t& n = vorratPlatz(static_cast<Leckerei>(w));  // Leckerei
  if (n >= balance::LECKEREI_MAX) return Result::Voll;
  if (s.sterne < p) return Result::ZuTeuer;
  s.sterne -= p;
  n++;
  return Result::Ok;
}

bool hintergrundGekauft(Hintergrund h) {
  return h == Hintergrund::Keiner || (s.hintergruende & (1u << static_cast<uint8_t>(h)));
}

void hintergrundWechseln() {
  constexpr uint8_t N = static_cast<uint8_t>(Hintergrund::Count);
  for (uint8_t i = 1; i <= N; i++) {
    const uint8_t h = (s.hintergrund + i) % N;
    if (hintergrundGekauft(static_cast<Hintergrund>(h))) {
      s.hintergrund = h;
      return;
    }
  }
}

uint8_t vorrat(Leckerei l) { return vorratPlatz(l); }

Result leckereiEssen(Leckerei l) {
  uint8_t& n = vorratPlatz(l);
  if (n == 0 || s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Result::KeineWirkung;
  if (s.schlaeft) return Result::Schlaeft;
  n--;
  if (l == Leckerei::Kuchen) {  // süß: wie ein Snack, nur mehr Freude
    const Result r = snack();
    s.laune = plus(s.laune, balance::KUCHEN_LAUNE - balance::SNACK_LAUNE);
    return r;
  }
  if (l == Leckerei::Lolly) {  // Zuckerschub: Energie, aber doppelt so schlimm wie ein Snack
    s.energie = plus(s.energie, balance::LOLLY_ENERGIE);
    s.energieMin = 0;
    for (uint8_t i = 1; i < balance::LOLLY_SNACKS; i++) {
      if (s.snacks < 255) s.snacks++;  // der Rest zählt snack() unten
    }
    return snack();
  }
  // Möhre und Apfel: gesund, machen etwas satt und froh
  s.hunger = plus(s.hunger, 1);
  s.hungerMin = 0;
  s.laune = plus(s.laune, balance::OBST_LAUNE);
  s.launeMin = 0;
  s.pflegepunkte++;
  return Result::Ok;
}

Stufe stufe() { return static_cast<Stufe>(s.stufe); }

static_assert(sizeof(figur::STUFEN) / sizeof(figur::STUFEN[0]) == static_cast<size_t>(Stufe::Count),
              "figur::STUFEN braucht einen Namen je Stufe");
static_assert(sizeof(figur::VARIANTEN) / sizeof(figur::VARIANTEN[0]) ==
                  static_cast<size_t>(Variante::Count),
              "figur::VARIANTEN braucht einen Namen je Variante");

const char* stufeName(Stufe st) {
  const uint8_t i = static_cast<uint8_t>(st);
  return figur::STUFEN[i < static_cast<uint8_t>(Stufe::Count) ? i : static_cast<uint8_t>(Stufe::Erwachsen)];
}

const char* spielName(Spiel sp) {
  static const char* namen[] = {"Links oder Rechts?", "Was passt?", "Hüpfer", "Melodie-Memory",
                                "Obstregen", "Rechen-Hüpfer", "Schnell-Drücker",
                                "Flatter-Vogel"};
  static_assert(sizeof(namen) / sizeof(namen[0]) == static_cast<size_t>(Spiel::Count),
                "Name für jedes Spiel");
  const uint8_t i = static_cast<uint8_t>(sp);
  return i < static_cast<uint8_t>(Spiel::Count) ? namen[i] : "?";
}

const char* variantenName(Variante v) {
  const uint8_t i = static_cast<uint8_t>(v);
  return figur::VARIANTEN[i < static_cast<uint8_t>(Variante::Count) ? i : 0];
}

Variante variante() { return static_cast<Variante>(s.variante); }

uint8_t rechenstufe() {
  return s.rechenstufe < 1 || s.rechenstufe > RECHENSTUFEN ? 1 : s.rechenstufe;
}

void rechenstufeSetzen(uint8_t stufe) {
  s.rechenstufe = stufe < 1 || stufe > RECHENSTUFEN ? 1 : stufe;
}

const char* rechenstufeName(uint8_t stufe) {
  switch (stufe) {
    case 2: return "Plus bis 20";
    case 3: return "+/- bis 20";
    case 4: return "+/- bis 100";
    case 5: return "Einmaleins";
    case 6: return "Gemischt 100";
    default: return "Plus bis 10";
  }
}

uint8_t ergebnis(const Aufgabe& g) {
  switch (g.art) {
    case Rechenart::Minus: return g.a - g.b;
    case Rechenart::Mal: return g.a * g.b;
    default: return g.a + g.b;
  }
}

namespace {

// Plus mit Ergebnis 2 … max (keine „+ 0“)
void plusAufgabe(Aufgabe& g, uint8_t max, uint32_t (*zufall)(uint32_t)) {
  const uint8_t e = 2 + zufall(max - 1);
  g.a = 1 + zufall(e - 1);
  g.b = e - g.a;
}

// Minus mit Ergebnis ≥ 0
void minusAufgabe(Aufgabe& g, uint8_t max, uint32_t (*zufall)(uint32_t)) {
  g.a = 1 + zufall(max);
  g.b = zufall(g.a + 1);
}

// Bis 100, meistens (2 von 3) mit Zehnerübergang: 47 + 28, 63 − 27
void aufgabe100(Aufgabe& g, bool minus, uint32_t (*zufall)(uint32_t)) {
  const bool uebergang = zufall(3) != 0;
  for (uint8_t versuch = 0; versuch < 100; versuch++) {
    if (minus) {
      g.a = 20 + zufall(81);       // 20 … 100
      g.b = 2 + zufall(g.a - 3);   // 2 … a−2
      if (((g.a % 10) < (g.b % 10)) == uebergang) return;
    } else {
      g.a = 10 + zufall(80);       // 10 … 89
      g.b = 2 + zufall(99 - g.a);  // Ergebnis ≤ 100
      if ((g.a % 10 + g.b % 10 >= 10) == uebergang) return;
    }
  }
}

}  // namespace

Aufgabe aufgabeStellen(uint8_t stufe, uint32_t (*zufall)(uint32_t n)) {
  Aufgabe g{};
  // Rechenart je Stufe
  switch (stufe) {
    case 3: g.art = zufall(2) ? Rechenart::Plus : Rechenart::Minus; break;
    case 4: g.art = zufall(2) ? Rechenart::Plus : Rechenart::Minus; break;
    case 5: g.art = Rechenart::Mal; break;
    case 6: g.art = static_cast<Rechenart>(zufall(3)); break;
    default: g.art = Rechenart::Plus; break;
  }
  if (g.art == Rechenart::Mal) {  // kleines Einmaleins, ohne „× 1“ zu oft
    g.a = 2 + zufall(9);  // 2 … 10
    g.b = 1 + zufall(10); // 1 … 10
    if (zufall(2)) {
      const uint8_t t = g.a;
      g.a = g.b;
      g.b = t;
    }
  } else if (stufe >= 4) {
    aufgabe100(g, g.art == Rechenart::Minus, zufall);
  } else if (g.art == Rechenart::Minus) {
    minusAufgabe(g, 20, zufall);
  } else {
    plusAufgabe(g, stufe >= 2 ? 20 : 10, zufall);
  }
  const int e = ergebnis(g);

  // Falsche Antworten, wie man sich typisch verrechnet:
  // klein ±1…3 · bis 100 auch ±10 (Zehner vergessen) · Mal: eine Reihe daneben (±a, ±b)
  uint8_t falsch[2] = {0, 0};
  uint8_t n = 0;
  for (uint8_t versuch = 0; n < 2 && versuch < 100; versuch++) {
    int abstand = 1 + zufall(3);
    if (g.art == Rechenart::Mal && zufall(3) != 0) {
      abstand = zufall(2) ? g.a : g.b;
    } else if (stufe >= 4 && zufall(3) == 0) {
      abstand = 10;
    }
    const int z = e + (zufall(2) ? abstand : -abstand);
    if (abstand == 0 || z < 0 || z > 255 || z == e || (n == 1 && z == falsch[0])) continue;
    falsch[n++] = static_cast<uint8_t>(z);
  }
  if (n < 2) {  // kommt praktisch nie vor
    falsch[0] = e + 1;
    falsch[1] = e + 2;
  }
  g.richtig = zufall(3);
  for (uint8_t i = 0, f = 0; i < 3; i++) g.antworten[i] = i == g.richtig ? e : falsch[f++];
  return g;
}

// Wofür gab es die meisten Punkte? Bei Gleichstand gewinnt die frühere in dieser Liste.
Variante varianteBerechnen() {
  const struct {
    uint16_t punkte;
    Variante v;
  } kandidaten[] = {{s.punkteLesen, Variante::Forscher},
                    {s.punkteSpiele, Variante::Sport},
                    {s.punkteKuscheln, Variante::Kuschel},
                    {s.punkteSnacks, Variante::Vielfrass}};
  Variante beste = Variante::Kuschel;  // ohne Punkte: Kuschelkuh
  uint16_t max = 0;
  for (const auto& k : kandidaten) {
    if (k.punkte > max) {
      max = k.punkte;
      beste = k.v;
    }
  }
  return beste;
}

bool schluepfBereit() {
  return s.stufe == static_cast<uint8_t>(Stufe::Ei) &&
         s.alterSekunden >= balance::EI_SEK;
}

void schluepfen() {
  if (s.stufe != static_cast<uint8_t>(Stufe::Ei)) return;
  s.stufe = static_cast<uint8_t>(Stufe::Baby);
  s.neueStufe = true;
  // Zähler neu starten, damit das Baby nicht sofort Hunger bekommt
  s.hungerMin = s.launeMin = s.energieMin = 0;
}

void entwicklungGezeigt() { s.neueStufe = false; }

void lichtUmschalten() {
  s.schlaeft = !s.schlaeft;
  s.energieMin = 0;
}

uint8_t wertMax(Wert w) {
  return w == Wert::Stufe ? static_cast<uint8_t>(Stufe::Count) - 1 : balance::HERZEN_MAX;
}

uint8_t wert(Wert w) {
  switch (w) {
    case Wert::Stufe: return s.stufe;
    case Wert::Hunger: return s.hunger;
    case Wert::Laune: return s.laune;
    case Wert::Energie: return s.energie;
    default: return s.sauberkeit;
  }
}

void wertSetzen(Wert w, uint8_t herzen) {
  if (herzen > wertMax(w)) herzen = wertMax(w);
  switch (w) {
    case Wert::Stufe:  // zum Testen: Animation der neuen Stufe zeigen (Heuballen schlüpft gleich)
      s.stufe = herzen;
      // Die Stufe folgt dem Alter (minute()): Alter auf den Anfang der Stufe setzen, sonst
      // wächst die Figur gleich wieder bis zur Stufe, die zu ihrem Alter passt.
      {
        // Heuballen: gleich schlüpfbereit (zum Testen der Schlüpf-Animation)
        static constexpr uint32_t AB[] = {balance::EI_SEK, balance::EI_SEK, balance::BABY_BIS_SEK,
                                          balance::KIND_BIS_SEK, balance::JUNG_BIS_SEK};
        s.alterSekunden = AB[herzen];
        s.sekundenRest = 0;
        s.letzterRuf = UINT32_MAX;       // hängen an der Alters-Uhr
        s.letztesKuscheln = UINT32_MAX;
      }
      s.neueStufe = herzen != static_cast<uint8_t>(Stufe::Ei);
      s.variante = herzen == static_cast<uint8_t>(Stufe::Erwachsen)
                       ? static_cast<uint8_t>(varianteBerechnen())
                       : static_cast<uint8_t>(Variante::Keine);
      break;
    case Wert::Hunger: s.hunger = herzen; s.hungerMin = 0; break;
    case Wert::Laune: s.laune = herzen; s.launeMin = 0; break;
    case Wert::Energie: s.energie = herzen; s.energieMin = 0; break;
    default: s.sauberkeit = herzen; break;
  }
}

Mood mood() {
  if (s.stufe == static_cast<uint8_t>(Stufe::Ei)) return Mood::Ei;
  if (aktuelleRuhe == zeitplan::Ruhe::Schule) return Mood::Kindergarten;
  if (s.schlaeft) return Mood::Schlaeft;
  if (s.krank) return Mood::Krank;
  if (s.hunger == 0) return Mood::Hungrig;
  if (s.energie == 0) return Mood::Muede;
  if (s.laune == 0) return Mood::Traurig;
  if (s.sauberkeit == 0) return Mood::Schmutzig;
  if (s.hunger >= 2 && s.laune >= 2 && s.energie >= 2 && s.sauberkeit >= 2) return Mood::Froehlich;
  return Mood::Normal;
}

bool brauchtHilfe() {
  if (aktuelleRuhe != zeitplan::Ruhe::Keine) return false;  // Ruhezeit: nie rufen
  const Mood m = mood();
  return m != Mood::Froehlich && m != Mood::Normal && m != Mood::Schlaeft &&
         m != Mood::Kindergarten && m != Mood::Ei;
}

bool rufFaellig() {
  if (!brauchtHilfe()) return false;
  return s.letzterRuf == UINT32_MAX ||
         alterMinuten() - s.letzterRuf >= balance::RUF_ABSTAND_MIN;
}

void rufMerken() {
  s.letzterRuf = alterMinuten();
  s.rufOffen = true;
}

void rufBeantwortet() {
  s.rufOffen = false;
  s.rufStrafeVerbraucht = false;
}

uint32_t alterTage() { return s.alterSekunden / 86400; }

}  // namespace game
