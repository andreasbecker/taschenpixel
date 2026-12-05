#include "app.h"

#include <Arduino.h>

#include "balance.h"
#include "display.h"
#include "figur.h"
#include "game_state.h"
#include "inhalte.h"
#include "input.h"
#include "melodies.h"
#include "sound.h"
#include "spiel_lr.h"
#include "spiel_mm.h"
#include "spiel_or.h"
#include "spiel_rh.h"
#include "spiel_sd.h"
#include "spiel_fv.h"
#include "spiel_hu.h"
#include "spiel_wp.h"
#include "storage.h"
#include "uhr.h"
#include "web.h"
#include "wlan.h"

namespace app {
namespace {

View v;
uint32_t animEnd = 0;          // millis(), bis wann eine Einmal-Animation läuft
uint32_t lastInput = 0;        // millis() des letzten Tastendrucks

// Zeitraffer-Stufe überlebt den Deep Sleep (RTC-Speicher), nach Kaltstart wieder ×1.
RTC_DATA_ATTR uint8_t zeitrafferStufe = 0;

// Zuletzt gültige Ruhezeit, um Übergänge (einschlafen/aufwachen) zu erkennen.
// Im RTC-Speicher, damit ein Übergang im Deep Sleep beim Aufwachen nachgeholt wird.
RTC_DATA_ATTR zeitplan::Ruhe letzteRuhe = zeitplan::Ruhe::Keine;
uint32_t bTaktMs = 0;  // Dauerfeuer beim Halten von B im Zeit-Editor

void klick() { sound::beep(melodies::PIEP_FREQ, 40); }

void startAnim(Anim a, uint32_t ms) {
  v.anim = a;
  v.animStart = millis();
  animEnd = v.animStart + ms;
}

void nein() {
  sound::play(melodies::NEIN);
  startAnim(Anim::Kopfschuetteln, balance::ANIM_KOPFSCHUETTELN_MS);
}

void essen(Essen wahl) {
  v.screen = Screen::Main;  // Animation auf dem Hauptbildschirm zeigen
  v.essenArt = wahl;
  if (wahl >= Essen::Moehre) {  // Leckerei aus dem Vorrat
    const auto l = static_cast<game::Leckerei>(static_cast<uint8_t>(wahl) -
                                               static_cast<uint8_t>(Essen::Moehre));
    switch (game::leckereiEssen(l)) {
      case game::Result::Ok:
        sound::play(melodies::ESSEN);
        startAnim(Anim::Snack, balance::ANIM_ESSEN_MS);
        break;
      case game::Result::Krank:  // Kuchen oder Lolly war einer zu viel
        sound::play(melodies::TRAURIG);
        startAnim(Anim::Snack, balance::ANIM_ESSEN_MS);
        break;
      default:
        nein();
        break;
    }
    return;
  }
  if (wahl == Essen::Mahlzeit) {
    if (game::mahlzeit() == game::Result::Ok) {
      sound::play(melodies::ESSEN);
      startAnim(Anim::Essen, balance::ANIM_ESSEN_MS);
    } else {
      nein();  // satt oder schläft
    }
    return;
  }
  switch (game::snack()) {
    case game::Result::Ok:
      sound::play(melodies::ESSEN);
      startAnim(Anim::Snack, balance::ANIM_ESSEN_MS);
      break;
    case game::Result::Krank:  // einer zu viel: Bauchweh
      sound::play(melodies::TRAURIG);
      startAnim(Anim::Snack, balance::ANIM_ESSEN_MS);
      break;
    default:
      nein();
      break;
  }
}

// ---------------------------------------------------------------- Melken
uint16_t heute() { return uhr::tagNummer(uhr::jetzt()); }

void ritualStarten() {
  v.screen = Screen::Ritual;
  v.ritualDruecke = 0;
  v.ritualLetzte = 255;
  klick();
}

void ritualFertig() {
  const game::Result r = game::ritual(heute());
  v.screen = Screen::Main;
  v.ritualFaellig = false;
  v.neueBelohnung = r == game::Result::Belohnung;
  sound::play(v.neueBelohnung ? melodies::ENTWICKLUNG : melodies::JUBEL);
  startAnim(Anim::Ritual, balance::ANIM_RITUAL_MS);
  Serial.printf("%s erledigt! %u Ertrag, Serie %u%s\n", figur::RITUAL, game::state().produkte,
                game::state().ritualSerie, v.neueBelohnung ? ", Belohnung!" : "");
}

void ritualDruck(uint8_t hand) {  // 0 = A, 2 = C: abwechselnd drücken füllt den Eimer
  if (hand == v.ritualLetzte) return;  // gleiche Hand zweimal: nichts passiert, kein Fehler
  v.ritualLetzte = hand;
  v.ritualDruecke++;
  v.plitschZeit = millis();
  sound::beep(hand == 0 ? melodies::PLITSCH_A : melodies::PLITSCH_C, melodies::PLITSCH_MS);
  if (v.ritualDruecke >= balance::RITUAL_DRUECKE) ritualFertig();
}

// ---------------------------------------------------------------- Lesen
// Verlauf der gelesenen Seiten, damit C (zurück) auch nach Sprüngen und Wahlen stimmt.
// Alles in RTC_DATA_ATTR: Geht das Display beim Lesen aus und die Figur in den Deep Sleep,
// liest das Kind nach dem Wecken an derselben Stelle weiter (Strom weg/RESET → vergessen).
RTC_DATA_ATTR uint16_t verlauf[48];
RTC_DATA_ATTR uint8_t verlaufN = 0;
RTC_DATA_ATTR Screen lesenZurueck = Screen::Main;  // wohin nach dem Lesen
RTC_DATA_ATTR bool leseAktiv = false;              // gerade wird gelesen (Lesen/LeseFrage)
RTC_DATA_ATTR Screen leseScreen = Screen::Lesen;
RTC_DATA_ATTR LeseStand leseGemerkt{};

void lesenStarten(uint8_t abenteuer, uint8_t kapitel, Screen zurueck, bool mitFrage = false,
                  bool nochmal = false) {
  v.lesen = LeseStand{abenteuer, kapitel, LESEN_TITEL, 0, mitFrage, nochmal, {0, 1, 2}, 0};
  verlaufN = 0;
  lesenZurueck = zurueck;
  v.screen = Screen::Lesen;
  klick();
}

const inhalte::Kapitel& leseKapitel() {
  return inhalte::abenteuer(v.lesen.abenteuer).kapitel[v.lesen.kapitel];
}

void geheZuSeite(uint16_t ziel) {
  if (verlaufN < sizeof(verlauf) / sizeof(verlauf[0])) verlauf[verlaufN++] = v.lesen.seite;
  v.lesen.seite = ziel;
  v.lesen.teil = 0;
}

void lesenWeiter() {
  LeseStand& l = v.lesen;
  if (l.seite == LESEN_TITEL) {
    l.seite = 0;
    l.teil = 0;
    return;
  }
  const inhalte::Seite& s = leseKapitel().seiten[l.seite];
  if (l.teil + 1 < display::leseTeile(s)) {
    l.teil++;
  } else if (s.weiter == inhalte::ENDE) {
    geheZuSeite(LESEN_ENDE);
  } else {
    geheZuSeite(s.weiter);
  }
}

void lesenZurueckBlaettern() {
  LeseStand& l = v.lesen;
  if (l.seite != LESEN_TITEL && l.seite != LESEN_ENDE && l.teil > 0) {
    l.teil--;
  } else if (verlaufN > 0) {
    l.seite = verlauf[--verlaufN];
    l.teil = l.seite < LESEN_TITEL ? display::leseTeile(leseKapitel().seiten[l.seite]) - 1 : 0;
  } else {
    l.seite = LESEN_TITEL;
    l.teil = 0;
  }
}

// Verständnisfrage am Kapitelende: Bilder zufällig auf A/B/C
void frageStellen() {
  LeseStand& l = v.lesen;
  if (l.frageFalsch == 0) {  // nach dem Nachlesen bleibt die Reihenfolge gleich
    for (uint8_t i = 0; i < 3; i++) l.reihe[i] = i;
    for (uint8_t i = 2; i > 0; i--) {
      const uint8_t j = esp_random() % (i + 1);
      const uint8_t t = l.reihe[i];
      l.reihe[i] = l.reihe[j];
      l.reihe[j] = t;
    }
  }
  v.frageHinweisBis = 0;
  v.screen = Screen::LeseFrage;
}

void lesenTaste(input::Button b) {
  LeseStand& l = v.lesen;
  if (l.seite == LESEN_ENDE && l.mitFrage) {  // „Gleich kommt eine Frage“: A → Frage, C → zurück
    if (b == input::Button::A) {
      frageStellen();
    } else if (b == input::Button::C) {
      lesenZurueckBlaettern();
    } else {
      return;
    }
    klick();
    return;
  }
  if (l.seite == LESEN_ENDE || (l.seite == LESEN_TITEL && b == input::Button::C)) {
    v.screen = lesenZurueck;  // fertig bzw. gleich wieder raus
    klick();
    return;
  }
  if (l.seite != LESEN_TITEL) {
    const inhalte::Seite& s = leseKapitel().seiten[l.seite];
    const bool wahlBildschirm = s.wahlAnzahl == 2 && l.teil + 1 >= display::leseTeile(s);
    if (wahlBildschirm) {  // A / C wählen, B blättert zurück
      if (b == input::Button::B) {
        lesenZurueckBlaettern();
      } else {
        geheZuSeite(s.wahl[b == input::Button::A ? 0 : 1].ziel);
        if (l.mitFrage && !l.nochmal) game::wahlMerken(l.kapitel, b == input::Button::C);
        Serial.printf("Lesen: Wahl %s\n", b == input::Button::A ? "A" : "C");
      }
      klick();
      return;
    }
  }
  if (b == input::Button::A) {
    lesenWeiter();
  } else if (b == input::Button::C) {
    lesenZurueckBlaettern();
  } else {
    return;  // B: auf normalen Seiten ohne Funktion
  }
  klick();
}

// ---------------------------------------------------------------- Wünsche
// Passt dieser Wunsch zu dem, was die Figur gerade braucht?
bool wunschPasst(inhalte::Beduerfnis b, game::Mood m) {
  using B = inhalte::Beduerfnis;
  switch (m) {
    case game::Mood::Hungrig: return b == B::Hunger;
    case game::Mood::Traurig: return b == B::Laune || b == B::Snack;
    case game::Mood::Muede: return b == B::Muede;
    case game::Mood::Schmutzig: return b == B::Schmutzig;
    case game::Mood::Krank: return b == B::Krank;
    default: return false;
  }
}

uint8_t wunschWaehlen() {
  uint8_t passend[32], n = 0;
  const game::Mood m = game::mood();
  for (uint8_t i = 0; i < inhalte::wunschAnzahl() && n < 32; i++) {
    if (wunschPasst(inhalte::wunsch(i).beduerfnis, m)) passend[n++] = i;
  }
  return n == 0 ? KEIN_WUNSCH : passend[esp_random() % n];
}

void wunschOeffnen() {
  v.screen = Screen::Wunsch;
  v.wunschFalsch = 0;
  // Bilder zufällig auf A/B/C verteilen
  uint8_t pos[3] = {0, 1, 2};
  for (uint8_t i = 2; i > 0; i--) {
    const uint8_t j = esp_random() % (i + 1);
    const uint8_t tmp = pos[i];
    pos[i] = pos[j];
    pos[j] = tmp;
  }
  for (uint8_t i = 0; i < 3; i++) v.wunschPos[i] = pos[i];
  klick();
}

void wunschErfuellen() {
  using B = inhalte::Beduerfnis;
  const inhalte::Wunsch& w = inhalte::wunsch(v.wunsch);
  v.wunsch = KEIN_WUNSCH;
  v.screen = Screen::Main;
  game::wunschBonus();
  const sound::Melody* melodie = &melodies::JUBEL;
  switch (w.beduerfnis) {
    case B::Hunger:
      game::mahlzeit();
      startAnim(Anim::Essen, balance::ANIM_ESSEN_MS);
      break;
    case B::Snack:
      game::snack();
      startAnim(Anim::Snack, balance::ANIM_ESSEN_MS);
      break;
    case B::Laune:
      game::freude();
      startAnim(Anim::Kuscheln, balance::ANIM_KUSCHELN_MS);
      break;
    case B::Muede:
      game::einschlafen();
      melodie = &melodies::SCHLAF;
      v.anim = Anim::Stimmung;
      break;
    case B::Schmutzig:
      v.putzHaeufchen = game::state().haeufchen;
      game::putzen();
      startAnim(Anim::Putzen, balance::ANIM_PUTZEN_MS);
      break;
    case B::Krank:
      game::medizin();
      startAnim(Anim::Medizin, balance::ANIM_MEDIZIN_MS);
      break;
  }
  sound::play(*melodie);
  Serial.printf("Wunsch erfüllt: %s (+1 Stern)\n", w.text);
}

void wunschTaste(uint8_t position) {
  if (v.wunschFalsch & (1u << position)) return;  // schon probiert
  if (v.wunschPos[position] == inhalte::wunsch(v.wunsch).richtig) {
    wunschErfuellen();
  } else {
    v.wunschFalsch |= 1u << position;  // Kopfschütteln, nochmal – kein Abzug
    sound::play(melodies::NEIN);
  }
}

// ---------------------------------------------------------------- Buch (Abenteuer)
bool abenteuerDa() { return game::state().abenteuerNr < inhalte::echteAbenteuer(); }

void frageTaste(uint8_t pos) {
  LeseStand& l = v.lesen;
  if (v.frageHinweisBis != 0 || (l.frageFalsch & (1u << pos))) return;
  const inhalte::Kapitel& k = inhalte::abenteuer(l.abenteuer).kapitel[l.kapitel];
  if (l.reihe[pos] != k.frage.richtig) {
    l.frageFalsch |= 1u << pos;
    v.frageHinweisBis = millis() + balance::LESEN_FALSCH_MS;  // dann zurück zum Nachlesen
    sound::play(melodies::NEIN);
    return;
  }
  v.kapitelSterne = 0;
  v.kapitelSchatz = false;
  if (!l.nochmal) {
    const game::KapitelErgebnis e =
        game::kapitelGeschafft(l.frageFalsch == 0, inhalte::abenteuer(l.abenteuer).anzahl);
    v.kapitelSterne = e.sterne;
    v.kapitelSchatz = e.schatz;
    Serial.printf("Kapitel %u geschafft: +%u Sterne%s\n", l.kapitel + 1, e.sterne,
                  e.schatz ? ", Schatz!" : "");
  }
  sound::play(v.kapitelSchatz ? melodies::FANFARE : melodies::JUBEL);
  v.screen = Screen::Merksatz;
}

uint8_t gelesenImAbenteuer(uint8_t a) {
  const game::State& s = game::state();
  if (a < s.abenteuerNr) return inhalte::abenteuer(a).anzahl;
  return a == s.abenteuerNr && abenteuerDa() ? s.kapitelGelesen : 0;
}

void buchAusfuehren(BuchItem item) {
  const game::State& s = game::state();
  switch (item) {
    case BuchItem::Lesen:
      if (!abenteuerDa() || game::kapitelWartend() == 0) {
        nein();  // „Morgen geht's weiter“ bzw. alles gelesen
        return;
      }
      lesenStarten(s.abenteuerNr, s.kapitelGelesen, Screen::Buch, true);
      return;
    case BuchItem::Nochmal:
      if (gelesenAnzahl() == 0) {
        nein();
        return;
      }
      v.screen = Screen::BuchListe;
      v.buchListe = gelesenAnzahl() - 1;  // das zuletzt gelesene zuerst
      break;
    default:
      if (gelesenAnzahl() == 0) {
        nein();
        return;
      }
      v.screen = Screen::Forscherbuch;
      v.buchListe = 0;
      break;
  }
  klick();
}

// Neues Kapitel: einmal am Tag nach der Schule (Spieldesign 7.2), die Figur ruft einmal
void abenteuerPruefen(uint32_t now) {
  v.neuesKapitel = abenteuerDa() && game::kapitelWartend() > 0;
  if (!abenteuerDa() || game::stufe() == game::Stufe::Ei || game::state().schlaeft) return;
  if (!uhr::kapitelZeit(uhr::jetzt())) return;
  const uint8_t anzahl = inhalte::abenteuer(game::state().abenteuerNr).anzahl;
  if (!game::kapitelFreischalten(heute(), anzahl)) return;
  v.neuesKapitel = true;
  v.displayOn = true;
  lastInput = now;
  sound::play(melodies::RUF);
  if (v.screen == Screen::Main && v.anim == Anim::Stimmung) {
    v.screen = Screen::Spruch;
    v.spruchText = "Ich habe ein neues Abenteuer erlebt!";
    v.spruchBis = now + balance::SPRUCH_MS;
  }
  Serial.println("Neues Kapitel freigeschaltet");
}

// ---------------------------------------------------------------- Laden
void ladenText(const char* text) {
  v.ladenText = text;
  v.ladenTextBis = millis() + 1500;
}

void ladenKaufen() {
  const auto w = static_cast<game::Ware>(v.ladenItem);
  const bool hintergrundSchonDa =
      w >= game::Ware::Wiese &&
      game::hintergrundGekauft(static_cast<game::Hintergrund>(static_cast<uint8_t>(w) -
                                                              static_cast<uint8_t>(game::Ware::Wiese) + 1));
  switch (game::kaufen(w)) {
    case game::Result::Ok:
      if (w == game::Ware::Stand) {
        ladenText(figur::STAND_DANKE);
        sound::beep(melodies::TREFFER_FREQ, melodies::TREFFER_MS);
      } else if (hintergrundSchonDa) {
        ladenText("Ausgewählt!");
        klick();
      } else {
        ladenText("Gekauft!");
        sound::play(melodies::JUBEL);
      }
      break;
    case game::Result::ZuTeuer: ladenText("Zu wenig Sterne"); nein(); break;
    case game::Result::Voll: ladenText("Vorrat ist voll"); nein(); break;
    default: ladenText(figur::STAND_LEER); nein(); break;  // Stand ohne Ertrag
  }
  v.screen = Screen::Laden;  // nein() schaltet sonst auf die Figur um
}

// ---------------------------------------------------------------- Spielhalle
void hinweisZeigen(const char* text, uint32_t ms) {
  v.hinweis = text;
  v.hinweisBis = millis() + ms;
}

void spielStarten() {
  v.screen = Screen::Main;
  switch (game::spielenMoeglich()) {
    case game::Result::Ok:
      if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::WasPasst) {
        if (!spiel_wp::moeglich()) {  // keine Wörter in content/woerter.md
          nein();
          break;
        }
        spiel_wp::start();
        v.screen = Screen::SpielWP;
      } else if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::FlatterVogel) {
        spiel_fv::start(millis());
        v.screen = Screen::SpielFV;
      } else if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::SchnellDruecker) {
        spiel_sd::start(millis());
        v.screen = Screen::SpielSD;
      } else if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::RechenHuepfer) {
        spiel_rh::start(millis());
        v.screen = Screen::SpielRH;
      } else if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::Obstregen) {
        spiel_or::start(millis());
        v.screen = Screen::SpielOR;
      } else if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::MelodieMemory) {
        spiel_mm::start();
        v.screen = Screen::SpielMM;
      } else if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::Huepfer) {
        spiel_hu::start();
        v.screen = Screen::SpielHU;
      } else {
        spiel_lr::start();
        v.screen = Screen::SpielLR;
      }
      klick();
      break;
    case game::Result::Muede:  // sagen, was hilft
      nein();
      v.screen = Screen::Spruch;
      v.spruchText = "Ich bin müde! Mach das Licht aus oder gib mir einen Lolly.";
      v.spruchBis = millis() + balance::SPRUCH_MS;
      break;
    default:
      nein();
      break;
  }
}

