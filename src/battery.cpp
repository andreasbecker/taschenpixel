#include "battery.h"

#include <Arduino.h>

#include "balance.h"
#include "pins.h"

namespace battery {
namespace {

uint16_t mv = 0;
uint32_t lastMeasure = 0;

void messen() {
  // Mehrere Messungen mitteln; analogReadMilliVolts nutzt die Werkskalibrierung
  // des Chips (Messbereich mit Standard-Dämpfung bis ca. 2,5 V).
  uint32_t summe = 0;
  constexpr uint8_t N = 16;
  for (uint8_t i = 0; i < N; i++) summe += analogReadMilliVolts(pins::BATTERY_ADC);
  mv = static_cast<uint16_t>(summe / N * balance::AKKU_TEILER);
  lastMeasure = millis();
}

// Grobe LiPo-Entladekurve (Spannung in Ruhe → Füllstand)
struct Punkt {
  uint16_t mv;
  uint8_t prozent;
};
constexpr Punkt KURVE[] = {
    {4150, 100}, {4000, 85}, {3900, 70}, {3800, 50}, {3700, 30}, {3600, 15}, {3500, 5}, {3400, 0},
};

}  // namespace

void begin() {
  pinMode(pins::BATTERY_ADC, INPUT);
  messen();
}

void update() {
  if (millis() - lastMeasure >= balance::AKKU_MESSEN_ALLE_MS) messen();
}

bool hatAkku() { return mv >= balance::AKKU_KEIN_AKKU_MV; }

uint16_t millivolt() { return mv; }

uint8_t prozent() {
  if (mv >= KURVE[0].mv) return 100;
  for (size_t i = 1; i < sizeof(KURVE) / sizeof(KURVE[0]); i++) {
    if (mv >= KURVE[i].mv) {  // linear zwischen zwei Punkten
      const Punkt& o = KURVE[i - 1];
      const Punkt& u = KURVE[i];
      return u.prozent + (mv - u.mv) * (o.prozent - u.prozent) / (o.mv - u.mv);
    }
  }
  return 0;
}

bool leer() { return hatAkku() && mv < balance::AKKU_LEER_MV; }

}  // namespace battery
