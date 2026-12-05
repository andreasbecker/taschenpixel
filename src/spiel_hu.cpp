#include "spiel_hu.h"

#include <Arduino.h>

#include "balance.h"
#include "melodies.h"
#include "sound.h"

namespace spiel_hu {
namespace {

Zustand z;
bool laeuft = false;
uint32_t letzterSchritt = 0;  // millis() des letzten update()
uint32_t tempoSeit = 0;

// Sprungbahn aus Höhe und Dauer: h = v0·t − g·t²/2, Gipfel nach T/2
constexpr float SCHWERKRAFT = 8.0f * balance::HU_SPRUNG_HOEHE /
                              (balance::HU_SPRUNG_DAUER * balance::HU_SPRUNG_DAUER);
constexpr float ABSPRUNG = 4.0f * balance::HU_SPRUNG_HOEHE / balance::HU_SPRUNG_DAUER;

float zufall(float von, float bis) {
  return von + (bis - von) * static_cast<float>(esp_random() % 1000) / 1000.0f;
}

void phase(Phase p, uint32_t now) {
  z.phase = p;
  z.phaseStart = now;
}

void abstandWuerfeln() {
  z.naechstesIn = z.tempo * zufall(balance::HU_ABSTAND_MIN_S, balance::HU_ABSTAND_MAX_S);
}

void hindernisSetzen() {
  for (Hindernis& h : z.hind) {
    if (h.aktiv) continue;
    h.aktiv = true;
    h.art = esp_random() % 3 == 0 ? Art::Pfuetze : Art::Kaktus;
    h.x = 128;
    return;
  }
}

bool trifft(const Hindernis& h) {
  // Körper der Figur (Sprite-Oberkante = Boden − 29 − Höhe)
  const float my = BODEN_Y - 29 - z.hoehe + KOERPER_Y;
  const float mx = FIGUR_X + KOERPER_X;
  const float hx = h.x, hy = BODEN_Y - hoehe(h.art);
  return mx < hx + breite(h.art) && hx < mx + KOERPER_B && my < hy + hoehe(h.art) &&
         hy < my + KOERPER_H;
}

void beenden(uint32_t now) {
  const uint16_t m = z.meter();
  z.ergebnis = game::spielBeenden(game::Spiel::Huepfer, m, 1, balance::HU_METER_PRO_STERN);
  sound::play(z.ergebnis.rekord ? melodies::FANFARE
              : m >= 100        ? melodies::JUBEL
                                : melodies::NAJA);
  Serial.printf("Hüpfer: %u m, +%u Sterne%s\n", m, z.ergebnis.sterne,
                z.ergebnis.rekord ? ", Rekord!" : "");
  phase(Phase::Ende, now);
}

}  // namespace

uint16_t Zustand::meter() const {
  return static_cast<uint16_t>(strecke / balance::HU_PIXEL_PRO_METER);
}

int breite(Art a) { return a == Art::Kaktus ? 8 : 16; }
int hoehe(Art a) { return a == Art::Kaktus ? 12 : 4; }

void start() {
  const uint32_t now = millis();
  z = Zustand{};
  z.leben = balance::HU_LEBEN;
  z.tempo = balance::HU_TEMPO_START;
  z.naechstesIn = 40;  // das erste Hindernis kommt bald, aber nicht sofort
  laeuft = true;
  letzterSchritt = tempoSeit = now;
  phase(Phase::Start, now);
}

void springen() {
  if (z.phase != Phase::Laufen || z.hoehe > 0) return;
  z.steig = ABSPRUNG;
  z.hoehe = 0.01f;
  sound::beep(melodies::TREFFER_FREQ / 2, 40);
}

bool update(uint32_t now) {
  if (!laeuft) return false;
  float dt = (now - letzterSchritt) / 1000.0f;
  letzterSchritt = now;
  if (dt > 0.1f) dt = 0.1f;  // nach einer Pause nicht durch Hindernisse „springen“

  if (z.phase == Phase::Start) {
    if (now - z.phaseStart >= balance::HU_START_MS) {
      phase(Phase::Laufen, now);
      tempoSeit = now;
    }
    return true;
  }
  if (z.phase != Phase::Laufen) return true;

  // schneller werden
  if (now - tempoSeit >= balance::HU_TEMPO_ALLE_MS) {
    tempoSeit = now;
    z.tempo += balance::HU_TEMPO_PLUS;
    if (z.tempo > balance::HU_TEMPO_MAX) z.tempo = balance::HU_TEMPO_MAX;
  }

  // Sprung
  if (z.hoehe > 0) {
    z.hoehe += z.steig * dt;
    z.steig -= SCHWERKRAFT * dt;
    if (z.hoehe <= 0) {
      z.hoehe = 0;
      z.steig = 0;
    }
  }

  // Welt bewegt sich nach links
  const float weg = z.tempo * dt;
  z.strecke += weg;
  z.naechstesIn -= weg;
  if (z.naechstesIn <= 0) {
    hindernisSetzen();
    abstandWuerfeln();
  }
  for (Hindernis& h : z.hind) {
    if (!h.aktiv) continue;
    h.x -= weg;
    if (h.x + breite(h.art) < 0) {
      h.aktiv = false;
      continue;
    }
    if (static_cast<int32_t>(now - z.schutzBis) >= 0 && trifft(h)) {
      h.aktiv = false;  // weg damit, sonst trifft es gleich nochmal
      z.leben--;
      z.schutzBis = now + balance::HU_SCHUTZ_MS;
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

}  // namespace spiel_hu
