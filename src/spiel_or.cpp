#include "spiel_or.h"

#include <Arduino.h>

#include "balance.h"
#include "melodies.h"
#include "sound.h"

namespace spiel_or {
namespace {

Zustand z;
bool laeuft = false;
uint32_t letzterSchritt = 0;
uint32_t naechstesTeil = 0;  // millis()

void phase(Phase p, uint32_t now) {
  z.phase = p;
  z.phaseStart = now;
}

// 0 am Anfang … 1 am Ende der Spielzeit
float fortschritt(uint32_t now) {
  const float f = static_cast<float>(now - z.phaseStart) / balance::OR_DAUER_MS;
  return f > 1.0f ? 1.0f : f;
}

void teilFallenLassen(uint32_t now) {
  for (Teil& t : z.teile) {
    if (t.aktiv) continue;
    t.aktiv = true;
    const uint32_t r = esp_random() % 100;
    t.art = r < balance::OR_STEIN_PROZENT ? Art::Stein : static_cast<Art>(esp_random() % 3);
    t.x = esp_random() % (128 - 8);
    t.y = 9 - 8;  // kommt unter der Kopfzeile herein
    break;
  }
  const float f = fortschritt(now);
  naechstesTeil = now + balance::OR_ABSTAND_START_MS -
                  static_cast<uint32_t>(f * (balance::OR_ABSTAND_START_MS - balance::OR_ABSTAND_ENDE_MS));
}

bool gefangen(const Teil& t) {
  const float fx = z.figurX + FANG_X, fy = FIGUR_Y + FANG_Y;
  return t.x < fx + FANG_B && fx < t.x + 8 && t.y < fy + FANG_H && fy < t.y + 8;
}

void beenden(uint32_t now) {
  z.ergebnis = game::spielBeenden(game::Spiel::Obstregen, z.obst, 1, balance::OR_OBST_PRO_STERN);
  sound::play(z.ergebnis.rekord                    ? melodies::FANFARE
              : z.obst >= balance::OR_JUBEL_AB ? melodies::JUBEL
                                                   : melodies::NAJA);
  Serial.printf("Obstregen: %u Obst, +%u Sterne%s\n", z.obst, z.ergebnis.sterne,
                z.ergebnis.rekord ? ", Rekord!" : "");
  phase(Phase::Ende, now);
}

}  // namespace

void start(uint32_t now) {
  z = Zustand{};
  z.figurX = (128 - 32) / 2;
  laeuft = true;
  letzterSchritt = now;
  phase(Phase::Start, now);
}

uint32_t restMs(uint32_t now) {
  if (z.phase == Phase::Start) return balance::OR_DAUER_MS;
  if (z.phase != Phase::Laufen) return 0;
  const uint32_t t = now - z.phaseStart;
  return t >= balance::OR_DAUER_MS ? 0 : balance::OR_DAUER_MS - t;
}

bool update(uint32_t now, bool links, bool rechts) {
  if (!laeuft) return false;
  float dt = static_cast<int32_t>(now - letzterSchritt) / 1000.0f;
  letzterSchritt = now;
  if (dt < 0) dt = 0;
  if (dt > 0.1f) dt = 0.1f;

  if (z.phase == Phase::Start) {
    if (static_cast<int32_t>(now - z.phaseStart) >= static_cast<int32_t>(balance::OR_START_MS)) {
      phase(Phase::Laufen, now);
      naechstesTeil = now;
    }
    return true;
  }
  if (z.phase != Phase::Laufen) return true;
  if (restMs(now) == 0) {
    beenden(now);
    return true;
  }

  // Die Figur laufen lassen (benommen: steht still)
  if (static_cast<int32_t>(now - z.benommenBis) >= 0 && links != rechts) {
    z.blick = links ? -1 : 1;
    z.figurX += z.blick * balance::OR_LAUF_TEMPO * dt;
    if (z.figurX < 0) z.figurX = 0;
    if (z.figurX > FIGUR_X_MAX) z.figurX = FIGUR_X_MAX;
  }

  if (static_cast<int32_t>(now - naechstesTeil) >= 0) teilFallenLassen(now);

  const float fall = balance::OR_FALL_START +
                     fortschritt(now) * (balance::OR_FALL_ENDE - balance::OR_FALL_START);
  for (Teil& t : z.teile) {
    if (!t.aktiv) continue;
    t.y += fall * dt;
    if (gefangen(t)) {
      t.aktiv = false;
      if (t.art == Art::Stein) {
        if (static_cast<int32_t>(now - z.benommenBis) >= 0) {  // nicht zweimal hintereinander
          if (z.obst > 0) z.obst--;
          z.benommenBis = now + balance::OR_BENOMMEN_MS;
          sound::play(melodies::NEIN);
        }
      } else {
        z.obst++;
        z.gefangenBis = now + 300;
        sound::beep(melodies::TREFFER_FREQ, 60);
      }
    } else if (t.y > 64) {
      t.aktiv = false;  // auf den Boden gefallen
    }
  }
  return true;
}

void weiter() {
  if (z.phase == Phase::Ende) laeuft = false;
}

const Zustand& zustand() { return z; }

}  // namespace spiel_or
