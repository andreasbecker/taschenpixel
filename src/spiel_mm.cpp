#include "spiel_mm.h"

#include <Arduino.h>

#include "melodies.h"
#include "sound.h"

namespace spiel_mm {
namespace {

Zustand z;
bool laeuft = false;
uint8_t letzterTon = KEINE;  // beim Vorspielen: welcher Ton zuletzt angestoßen wurde

void phase(Phase p, uint32_t now) {
  z.phase = p;
  z.phaseStart = now;
  z.leuchtet = KEINE;
  letzterTon = KEINE;
}

uint16_t tonMs() {
  const int ms = balance::MM_TON_MS - static_cast<int>(z.laenge) * balance::MM_TON_KUERZER_MS;
  return ms < balance::MM_TON_MIN_MS ? balance::MM_TON_MIN_MS : static_cast<uint16_t>(ms);
}

void tonDazu() { z.folge[z.laenge++] = esp_random() % 3; }

void beenden(uint32_t now) {
  z.ergebnis = game::spielBeenden(game::Spiel::MelodieMemory, z.geschafft,
                                  balance::MM_STERNE_PRO_RUNDE);
  sound::play(z.ergebnis.rekord                         ? melodies::FANFARE
              : z.geschafft >= balance::MM_JUBEL_AB ? melodies::JUBEL
                                                        : melodies::NAJA);
  Serial.printf("Melodie-Memory: %u Runden, +%u Sterne%s\n", z.geschafft, z.ergebnis.sterne,
                z.ergebnis.rekord ? ", Rekord!" : "");
  phase(Phase::Ende, now);
}

}  // namespace

void start() {
  const uint32_t now = millis();
  z = Zustand{};
  laeuft = true;
  tonDazu();
  phase(Phase::Start, now);
}

void taste(uint8_t pos, uint32_t now) {
  if (z.phase != Phase::Nachspielen || pos > 2) return;
  if (pos != z.folge[z.position]) {
    sound::play(melodies::NEIN);
    phase(Phase::Falsch, now);
    z.leuchtet = z.folge[z.position];  // so wäre es richtig gewesen
    return;
  }
  sound::beep(melodies::MEMORY_FREQ[pos], balance::MM_DRUECK_MS);
  z.leuchtet = pos;
  z.leuchtBis = now + balance::MM_DRUECK_MS;
  if (++z.position < z.laenge) return;
  z.geschafft = z.laenge;  // ganze Folge richtig
  phase(Phase::Richtig, now);
  z.leuchtet = pos;
  z.leuchtBis = now + balance::MM_DRUECK_MS;
}

bool update(uint32_t now) {
  if (!laeuft) return false;
  const uint32_t t = now - z.phaseStart;
  switch (z.phase) {
    case Phase::Start:
      if (t >= balance::MM_START_MS) phase(Phase::Vorspielen, now);
      break;

    case Phase::Vorspielen: {  // Ton für Ton: leuchten + piepen, dann Pause
      const uint32_t schritt = tonMs() + balance::MM_PAUSE_MS;
      const uint8_t i = t / schritt;
      if (i >= z.laenge) {
        phase(Phase::Nachspielen, now);
        z.position = 0;
        break;
      }
      const bool an = t % schritt < tonMs();
      z.leuchtet = an ? z.folge[i] : KEINE;
      if (an && letzterTon != i) {
        letzterTon = i;
        sound::beep(melodies::MEMORY_FREQ[z.folge[i]], tonMs());
      }
      break;
    }

    case Phase::Nachspielen:
    case Phase::Richtig:
      if (z.leuchtet != KEINE && static_cast<int32_t>(now - z.leuchtBis) >= 0) z.leuchtet = KEINE;
      if (z.phase == Phase::Richtig && t >= balance::MM_RICHTIG_MS) {
        if (z.laenge >= balance::MM_MAX) {  // alles geschafft
          beenden(now);
        } else {  // Pause mit „Hör gut zu!“, dann die längere Folge
          tonDazu();
          phase(Phase::Start, now);
        }
      }
      break;

    case Phase::Falsch:
      if (t >= balance::MM_FALSCH_MS) beenden(now);
      break;

    case Phase::Ende:
      break;
  }
  return true;
}

void weiter() {
  if (z.phase == Phase::Ende) laeuft = false;
}

const Zustand& zustand() { return z; }

}  // namespace spiel_mm