void ausfuehren(MenuItem item) {
  // Im Kindergarten ist die Figur nicht da, im Heuballen noch nicht: nur Status geht
  const game::Mood m = game::mood();
  if ((m == game::Mood::Kindergarten || m == game::Mood::Ei) && item != MenuItem::Status) {
    sound::play(melodies::NEIN);
    return;
  }
  switch (item) {
    case MenuItem::Essen:
      if (v.ritualFaellig) {  // Euter voll: B auf dem ersten Symbol startet das Melken
        ritualStarten();
        break;
      }
      v.screen = Screen::Essen;
      v.essenWahl = 0;
      klick();
      break;

    case MenuItem::Putzen: {
      const uint8_t vorher = game::state().haeufchen;
      if (game::putzen() == game::Result::Ok) {
        v.putzHaeufchen = vorher;
        sound::play(melodies::PUTZEN);
        startAnim(Anim::Putzen, balance::ANIM_PUTZEN_MS);
      } else {
        nein();  // schon sauber
      }
      break;
    }

    case MenuItem::Medizin:
      switch (game::medizin()) {
        case game::Result::Geheilt:
          sound::play(melodies::JUBEL);
          startAnim(Anim::Medizin, balance::ANIM_MEDIZIN_MS);
          break;
        case game::Result::Ok:  // hilft, aber noch nicht ganz gesund
          sound::play(melodies::ESSEN);
          startAnim(Anim::Medizin, balance::ANIM_MEDIZIN_MS);
          break;
        default:
          nein();  // nicht krank (oder schläft): Medizin wirkt nur bei Krankheit
          break;
      }
      break;

    case MenuItem::Spielhalle:
      v.screen = Screen::Spielhalle;
      v.spielItem = 0;
      klick();
      break;

    case MenuItem::Licht:
      game::lichtUmschalten();
      sound::play(game::state().schlaeft ? melodies::SCHLAF : melodies::JUBEL);
      v.anim = Anim::Stimmung;
      break;

    case MenuItem::Status:
      v.screen = Screen::Status;
      v.statusPage = 0;
      klick();
      break;

    case MenuItem::Geschichte:
      v.screen = Screen::Buch;
      v.buchItem = 0;
      klick();
      break;

    case MenuItem::Mehr:
      v.screen = Screen::Mehr;
      v.mehrItem = 0;
      klick();
      break;

    default:
      v.screen = Screen::Bald;
      klick();
      break;
  }
}

