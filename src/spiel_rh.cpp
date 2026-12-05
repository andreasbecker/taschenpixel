#include "spiel_rh.h"

#include <Arduino.h>

#include "balance.h"
#include "melodies.h"
#include "sound.h"

namespace spiel_rh {
namespace {

Zustand z;
bool laeuft = false;

uint32_t zufall(uint32_t n) { return n ? esp_random() % n : 0; }

void phase(Phase p, uint32_t now) {
  z.phase = p;
  z.phaseStart = now;
}

void neueAufgabe(uint32_t now) {
  game::Aufgabe a;
  do {  // nicht zweimal hintereinander dieselbe Aufgabe
    a = game::aufgabeStellen(z.stufe, zufall);
  } while (z.nr > 1 && a.a == z.aufgabe.a && a.b == z.aufgabe.b && a.art == z.aufgabe.art);
  z.aufgabe = a;
  phase(Phase::Rechnen, now);
}

}  // namespace

void start(uint32_t now) {
  z = Zustand{};
  z.stufe = game::rechenstufe();
  z.nr = 1;
  laeuft = true;
  neueAufgabe(now);
  Serial.printf("Rechen-Hüpfer: %s\n", game::rechenstufeName(z.stufe));
}

void taste(uint8_t pos, uint32_t now) {
  if (z.phase != Phase::Rechnen || pos > 2) return;
  z.gewaehlt = pos;
  if (pos == z.aufgabe.richtig) {
    z.richtige++;
    sound::play(melodies::JUBEL);
  } else {
    sound::play(melodies::NEIN);
  }
  phase(Phase::Zeigen, now);
}

bool update(uint32_t now) {
  if (!laeuft) return false;
  if (z.phase != Phase::Zeigen) return true;
  const bool richtig = z.gewaehlt == z.aufgabe.richtig;
  if (static_cast<int32_t>(now - z.phaseStart) <
      static_cast<int32_t>(richtig ? balance::RH_RICHTIG_MS : balance::RH_FALSCH_MS)) {
    return true;
  }
  if (z.nr < balance::RH_AUFGABEN) {
    z.nr++;
    neueAufgabe(now);
    return true;
  }
  z.ergebnis = game::spielBeenden(game::Spiel::RechenHuepfer, z.richtige,
                                  balance::RH_STERNE_PRO_RICHTIG);
  sound::play(z.ergebnis.rekord                       ? melodies::FANFARE
              : z.richtige >= balance::RH_JUBEL_AB ? melodies::JUBEL
                                                       : melodies::NAJA);
  Serial.printf("Rechen-Hüpfer: %u von %u, +%u Sterne\n", z.richtige, balance::RH_AUFGABEN,
                z.ergebnis.sterne);
  phase(Phase::Ende, now);
  return true;
}

void weiter() {
  if (z.phase == Phase::Ende) laeuft = false;
}

const Zustand& zustand() { return z; }

}  // namespace spiel_rh
