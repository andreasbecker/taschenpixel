#include "spiel_sd.h"

#include <Arduino.h>

#include "balance.h"
#include "melodies.h"
#include "sound.h"

namespace spiel_sd {
namespace {

Zustand z;
bool laeuft = false;

void phase(Phase p, uint32_t now) {
  z.phase = p;
  z.phaseStart = now;
}

void rundeStarten(uint32_t now) {
  phase(Phase::Warten, now);
  z.jetztUm = now + balance::SD_WARTEN_MIN_MS +
              esp_random() % (balance::SD_WARTEN_MAX_MS - balance::SD_WARTEN_MIN_MS);
}

uint8_t sterneFuer(uint16_t ms) {
  for (uint8_t i = 0; i < 3; i++) {
    if (ms < balance::SD_STERNE_MS[i]) return 3 - i;
  }
  return 0;
}

}  // namespace

void start(uint32_t now) {
  z = Zustand{};
  z.runde = 1;
  laeuft = true;
  phase(Phase::Erklaerung, now);
}

void los(uint32_t now) {
  if (z.phase == Phase::Erklaerung) rundeStarten(now);
}

void druecken(uint32_t now) {
  if (z.phase == Phase::Warten) {  // zu früh!
    phase(Phase::ZuFrueh, now);
    sound::play(melodies::NAJA);
    return;
  }
  if (z.phase != Phase::Jetzt) return;
  const int32_t ms = static_cast<int32_t>(now - z.jetztUm);
  z.zeitMs = ms < 0 ? 0 : static_cast<uint16_t>(ms);
  const uint8_t st = sterneFuer(z.zeitMs);
  z.ergebnisse[z.runde - 1] = st;
  z.sterne += st;
  if (z.bestzeit == 0 || z.zeitMs < z.bestzeit) z.bestzeit = z.zeitMs;
  if (st >= 2) {
    sound::play(melodies::JUBEL);
  } else {
    sound::beep(melodies::TREFFER_FREQ, melodies::TREFFER_MS);
  }
  phase(Phase::Treffer, now);
}

bool update(uint32_t now) {
  if (!laeuft) return false;
  const int32_t t = static_cast<int32_t>(now - z.phaseStart);
  switch (z.phase) {
    case Phase::Warten:
      if (static_cast<int32_t>(now - z.jetztUm) >= 0) {
        phase(Phase::Jetzt, z.jetztUm);
        sound::beep(melodies::TREFFER_FREQ, 120);
      }
      break;
    case Phase::Jetzt:
      if (t >= static_cast<int32_t>(balance::SD_ZU_LANGSAM_MS)) {
        phase(Phase::ZuLangsam, now);
        sound::play(melodies::NEIN);
      }
      break;
    case Phase::Treffer:
    case Phase::ZuFrueh:
    case Phase::ZuLangsam:
      if (t >= static_cast<int32_t>(balance::SD_ZEIGEN_MS)) {
        if (z.runde < balance::SD_RUNDEN) {
          z.runde++;
          rundeStarten(now);
        } else {
          z.ergebnis = game::spielBeendenBestzeit(game::Spiel::SchnellDruecker, z.sterne, z.bestzeit);
          sound::play(z.ergebnis.rekord                    ? melodies::FANFARE
                      : z.sterne >= balance::SD_JUBEL_AB ? melodies::JUBEL
                                                         : melodies::NAJA);
          Serial.printf("Schnell-Drücker: Bestzeit %u ms, +%u Sterne%s\n", z.bestzeit,
                        z.ergebnis.sterne, z.ergebnis.rekord ? ", Rekord!" : "");
          phase(Phase::Ende, now);
        }
      }
      break;
    case Phase::Erklaerung:
    case Phase::Ende:
      break;
  }
  return true;
}

void weiter() {
  if (z.phase == Phase::Ende) laeuft = false;
}

const Zustand& zustand() { return z; }

}  // namespace spiel_sd
