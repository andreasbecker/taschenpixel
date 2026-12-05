#pragma once
// Zentrale Pinbelegung des Taschenpixels (ESP32-C3 SuperMini).
// Begründung und Verdrahtung: siehe CLAUDE.md und docs/verdrahtung.md.
// Wer hier etwas ändert, muss beide Dokumente mit anpassen.

#include <stdint.h>

namespace pins {

// Display (I2C, SH1106, 128x64)
constexpr uint8_t I2C_SDA = 6;
constexpr uint8_t I2C_SCL = 7;

// Taster (gegen GND, interner Pull-up; GPIO 0–5 können aus Deep Sleep wecken)
constexpr uint8_t BUTTON_A = 3;  // links
constexpr uint8_t BUTTON_B = 4;  // Mitte / OK
constexpr uint8_t BUTTON_C = 5;  // rechts

// Passiver Piezo-Buzzer (PWM)
constexpr uint8_t BUZZER = 10;

// Akkuspannung über Spannungsteiler (ADC1_CH0) – reserviert für Schritt 7
constexpr uint8_t BATTERY_ADC = 0;

// Onboard-LED an GPIO 8 (Beschriftung „IO8“). Sieht auf dem Foto wie eine RGB-LED aus,
// blinkt aber per digitalWrite blau (Schritt 1 bestätigt) → einfache LED, LOW = an.
// Strapping-Pin – sonst frei lassen.
constexpr uint8_t ONBOARD_LED = 8;
constexpr uint8_t ONBOARD_LED_ON = 0;  // LOW

// Frei / Reserve: GPIO 1 (weckfähig + ADC1 → z. B. 4. Taster),
// GPIO 20/21 (UART0 RX/TX).

}  // namespace pins
