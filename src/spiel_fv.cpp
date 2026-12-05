#include "spiel_fv.h"

#include <Arduino.h>

#include "balance.h"
#include "melodies.h"
#include "sound.h"

namespace spiel_fv {
namespace {

Zustand z;
bool laeuft = false;
uint32_t letzterSchritt = 0;
uint32_t tempoSeit = 0;

void phase(Phase p, uint32_t now) {
  z.phase = p;
  z.phaseStart = now;
}

uint8_t aktuelleLuecke() {
  const int l = balance::FV_LUECKE_START - static_cast<int>(z.roehren);
  return l < balance::FV_LUECKE_MIN ? balance::FV_LUECKE_MIN : static_cast<uint8_t>(l);
}

void roehreSetzen() {
  for (Roehre& r : z.r) {
    if (r.aktiv) continue;
    r = Roehre{};
    r.aktiv = true;
    r.x = 128;
    r.luecke = aktuelleLuecke();
    const int spielraum = (UNTEN - OBEN) - r.luecke - 8;  // 4 px Rand oben und unten
    r.lueckeY = OBEN + 4 + esp_random() % (spielraum > 1 ? spielraum : 1);
    return;
  }
}

bool trifft(const Roehre& r) {
  const float vx = VOGEL_X + KOERPER_X, vy = z.y + KOERPER_Y;
  if (vx + KOERPER_B <= r.x || r.x + balance::FV_ROEHRE_B <= vx) return false;  // daneben
  return vy < r.lueckeY || vy + KOERPER_H > r.lueckeY + r.luecke;               // oben/unten
}

void beenden(uint32_t now) {
  z.ergebnis = game::spielBeenden(game::Spiel::FlatterVogel, z.roehren, 1,
                                  balance::FV_ROEHREN_PRO_STERN);
  sound::play(z.ergebnis.rekord                       ? melodies::FANFARE
              : z.roehren >= balance::FV_JUBEL_AB ? melodies::JUBEL
                                                      : melodies::NAJA);
  Serial.printf("Flatter-Vogel: %u Röhren, +%u Sterne%s\n", z.roehren, z.ergebnis.sterne,
                z.ergebnis.rekord ? ", Rekord!" : "");
  phase(Phase::Ende, now);
}

}  // namespace

void start(uint32_t now) {
  z = Zustand{};
  z.leben = balance::FV_LEBEN;
  z.tempo = balance::FV_TEMPO_START;
  z.y = (OBEN + UNTEN) / 2 - 6;
  laeuft = true;
  phase(Phase::Erklaerung, now);
}

void los(uint32_t now) {
  if (z.phase != Phase::Erklaerung) return;
  z.naechsteIn = 40;
  z.steig = -balance::FV_FLATTERN;  // mit einem Flügelschlag losfliegen
  z.flatterZeit = now;
  letzterSchritt = tempoSeit = now;
  phase(Phase::Fliegen, now);
}

void flattern(uint32_t now) {
  if (z.phase != Phase::Fliegen) return;
  z.steig = -balance::FV_FLATTERN;
  z.flatterZeit = now;
  sound::beep(melodies::TREFFER_FREQ, 25);
}

bool update(uint32_t now) {
  if (!laeuft) return false;
  if (z.phase != Phase::Fliegen) return true;
  float dt = static_cast<int32_t>(now - letzterSchritt) / 1000.0f;
  letzterSchritt = now;
  if (dt < 0) dt = 0;
  if (dt > 0.1f) dt = 0.1f;

  if (static_cast<int32_t>(now - tempoSeit) >= static_cast<int32_t>(balance::FV_TEMPO_ALLE_MS)) {
    tempoSeit = now;
    z.tempo += balance::FV_TEMPO_PLUS;
    if (z.tempo > balance::FV_TEMPO_MAX) z.tempo = balance::FV_TEMPO_MAX;
  }

  // Vogel: sinkt, Boden und Decke halten ihn nur auf
  z.steig += balance::FV_SCHWERKRAFT * dt;
  z.y += z.steig * dt;
  if (z.y < OBEN) {
    z.y = OBEN;
    z.steig = 0;
  }
  if (z.y > UNTEN - 12) {
    z.y = UNTEN - 12;
    z.steig = 0;
  }

  // Röhren
  const float weg = z.tempo * dt;
  z.naechsteIn -= weg;
  if (z.naechsteIn <= 0) {
    roehreSetzen();
    z.naechsteIn = balance::FV_ABSTAND;
  }
  for (Roehre& r : z.r) {
    if (!r.aktiv) continue;
    r.x -= weg;
    if (r.x + balance::FV_ROEHRE_B < 0) {
      r.aktiv = false;
      continue;
    }
    if (!r.gezaehlt && r.x + balance::FV_ROEHRE_B < VOGEL_X + KOERPER_X) {  // durch!
      r.gezaehlt = true;
      z.roehren++;
      sound::beep(melodies::TREFFER_FREQ, melodies::TREFFER_MS);
    }
    if (static_cast<int32_t>(now - z.schutzBis) >= 0 && trifft(r)) {
      z.leben--;
      z.schutzBis = now + balance::FV_SCHUTZ_MS;
      r.gezaehlt = true;  // diese Röhre zählt nicht mehr
      if (z.leben == 0) {
        beenden(now);
        return true;
      }
      sound::play(melodies::NEIN);
    }
  }
  return true;
}

void weiter() {
  if (z.phase == Phase::Ende) laeuft = false;
}

const Zustand& zustand() { return z; }

}  // namespace spiel_fv