// ---------------------------------------------------------------- Zeit-Editor
int16_t feldMin(ZeitArt a, uint8_t f) {
  if (a == ZeitArt::Uhr) return f == 2 || f == 3 ? 1 : f == 4 ? 2025 : 0;
  return 0;
}

int16_t feldMax(const ZeitEditor& z, uint8_t f) {
  if (z.art != ZeitArt::Uhr) return f % 2 == 0 ? 23 : 60 - balance::RUHEZEIT_SCHRITT_MIN;
  switch (f) {
    case 0: return 23;
    case 1: return 59;
    case 2: {  // Tage im Monat
      static const uint8_t tage[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
      const int monat = z.wert[3], jahr = z.wert[4];
      const bool schalt = (jahr % 4 == 0 && jahr % 100 != 0) || jahr % 400 == 0;
      return monat == 2 && schalt ? 29 : tage[monat - 1];
    }
    case 3: return 12;
    default: return 2040;
  }
}

void zeitEditorOeffnen(ZeitArt art) {
  ZeitEditor& z = v.zeit;
  z = ZeitEditor{};
  z.art = art;
  if (art == ZeitArt::Uhr) {
    tm l;
    if (uhr::lokal(uhr::jetzt(), l)) {
      z.wert[0] = l.tm_hour; z.wert[1] = l.tm_min;
      z.wert[2] = l.tm_mday; z.wert[3] = l.tm_mon + 1; z.wert[4] = l.tm_year + 1900;
    } else {  // noch nie gestellt: 12:00 am 1.1.2026 als Startpunkt
      z.wert[0] = 12; z.wert[1] = 0; z.wert[2] = 1; z.wert[3] = 1; z.wert[4] = 2026;
    }
  } else {
    const zeitplan::Plan& p = uhr::plan();
    const bool nacht = art == ZeitArt::Schlafenszeit;
    const uint16_t von = nacht ? p.schlafVon : p.schuleVon;
    const uint16_t bis = nacht ? p.schlafBis : p.schuleBis;
    z.wert[0] = von / 60; z.wert[1] = von % 60; z.wert[2] = bis / 60; z.wert[3] = bis % 60;
  }
  v.screen = Screen::ElternZeit;
}

void zeitFeldPlus() {
  ZeitEditor& z = v.zeit;
  const uint8_t f = z.feld;
  if (f >= zeitFelder(z.art)) return;  // „OK“-Feld
  const int16_t schritt =
      z.art != ZeitArt::Uhr && f % 2 == 1 ? balance::RUHEZEIT_SCHRITT_MIN : 1;
  z.wert[f] += schritt;
  if (z.wert[f] > feldMax(z, f)) z.wert[f] = feldMin(z.art, f);
  if (z.art == ZeitArt::Uhr && z.wert[2] > feldMax(z, 2)) z.wert[2] = feldMax(z, 2);  // 31. → Feb.
}

void zeitSpeichern() {
  const ZeitEditor& z = v.zeit;
  if (z.art == ZeitArt::Uhr) {
    uhr::stellen(z.wert[4], z.wert[3], z.wert[2], z.wert[0], z.wert[1]);
  } else {
    zeitplan::Plan& p = uhr::plan();
    const uint16_t von = z.wert[0] * 60 + z.wert[1], bis = z.wert[2] * 60 + z.wert[3];
    if (z.art == ZeitArt::Schlafenszeit) {
      p.schlafVon = von; p.schlafBis = bis;
    } else {
      p.schuleVon = von; p.schuleBis = bis;
    }
    uhr::planSpeichern();
  }
  sound::play(melodies::JUBEL);
  v.screen = Screen::Eltern;
}

void elternAusfuehren(ElternItem item) {
  switch (item) {
    case ElternItem::Zeitraffer:
      zeitrafferStufe = (zeitrafferStufe + 1) % balance::ZEITRAFFER_ANZAHL;
      Serial.printf("Zeitraffer x%u\n", balance::ZEITRAFFER_STUFEN[zeitrafferStufe]);
      break;
    case ElternItem::Uhrzeit:
    case ElternItem::Schlafenszeit:
    case ElternItem::Schulzeit:
      zeitEditorOeffnen(item == ElternItem::Uhrzeit          ? ZeitArt::Uhr
                        : item == ElternItem::Schlafenszeit ? ZeitArt::Schlafenszeit
                                                          : ZeitArt::Schulzeit);
      break;
    case ElternItem::Schule:  // an ↔ Ferien
      uhr::plan().schuleAn = !uhr::plan().schuleAn;
      uhr::planSpeichern();
      break;
    case ElternItem::Lesestufe: {  // 1 → 2 → … → höchste Stufe in content/woerter.md → 1
      const uint8_t max = inhalte::wortMaxStufe() ? inhalte::wortMaxStufe() : 1;
      game::lesestufeSetzen(game::lesestufe() >= max ? 1 : game::lesestufe() + 1);
      Serial.printf("Lesestufe %u\n", game::lesestufe());
      break;
    }
    case ElternItem::Rechenstufe:  // 1 → 2 → 3 → 1
      game::rechenstufeSetzen(game::rechenstufe() % game::RECHENSTUFEN + 1);
      Serial.printf("Rechenstufe %u\n", game::rechenstufe());
      break;
    case ElternItem::Schriftproben:
      v.screen = Screen::Schriftprobe;
      v.schrift = 0;
      v.probe = 0;
      v.schriftSeit = millis();
      break;
    case ElternItem::Lesetest:  // erstes Test-Abenteuer aus content/test/
      for (uint8_t i = 0; i < inhalte::abenteuerAnzahl(); i++) {
        if (inhalte::abenteuer(i).test) {
          lesenStarten(i, 0, Screen::Eltern);
          return;
        }
      }
      break;
    case ElternItem::Werte:
      v.screen = Screen::ElternWerte;
      v.werteItem = 0;
      break;
    case ElternItem::Info:
      v.screen = Screen::ElternInfo;
      break;
    case ElternItem::Wlan:
      v.screen = Screen::ElternWlan;
      wlan::webAn();
      break;
    default:  // Neues Spiel
      v.screen = Screen::ElternReset;
      v.resetProzent = 0;
      break;
  }
  klick();
}

void neuesSpiel() {
  game::reset();
  storage::save();  // sofort, damit der alte Stand nicht wieder auftaucht
  Serial.println("Eltern-Menü: neues Spiel");
  v.screen = Screen::Main;
  v.menu = 0;
  v.anim = Anim::Stimmung;
  sound::play(melodies::JUBEL);
}

void handle(const input::Event& e) {
  if (e.press == input::Press::Combo) {  // A + C 3 s: Eltern-Menü, von überall
    v.screen = Screen::Eltern;
    v.elternItem = 0;
    sound::play(melodies::RUF);
    return;
  }

  // Lange Drücke gelten überall – außer beim Melken (dort zählt jeder Druck als Hand)
  if (e.press == input::Press::Long && (v.screen == Screen::Ritual || v.screen == Screen::SpielLR ||
                                        v.screen == Screen::SpielWP || v.screen == Screen::SpielHU ||
                                        v.screen == Screen::SpielMM || v.screen == Screen::SpielOR ||
                                        v.screen == Screen::SpielRH || v.screen == Screen::SpielSD ||
                                        v.screen == Screen::SpielFV ||
                                        v.screen == Screen::Wunsch ||
                                        v.screen == Screen::LeseFrage)) {
    return;
  }
  if (e.press == input::Press::Long) {
    if (e.button == input::Button::C) {  // Ton an/aus
      sound::setMuted(!sound::isMuted());
      if (!sound::isMuted()) klick();
    } else if (e.button == input::Button::B && v.screen == Screen::Main) {  // Kuscheln
      const game::Mood m = game::mood();
      if (m == game::Mood::Ei || m == game::Mood::Kindergarten) {
        sound::play(melodies::NEIN);
        return;
      }
      const game::Result r = game::kuscheln();
      if (r == game::Result::Schlaeft) {
        nein();
      } else {
        sound::play(melodies::JUBEL);
        startAnim(Anim::Kuscheln, balance::ANIM_KUSCHELN_MS);
      }
    }
    return;
  }

  switch (v.screen) {
    case Screen::Main:
      if (e.button == input::Button::B && v.wunsch != KEIN_WUNSCH) {  // Sprechblase öffnen
        wunschOeffnen();
        break;
      }
      if (e.button == input::Button::A) {
        v.menu = (v.menu + 1) % MENU_COUNT;
        klick();
      } else if (e.button == input::Button::B) {
        ausfuehren(static_cast<MenuItem>(v.menu));
      } else {  // C: Abbrechen → Auswahl zurück auf das erste Symbol
        v.menu = 0;
        klick();
      }
      break;

    case Screen::Status:
      if (e.button == input::Button::A) {
        v.statusPage = (v.statusPage + 1) % STATUS_PAGES;
        klick();
      } else if (e.button == input::Button::C) {
        v.screen = Screen::Main;
        klick();
      }
      break;

    case Screen::Bald:  // jede Taste: zurück
      v.screen = Screen::Main;
      klick();
      break;

    case Screen::Essen:
      if (e.button == input::Button::A) {  // nächstes, das es gibt
        constexpr uint8_t N = static_cast<uint8_t>(Essen::Count);
        do {
          v.essenWahl = (v.essenWahl + 1) % N;
        } while (!essenDa(static_cast<Essen>(v.essenWahl)));
        klick();
      } else if (e.button == input::Button::B) {
        essen(static_cast<Essen>(v.essenWahl));
      } else {
        v.screen = Screen::Main;
        klick();
      }
      break;

    case Screen::Ritual:
      if (e.button == input::Button::B) {  // zurück, Eimer bleibt stehen
        v.screen = Screen::Main;
        klick();
      } else {
        ritualDruck(e.button == input::Button::A ? 0 : 2);
      }
      break;

    case Screen::Spielhalle:
      if (e.button == input::Button::A) {
        v.spielItem = (v.spielItem + 1) % static_cast<uint8_t>(game::Spiel::Count);
        klick();
      } else if (e.button == input::Button::B) {
        spielStarten();
      } else {
        v.screen = Screen::Main;
        klick();
      }
      break;

    case Screen::SpielLR:
      if (spiel_lr::zustand().phase == spiel_lr::Phase::Ende) {
        spiel_lr::weiter();  // jede Taste: zurück
        v.screen = Screen::Main;
      } else if (e.button == input::Button::A) {
        spiel_lr::taste(true);
      } else if (e.button == input::Button::C) {
        spiel_lr::taste(false);
      }
      break;

    case Screen::SpielFV: {  // Flattern läuft über update() (schon beim Drücken)
      const spiel_fv::Zustand& z = spiel_fv::zustand();
      if (z.phase == spiel_fv::Phase::Erklaerung) {
        if (e.button == input::Button::A) {
          spiel_fv::los(millis());
          klick();
        } else if (e.button == input::Button::C) {  // doch nicht spielen
          v.screen = Screen::Spielhalle;
          klick();
        }
      } else if (z.phase == spiel_fv::Phase::Ende && millis() - z.phaseStart >= 1000) {
        spiel_fv::weiter();
        v.screen = Screen::Main;
      }
      break;
    }

    case Screen::SpielSD: {  // Drücken läuft über update() (Zeit ab dem Herunterdrücken)
      const spiel_sd::Zustand& z = spiel_sd::zustand();
      if (z.phase == spiel_sd::Phase::Erklaerung) {
        if (e.button == input::Button::A) {
          spiel_sd::los(millis());
          klick();
        } else if (e.button == input::Button::C) {  // doch nicht spielen
          v.screen = Screen::Spielhalle;
          klick();
        }
      } else if (z.phase == spiel_sd::Phase::Ende && millis() - z.phaseStart >= 1000) {
        spiel_sd::weiter();
        v.screen = Screen::Main;
      }
      break;
    }

    case Screen::SpielRH:
      if (spiel_rh::zustand().phase == spiel_rh::Phase::Ende) {
        spiel_rh::weiter();  // jede Taste: zurück
        v.screen = Screen::Main;
      } else {
        spiel_rh::taste(e.button == input::Button::A ? 0 : e.button == input::Button::B ? 1 : 2,
                        millis());
      }
      break;

    case Screen::SpielOR: {  // Laufen über update() (gehaltene Tasten)
      const spiel_or::Zustand& z = spiel_or::zustand();
      if (z.phase == spiel_or::Phase::Ende && millis() - z.phaseStart >= 1000) {
        spiel_or::weiter();
        v.screen = Screen::Main;
      }
      break;
    }

    case Screen::SpielMM: {  // Töne laufen über update() (schon beim Drücken)
      const spiel_mm::Zustand& z = spiel_mm::zustand();
      if (z.phase == spiel_mm::Phase::Ende && millis() - z.phaseStart >= 1000) {
        spiel_mm::weiter();
        v.screen = Screen::Main;
      }
      break;
    }

    case Screen::SpielHU: {  // Springen läuft über update() (schon beim Drücken)
      const spiel_hu::Zustand& z = spiel_hu::zustand();
      // Ende: jede Taste zurück – aber nicht der Sprung-Druck, der gerade das letzte Leben kostete
      if (z.phase == spiel_hu::Phase::Ende && millis() - z.phaseStart >= 1000) {
        spiel_hu::weiter();
        v.screen = Screen::Main;
      }
      break;
    }

    case Screen::SpielWP:
      if (spiel_wp::zustand().phase == spiel_wp::Phase::Ende) {
        spiel_wp::weiter();  // jede Taste: zurück
        v.screen = Screen::Main;
      } else {
        spiel_wp::taste(e.button == input::Button::A ? 0 : e.button == input::Button::B ? 1 : 2);
      }
      break;

    case Screen::Mehr:
      if (e.button == input::Button::A) {
        v.mehrItem = (v.mehrItem + 1) % MEHR_COUNT;
        klick();
      } else if (e.button == input::Button::B) {
        switch (static_cast<MehrItem>(v.mehrItem)) {
          case MehrItem::Laden:
            v.screen = Screen::Laden;
            v.ladenItem = 0;
            v.ladenText = nullptr;
            break;
          case MehrItem::Hintergrund:
            game::hintergrundWechseln();
            break;
          default:  // Ton an/aus
            sound::setMuted(!sound::isMuted());
            break;
        }
        klick();
      } else {
        v.screen = Screen::Main;
        klick();
      }
      break;

    case Screen::Laden:
      if (e.button == input::Button::A) {
        v.ladenItem = (v.ladenItem + 1) % static_cast<uint8_t>(game::Ware::Count);
        v.ladenText = nullptr;
        klick();
      } else if (e.button == input::Button::B) {
        ladenKaufen();
      } else {
        v.screen = Screen::Mehr;
        klick();
      }
      break;

    case Screen::Buch:
      if (e.button == input::Button::A) {
        v.buchItem = (v.buchItem + 1) % BUCH_COUNT;
        klick();
      } else if (e.button == input::Button::B) {
        buchAusfuehren(static_cast<BuchItem>(v.buchItem));
      } else {
        v.screen = Screen::Main;
        klick();
      }
      break;

    case Screen::BuchListe:  // A = älteres Kapitel, B = lesen, C = zurück
      if (e.button == input::Button::A) {
        v.buchListe = v.buchListe == 0 ? gelesenAnzahl() - 1 : v.buchListe - 1;
        klick();
      } else if (e.button == input::Button::B) {
        uint8_t a, k;
        gelesen(v.buchListe, a, k);
        lesenStarten(a, k, Screen::BuchListe, true, true);
      } else {
        v.screen = Screen::Buch;
        klick();
      }
      break;

    case Screen::Forscherbuch:  // A = weiter, C = zurück, B = Buch-Menü
      if (e.button == input::Button::A) {
        v.buchListe = (v.buchListe + 1) % gelesenAnzahl();
      } else if (e.button == input::Button::C) {
        v.buchListe = v.buchListe == 0 ? gelesenAnzahl() - 1 : v.buchListe - 1;
      } else {
        v.screen = Screen::Buch;
      }
      klick();
      break;

    case Screen::LeseFrage:
      frageTaste(e.button == input::Button::A ? 0 : e.button == input::Button::B ? 1 : 2);
      break;

    case Screen::Merksatz:  // jede Taste: weiter (Schatz oder zurück)
      if (v.kapitelSchatz) {
        v.screen = Screen::Schatz;
        sound::play(melodies::FANFARE);
      } else {
        v.screen = lesenZurueck;
        klick();
      }
      break;

    case Screen::Schatz:
      v.screen = Screen::Main;  // die Figur mit dem Schatz bewundern
      v.anim = Anim::Stimmung;
      klick();
      break;

    case Screen::Eltern:
      if (e.button == input::Button::A) {
        v.elternItem = (v.elternItem + 1) % ELTERN_COUNT;
        klick();
      } else if (e.button == input::Button::B) {
        elternAusfuehren(static_cast<ElternItem>(v.elternItem));
      } else {
        v.screen = Screen::Main;
        klick();
      }
      break;

    case Screen::ElternWerte:
      if (e.button == input::Button::A) {
        v.werteItem = (v.werteItem + 1) % static_cast<uint8_t>(game::Wert::Count);
      } else if (e.button == input::Button::B) {  // +1 Herz, nach 4 wieder 0
        const game::Wert w = static_cast<game::Wert>(v.werteItem);
        game::wertSetzen(w, (game::wert(w) + 1) % (game::wertMax(w) + 1));
      } else {
        v.screen = Screen::Eltern;
      }
      klick();
      break;

    case Screen::ElternWlan:
      if (e.button == input::Button::C) {
        wlan::webAus();
        v.screen = Screen::Eltern;
      } else if (e.button == input::Button::B && !wlan::webAktiv()) {
        wlan::webAn();  // nochmal versuchen
      }
      klick();
      break;

    case Screen::ElternInfo:
      if (e.button == input::Button::B) {
        wlan::uhrHolen();  // Uhr jetzt per WLAN holen
      } else if (e.button == input::Button::C) {
        v.screen = Screen::Eltern;
      }
      klick();
      break;

    case Screen::ElternZeit:
      if (e.button == input::Button::A) {  // nächstes Feld (zuletzt „OK“)
        v.zeit.feld = (v.zeit.feld + 1) % (zeitFelder(v.zeit.art) + 1);
        klick();
      } else if (e.button == input::Button::B) {
        if (v.zeit.feld == zeitFelder(v.zeit.art)) {
          zeitSpeichern();
        } else {
          zeitFeldPlus();
          klick();
        }
      } else {  // C: abbrechen, nichts ändern
        v.screen = Screen::Eltern;
        klick();
      }
      break;

    case Screen::Lesen:
      lesenTaste(e.button);
      break;

    case Screen::Wunsch:
      wunschTaste(e.button == input::Button::A ? 0 : e.button == input::Button::B ? 1 : 2);
      break;

    case Screen::Spruch:  // jede Taste: weiter
      v.screen = Screen::Main;
      klick();
      break;

    case Screen::Schriftprobe:
      if (e.button == input::Button::A) {  // nächste Schrift
        v.schrift = (v.schrift + 1) % SCHRIFT_ANZAHL;
        v.schriftSeit = millis();
      } else if (e.button == input::Button::B) {  // nächste Beispielseite
        v.probe = (v.probe + 1) % PROBE_ANZAHL;
      } else {
        v.screen = Screen::Eltern;
      }
      klick();
      break;

    case Screen::ElternReset:  // B wird in update() über die Haltedauer geprüft
      if (e.button == input::Button::C) {
        v.screen = Screen::Eltern;
        klick();
      }
      break;
  }
}

// Ruhezeit hat gewechselt: Schlafenszeit beginnt → einschlafen, endet → aufwachen.
void ruheWechsel(zeitplan::Ruhe neu) {
  if (neu == letzteRuhe) return;
  const zeitplan::Ruhe alt = letzteRuhe;
  letzteRuhe = neu;
  if (neu == zeitplan::Ruhe::Nacht) {
    game::einschlafen();
    if (v.displayOn) sound::play(melodies::SCHLAF);
    Serial.printf("Schlafenszeit: %s schläft ein\n", figur::NAME);
  } else if (alt == zeitplan::Ruhe::Nacht || neu == zeitplan::Ruhe::Schule) {
    game::aufwachen();
    Serial.printf(neu == zeitplan::Ruhe::Schule ? "%s geht in den Kindergarten\n"
                                                : "Guten Morgen, %s wacht auf\n",
                  figur::NAME);
  } else {
    Serial.printf("%s ist zurück aus dem Kindergarten\n", figur::NAME);
  }
}

// Verrechnet die echte vergangene Zeit (auch die im Deep Sleep, siehe power).
// Ist die Uhr gestellt, wird minutenweise nachgesehen, welche Ruhezeit galt – so
// zählen z. B. die Stunden einer Nacht im Deep Sleep richtig als Schlafenszeit.
void spielzeit() {
  const uint32_t sekunden = power::vergangeneSekunden();
  if (sekunden == 0) return;
  const uint32_t raffer = balance::ZEITRAFFER_STUFEN[zeitrafferStufe];
  uint32_t minuten = 0;
  if (!uhr::gueltig()) {
    ruheWechsel(zeitplan::Ruhe::Keine);
    minuten = game::advance(sekunden * raffer);
  } else {
    time_t t = uhr::jetzt() - sekunden;
    uint32_t rest = sekunden;
    while (rest > 0) {
      const uint32_t schritt = rest < 60 ? rest : 60;
      t += schritt;
      rest -= schritt;
      const zeitplan::Ruhe r = uhr::ruheBei(t);
      ruheWechsel(r);
      minuten += game::advance(schritt * raffer, r);
      if (uhr::ritualSchluss(t)) game::ritualVergessen(uhr::tagNummer(t));
    }
  }
  if (minuten > 0) {
    const game::State& s = game::state();
    Serial.printf("[Tag %lu, %lus] Hunger %u  Laune %u  Energie %u  Sauber %u  %s\n",
                  static_cast<unsigned long>(game::alterTage()),
                  static_cast<unsigned long>(s.alterSekunden), s.hunger, s.laune, s.energie,
                  s.sauberkeit, s.schlaeft ? "schläft" : "wach");
  }
}

// Schlüpfen und neue Stufen nur zeigen, wenn das Kind zuschaut (Display an, Hauptbildschirm).
void entwicklungPruefen(uint32_t now) {
  if (!v.displayOn || v.screen != Screen::Main || v.anim != Anim::Stimmung) return;
  // Schlüpfen nicht nachts oder in der Schulzeit: dann wartet der Heuballen
  if (game::schluepfBereit() && !game::state().schlaeft &&
      game::ruhe() == zeitplan::Ruhe::Keine) {
    game::schluepfen();
  }
  const game::State& s = game::state();
  if (!s.neueStufe) return;
  const game::Mood m = game::mood();
  if (m == game::Mood::Kindergarten || m == game::Mood::Schlaeft) return;  // später zeigen
  game::entwicklungGezeigt();
  lastInput = now;  // danach noch 30 s zuschauen können
  if (game::stufe() == game::Stufe::Baby) {
    sound::play(melodies::SCHLUEPFEN);
    startAnim(Anim::Schluepfen, balance::ANIM_SCHLUEPFEN_MS);
  } else {
    sound::play(melodies::ENTWICKLUNG);
    startAnim(Anim::Entwicklung, balance::ANIM_ENTWICKLUNG_MS);
  }
  Serial.printf("Neue Stufe: %s\n", game::stufeName(game::stufe()));
}

// Euter voll? Dann Eimer zeigen und einmal am Tag bimmeln (weckt auch das Display).
void ritualPruefen(uint32_t now) {
  const uint16_t tag = heute();
  v.ritualFaellig = tag != 0 && uhr::ritualFenster(uhr::jetzt()) && game::ritualMoeglich() &&
            !game::ritualErledigt(tag);
  if (v.ritualFaellig && game::bimmelnFaellig(tag)) {
    game::bimmelnMerken(tag);
    v.displayOn = true;
    lastInput = now;
    sound::play(melodies::GLOCKE);
    Serial.printf("%s fällig – %s bimmelt\n", figur::RITUAL, figur::NAME);
  }
}

// Tagsüber ausgeschlafen (Energie voll): die Figur wacht von selbst auf und freut sich.
// Ohne Uhr nicht – dann wüsste sie nicht, ob gerade Nacht ist.
void ausgeschlafenPruefen(uint32_t now) {
  if (!game::ausgeschlafen() || !uhr::gueltig()) return;
  game::aufwachen();
  v.displayOn = true;
  lastInput = now;
  if (v.screen == Screen::Main) v.anim = Anim::Stimmung;
  sound::play(melodies::JUBEL);
  Serial.printf("Ausgeschlafen – %s wacht auf\n", figur::NAME);
}

void rufPruefen(uint32_t now) {
  if (!game::brauchtHilfe()) {
    v.ruf = false;
    v.wunsch = KEIN_WUNSCH;  // hat sich erledigt
    if (v.screen == Screen::Wunsch) v.screen = Screen::Main;
    return;
  }
  if (!v.ruf && game::rufFaellig()) {
    v.ruf = true;
    game::rufMerken();
    // Etwa jeder zweite Ruf als Sprechblase mit einem passenden Wunsch
    if (v.wunsch == KEIN_WUNSCH && esp_random() % balance::WUNSCH_JEDER_N_TE_RUF == 0) {
      v.wunsch = wunschWaehlen();
    }
    v.displayOn = true;
    lastInput = now;  // Display bleibt nach dem Ruf 30 s an. Nicht millis(): Ein späterer
                      // Wert als `now` ergäbe unten now - lastInput < 0 → riesige Zahl → aus.
    sound::play(game::state().belohnung ? melodies::GLOCKE : melodies::RUF);
    Serial.println("Ruf!");
  }
}

}  // namespace

