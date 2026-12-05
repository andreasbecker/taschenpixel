#include "input.h"

#include <Arduino.h>

#include "pins.h"

namespace input {
namespace {

constexpr uint8_t PIN[BUTTON_COUNT] = {pins::BUTTON_A, pins::BUTTON_B, pins::BUTTON_C};

struct State {
  bool rawPressed = false;      // letzter gelesener (unentprellter) Zustand
  uint32_t rawChangedAt = 0;    // wann sich rawPressed zuletzt geändert hat
  bool pressed = false;         // entprellter Zustand
  uint32_t pressedAt = 0;       // wann der entprellte Druck begann
  bool longFired = false;       // wurde für diesen Druck schon „lang“ gemeldet?
};

State states[BUTTON_COUNT];

// Kleiner Ringpuffer, damit kein Ereignis verloren geht, wenn loop() mal langsam ist.
constexpr uint8_t QUEUE_SIZE = 8;
Event queue[QUEUE_SIZE];
uint8_t head = 0, count = 0;

bool comboFired = false;  // wurde für das aktuelle A+C-Halten schon „Combo“ gemeldet?

void push(Button b, Press p) {
  if (count == QUEUE_SIZE) return;  // voll: Ereignis verwerfen
  queue[(head + count) % QUEUE_SIZE] = {b, p};
  count++;
}

}  // namespace

void begin() {
  for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
    pinMode(PIN[i], INPUT_PULLUP);  // nicht gedrückt = HIGH, gedrückt = LOW
  }
  delayMicroseconds(50);  // Pull-ups kurz wirken lassen
  const uint32_t now = millis();
  for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
    // Ist eine Taste beim Start schon gedrückt (sie hat das Gerät gerade aus dem
    // Deep Sleep geweckt), soll dieser Druck nichts auslösen: als „schon gemeldet“
    // markieren, dann gibt es weder „kurz“ beim Loslassen noch „lang“.
    if (digitalRead(PIN[i]) == LOW) {
      State& s = states[i];
      s.rawPressed = s.pressed = true;
      s.rawChangedAt = s.pressedAt = now;
      s.longFired = true;
    }
  }
}

bool anyPressed() {
  for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
    if (states[i].rawPressed || states[i].pressed) return true;
  }
  return false;
}

void update() {
  const uint32_t now = millis();
  for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
    State& s = states[i];
    const bool raw = digitalRead(PIN[i]) == LOW;

    if (raw != s.rawPressed) {
      s.rawPressed = raw;
      s.rawChangedAt = now;
    }

    // Erst wenn der Pegel DEBOUNCE_MS lang stabil ist, gilt er als echt.
    if (s.rawPressed != s.pressed && now - s.rawChangedAt >= DEBOUNCE_MS) {
      s.pressed = s.rawPressed;
      if (s.pressed) {
        s.pressedAt = now;
        s.longFired = false;
      } else if (!s.longFired) {
        push(static_cast<Button>(i), Press::Short);
      }
    }

    if (s.pressed && !s.longFired && now - s.pressedAt >= LONG_PRESS_MS) {
      s.longFired = true;
      push(static_cast<Button>(i), Press::Long);
    }
  }

  // A + C zusammen: Beide Tasten verlieren ihre eigene Wirkung (sonst würde z. B.
  // „C lang“ den Ton umschalten), nach ELTERN_MENU_HALTEN_MS kommt einmal „Combo“.
  State& a = states[static_cast<uint8_t>(Button::A)];
  State& c = states[static_cast<uint8_t>(Button::C)];
  if (a.pressed && c.pressed) {
    a.longFired = c.longFired = true;
    const uint32_t seit = a.pressedAt > c.pressedAt ? a.pressedAt : c.pressedAt;
    if (!comboFired && now - seit >= balance::ELTERN_MENU_HALTEN_MS) {
      comboFired = true;
      push(Button::A, Press::Combo);
    }
  } else {
    comboFired = false;
  }
}

bool poll(Event& out) {
  if (count == 0) return false;
  out = queue[head];
  head = (head + 1) % QUEUE_SIZE;
  count--;
  return true;
}

bool isPressed(Button b) { return states[static_cast<uint8_t>(b)].pressed; }

uint32_t heldMs(Button b) {
  const State& s = states[static_cast<uint8_t>(b)];
  return s.pressed ? millis() - s.pressedAt : 0;
}

const char* name(Button b) {
  static const char* names[BUTTON_COUNT] = {"A", "B", "C"};
  return names[static_cast<uint8_t>(b)];
}

}  // namespace input
