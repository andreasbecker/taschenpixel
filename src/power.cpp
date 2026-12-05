#include "power.h"

#include <Arduino.h>
#include <esp_sleep.h>
#include <sys/time.h>

#include "pins.h"

namespace power {
namespace {

// RTC_DATA_ATTR: überlebt den Deep Sleep (nicht aber Strom aus/RESET).
RTC_DATA_ATTR int64_t verrechnetBisUs = 0;  // bis hierhin ist die Spielzeit verrechnet
RTC_DATA_ATTR int64_t eingeschlafenUs = 0;  // nur für die Info-Ausgabe

Wake wake = Wake::Kaltstart;
uint32_t verschlafen = 0;

// Systemzeit in µs. Auf dem ESP32 läuft sie über die RTC auch im Deep Sleep weiter.
int64_t jetztUs() {
  timeval tv;
  gettimeofday(&tv, nullptr);
  return static_cast<int64_t>(tv.tv_sec) * 1000000 + tv.tv_usec;
}

constexpr uint64_t TASTER_MASKE =
    (1ULL << pins::BUTTON_A) | (1ULL << pins::BUTTON_B) | (1ULL << pins::BUTTON_C);

}  // namespace

Wake begin() {
  switch (esp_sleep_get_wakeup_cause()) {
    case ESP_SLEEP_WAKEUP_GPIO: wake = Wake::Taste; break;
    case ESP_SLEEP_WAKEUP_TIMER: wake = Wake::Timer; break;
    default: wake = Wake::Kaltstart; break;
  }
  const int64_t jetzt = jetztUs();
  if (wake == Wake::Kaltstart || verrechnetBisUs == 0 || verrechnetBisUs > jetzt) {
    verrechnetBisUs = jetzt;  // neue Zählung
    verschlafen = 0;
  } else {
    verschlafen = static_cast<uint32_t>((jetzt - eingeschlafenUs) / 1000000);
  }
  return wake;
}

uint32_t verschlafeneSekunden() { return verschlafen; }

uint32_t vergangeneSekunden() {
  const int64_t diff = jetztUs() - verrechnetBisUs;
  if (diff < 1000000) return 0;
  const uint32_t sekunden = static_cast<uint32_t>(diff / 1000000);
  verrechnetBisUs += static_cast<int64_t>(sekunden) * 1000000;
  return sekunden;
}

void uhrVerstellt(int64_t deltaSekunden) {
  verrechnetBisUs += deltaSekunden * 1000000;
  eingeschlafenUs += deltaSekunden * 1000000;
}

const char* name(Wake w) {
  switch (w) {
    case Wake::Taste: return "Taste";
    case Wake::Timer: return "Timer";
    default: return "Kaltstart";
  }
}

void schlafen(uint32_t weckenNachSekunden) {
  Serial.printf("Schlafe ein, Wecker in %lu s\n", static_cast<unsigned long>(weckenNachSekunden));
  Serial.flush();

  // Taster ziehen beim Drücken auf LOW. Die internen Pull-ups bleiben im Schlaf
  // aktiv (ESP-IDF-Option ESP_SLEEP_GPIO_ENABLE_INTERNAL_RESISTORS ist an).
  esp_deep_sleep_enable_gpio_wakeup(TASTER_MASKE, ESP_GPIO_WAKEUP_GPIO_LOW);
  if (weckenNachSekunden > 0) {  // 0 = nur per Taste wecken (z. B. Akku leer)
    esp_sleep_enable_timer_wakeup(static_cast<uint64_t>(weckenNachSekunden) * 1000000ULL);
  }

  eingeschlafenUs = jetztUs();
  esp_deep_sleep_start();
}

}  // namespace power