void begin(power::Wake wake) {
  v = View{};
  // Beim Timer-Wecken bleibt das Display aus – außer die Figur ruft (rufPruefen).
  v.displayOn = wake != power::Wake::Timer;
  lastInput = v.animStart = millis();
  if (wake == power::Wake::Kaltstart || zeitrafferStufe >= balance::ZEITRAFFER_ANZAHL) {
    zeitrafferStufe = 0;
  }
  v.zeitraffer = balance::ZEITRAFFER_STUFEN[zeitrafferStufe];
  if (wake == power::Wake::Kaltstart) sound::play(melodies::JUBEL);
  v.wunsch = KEIN_WUNSCH;
  if (wake == power::Wake::Taste) game::rufBeantwortet();
  // Beim Lesen eingeschlafen: an derselben Stelle weiter (der Weck-Druck löst nichts aus)
  if (leseAktiv && wake != power::Wake::Kaltstart) {
    v.lesen = leseGemerkt;
    v.screen = leseScreen;
    return;
  }
  // Beim Wecken per Taste sagt die Figur manchmal einen kleinen Satz (wenn es ihr gut geht)
  const game::Mood m = game::mood();
  if (wake == power::Wake::Taste && inhalte::satzAnzahl() > 0 &&
      (m == game::Mood::Froehlich || m == game::Mood::Normal) &&
      esp_random() % balance::SPRUCH_CHANCE_1_ZU == 0) {
    uint8_t s = esp_random() % inhalte::satzAnzahl();
    for (uint8_t versuch = 0; versuch < 8 && inhalte::brauchtKind(inhalte::satz(s)); versuch++) {
      s = esp_random() % inhalte::satzAnzahl();  // Satz braucht den Kindernamen, der fehlt
    }
    if (inhalte::brauchtKind(inhalte::satz(s))) return;
    v.screen = Screen::Spruch;
    v.spruch = s;
    v.spruchBis = millis() + balance::SPRUCH_MS;
  }
}

