#include "spiel_lr.h"

#include <Arduino.h>

#include "balance.h"
#include "melodies.h"
#include "sound.h"

namespace spiel_lr {
namespace {

Zustand z;
bool laeuft = false;

void phase(Phase p) {
  z.phase = p;
  z.phaseStart = millis();
}

}  // namespace

void start() {
  z = Zustand{};
  z.runde = 1;
  laeuft = true;
  phase(Phase::Raten);
}

void taste(bool links) {
  if (z.phase != Phase::Raten) return;
  z.tippLinks = links;
  z.figurLinks = esp_random() & 1;  // echter Zufall aus dem Funk-Rauschen des ESP32
  const bool treffer = z.tippLinks == z.figurLinks;
  if (treffer) {
    z.treffer++;
    z.trefferBits |= 1u << (z.runde - 1);
    sound::beep(melodies::TREFFER_FREQ, melodies::TREFFER_MS);
  } else {
    sound::play(melodies::NEIN);
  }
  phase(Phase::Zeigen);
}

bool update(uint32_t now) {
  if (!laeuft) return false;
  if (z.phase == Phase::Zeigen && now - z.phaseStart >= balance::LR_ZEIGEN_MS) {
    if (z.runde < balance::LR_RUNDEN) {
      z.runde++;
      phase(Phase::Raten);
    } else {  // vorbei: Sterne gibt es sofort, auch wenn danach das Display ausgeht
      z.ergebnis = game::spielBeenden(game::Spiel::LinksRechts, z.treffer,
                                      balance::LR_STERNE_PRO_TREFFER);
      sound::play(z.ergebnis.rekord                       ? melodies::FANFARE
                  : z.treffer >= balance::LR_JUBEL_AB ? melodies::JUBEL
                                                          : melodies::NAJA);
      Serial.printf("Links/Rechts: %u von %u, +%u Sterne%s\n", z.treffer, balance::LR_RUNDEN,
                    z.ergebnis.sterne, z.ergebnis.rekord ? ", Rekord!" : "");
      phase(Phase::Ende);
    }
  }
  return true;
}

void weiter() {
  if (z.phase == Phase::Ende) laeuft = false;
}

const Zustand& zustand() { return z; }

}  // namespace spiel_lr