bool schlafBereit() { return !v.displayOn && !sound::isPlaying() && !input::anyPressed(); }

void update() {
  const uint32_t now = millis();

  input::Event e;
  while (input::poll(e)) {
    lastInput = now;
    game::rufBeantwortet();  // das Kind kümmert sich – auch der erste Druck zählt
    if (!v.displayOn) {  // erster Druck weckt nur das Display
      v.displayOn = true;
      continue;
    }
    v.ruf = false;  // Ruf ist beantwortet, sobald das Kind reagiert
    handle(e);
  }

  spielzeit();
  ausgeschlafenPruefen(now);
  rufPruefen(now);
  entwicklungPruefen(now);
  ritualPruefen(now);
  abenteuerPruefen(now);

  if (v.anim != Anim::Stimmung && static_cast<int32_t>(now - animEnd) >= 0) {
    v.anim = Anim::Stimmung;
    v.animStart = now;
  }

  if (v.screen == Screen::SpielLR) {
    if (!spiel_lr::update(now)) v.screen = Screen::Main;
    if (spiel_lr::zustand().phase == spiel_lr::Phase::Zeigen) lastInput = now;  // nicht mitten drin aus
  }
  if (v.screen == Screen::SpielFV) {
    static bool bVorher = false;  // B gerade heruntergedrückt → flattern
    const bool b = input::isPressed(input::Button::B);
    if (b && !bVorher) spiel_fv::flattern(now);
    bVorher = b;
    if (!spiel_fv::update(now)) v.screen = Screen::Main;
    if (spiel_fv::zustand().phase == spiel_fv::Phase::Fliegen) lastInput = now;
  }
  if (v.screen == Screen::SpielSD) {
    static bool bVorher = false;  // B gerade heruntergedrückt → Zeit stoppen
    const bool b = input::isPressed(input::Button::B);
    if (b && !bVorher) spiel_sd::druecken(now);
    bVorher = b;
    if (!spiel_sd::update(now)) v.screen = Screen::Main;
    if (spiel_sd::zustand().phase != spiel_sd::Phase::Ende &&
        spiel_sd::zustand().phase != spiel_sd::Phase::Erklaerung) {
      lastInput = now;  // während der Runden nicht ausgehen
    }
  }
  if (v.screen == Screen::SpielRH) {
    if (!spiel_rh::update(now)) v.screen = Screen::Main;
    if (spiel_rh::zustand().phase == spiel_rh::Phase::Zeigen) lastInput = now;
  }
  if (v.screen == Screen::SpielOR) {
    if (!spiel_or::update(now, input::isPressed(input::Button::A),
                          input::isPressed(input::Button::C))) {
      v.screen = Screen::Main;
    }
    if (spiel_or::zustand().phase != spiel_or::Phase::Ende) lastInput = now;
  }
  if (v.screen == Screen::SpielMM) {
    static bool vorher[3] = {false, false, false};  // Taste gerade heruntergedrückt → Ton
    for (uint8_t i = 0; i < 3; i++) {
      const bool unten = input::isPressed(static_cast<input::Button>(i));
      if (unten && !vorher[i]) spiel_mm::taste(i, now);
      vorher[i] = unten;
    }
    if (!spiel_mm::update(now)) v.screen = Screen::Main;
    if (spiel_mm::zustand().phase != spiel_mm::Phase::Nachspielen &&
        spiel_mm::zustand().phase != spiel_mm::Phase::Ende) {
      lastInput = now;  // beim Vorspielen nicht ausgehen
    }
  }
  if (v.screen == Screen::SpielHU) {
    static bool bVorher = false;  // B gerade heruntergedrückt → springen
    const bool b = input::isPressed(input::Button::B);
    if (b && !bVorher) spiel_hu::springen();
    bVorher = b;
    if (!spiel_hu::update(now)) v.screen = Screen::Main;
    if (spiel_hu::zustand().phase != spiel_hu::Phase::Ende) lastInput = now;
  }
  if (v.screen == Screen::SpielWP) {
    if (!spiel_wp::update(now)) v.screen = Screen::Main;
    if (spiel_wp::zustand().phase == spiel_wp::Phase::Zeigen) lastInput = now;
  }
  if (v.hinweis && static_cast<int32_t>(now - v.hinweisBis) >= 0) v.hinweis = nullptr;
  // Frage falsch: kurz „Lies nochmal nach!“, dann zurück zur letzten Seite
  if (v.screen == Screen::LeseFrage && v.frageHinweisBis != 0) {
    lastInput = now;
    if (static_cast<int32_t>(now - v.frageHinweisBis) >= 0) {
      v.frageHinweisBis = 0;
      v.screen = Screen::Lesen;
      lesenZurueckBlaettern();  // von „Ende“ auf die letzte Seite
    }
  }
  leseAktiv = v.screen == Screen::Lesen || v.screen == Screen::LeseFrage;
  if (leseAktiv) {
    leseGemerkt = v.lesen;
    leseScreen = v.screen;
  }
  if (v.ladenText && static_cast<int32_t>(now - v.ladenTextBis) >= 0) v.ladenText = nullptr;
  if (v.screen == Screen::Spruch && static_cast<int32_t>(now - v.spruchBis) >= 0) {
    v.screen = Screen::Main;
  }

  // Zeit-Editor: B gedrückt halten zählt schnell hoch (ab „lang“, alle 120 ms)
  if (v.screen == Screen::ElternZeit && v.displayOn) {
    const uint32_t gehalten = input::heldMs(input::Button::B);
    if (gehalten >= balance::LONG_PRESS_MS) {
      lastInput = now;
      if (now - bTaktMs >= 120) {
        bTaktMs = now;
        zeitFeldPlus();
      }
    }
  }

  if (v.screen == Screen::ElternReset) {
    const uint32_t gehalten = input::heldMs(input::Button::B);
    if (gehalten > 0) lastInput = now;  // beim Halten nicht ausgehen
    v.resetProzent = gehalten >= balance::NEUES_SPIEL_HALTEN_MS
                         ? 100
                         : gehalten * 100 / balance::NEUES_SPIEL_HALTEN_MS;
    if (gehalten >= balance::NEUES_SPIEL_HALTEN_MS) neuesSpiel();
  }

  // Webseite: Seitenaufrufe zählen wie Tastendrücke; ohne beides nach WEB_AUS_NACH_MS aus
  if (v.screen == Screen::ElternWlan) {
    const uint32_t anfrage = web::letzteAnfrageMs();
    if (anfrage != 0 && static_cast<int32_t>(anfrage - lastInput) > 0 &&
        static_cast<int32_t>(now - anfrage) >= 0)
      lastInput = anfrage;
  }

  // Display aus nach 30 s ohne Taste – aber nie mitten in einer Animation
  const uint32_t timeout = v.screen == Screen::ElternWlan ? balance::WEB_AUS_NACH_MS :
      v.screen == Screen::Lesen || v.screen == Screen::SpielWP || v.screen == Screen::LeseFrage ||
              v.screen == Screen::SpielRH ||
              v.screen == Screen::Forscherbuch
          ? balance::LESEN_DISPLAY_TIMEOUT_MS : balance::DISPLAY_TIMEOUT_MS;
  if (v.displayOn && v.anim == Anim::Stimmung && now - lastInput >= timeout) {
    v.displayOn = false;
    if (v.screen == Screen::ElternWlan) {  // Webseite ungenutzt → WLAN aus, dann Schlaf
      wlan::webAus();
      v.screen = Screen::Eltern;
    }
  }
  v.stumm = sound::isMuted();
  v.zeitraffer = balance::ZEITRAFFER_STUFEN[zeitrafferStufe];
}

const View& view() { return v; }

void webOeffnen() {
  v.displayOn = true;
  v.screen = Screen::ElternWlan;
  v.elternItem = static_cast<uint8_t>(ElternItem::Wlan);
  lastInput = millis();
  wlan::webAn();
}

bool essenDa(Essen e) {
  if (e < Essen::Moehre) return true;
  return game::vorrat(static_cast<game::Leckerei>(static_cast<uint8_t>(e) -
                                                 static_cast<uint8_t>(Essen::Moehre))) > 0;
}

uint8_t gelesenAnzahl() {
  uint16_t n = 0;
  for (uint8_t a = 0; a < inhalte::echteAbenteuer(); a++) n += gelesenImAbenteuer(a);
  return n > 255 ? 255 : n;
}

void gelesen(uint8_t i, uint8_t& abenteuer, uint8_t& kapitel) {
  abenteuer = kapitel = 0;
  for (uint8_t a = 0; a < inhalte::echteAbenteuer(); a++) {
    const uint8_t n = gelesenImAbenteuer(a);
    if (i < n) {
      abenteuer = a;
      kapitel = i;
      return;
    }
    i -= n;
  }
}

const char* menuName(uint8_t item) {
  static const char* names[MENU_COUNT] = {"Essen",  "Geschichte", "Spielhalle", "Putzen",
                                          "Medizin", "Licht",      "Status",     "Mehr"};
  return item < MENU_COUNT ? names[item] : "?";
}

const char* elternName(uint8_t item) {
  static const char* names[ELTERN_COUNT] = {"Zeitraffer", "Uhrzeit",      "Schlafenszeit",
                                          "Schulzeit",  "Schule",       "Lesestufe",
                                          "Rechenstufe", "Werte setzen",
                                          "Info",       "WLAN an",    "Schriftproben", "Lesetest",
                                          "Neues Spiel"};
  return item < ELTERN_COUNT ? names[item] : "?";
}

}  // namespace app
