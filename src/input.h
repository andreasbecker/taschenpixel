#pragma once
// Eingabe: drei Taster gegen GND mit internem Pull-up.
// Entprellt die Taster und erzeugt Ereignisse für kurzen und langen Druck.
//
// Benutzung:
//   input::begin();                 // einmal in setup()
//   input::update();                // in jedem loop()-Durchlauf
//   input::Event e;
//   while (input::poll(e)) { ... }  // Ereignisse abholen

#include <stdint.h>

#include "balance.h"

namespace input {

enum class Button : uint8_t { A = 0, B = 1, C = 2 };
constexpr uint8_t BUTTON_COUNT = 3;

enum class Press : uint8_t {
  Short,  // losgelassen, bevor LONG_PRESS_MS erreicht war
  Long,   // kommt sofort, wenn LONG_PRESS_MS erreicht ist (nicht erst beim Loslassen)
  Combo,  // A + C zusammen ELTERN_MENU_HALTEN_MS lang gehalten (button = A). Die beiden
          // Tasten lösen dabei selbst nichts aus (kein „kurz“, kein „lang“).
};

struct Event {
  Button button;
  Press press;
};

constexpr uint32_t DEBOUNCE_MS = 25;     // so lange muss ein Pegel stabil sein
constexpr uint32_t LONG_PRESS_MS = balance::LONG_PRESS_MS;  // ab hier „lang“

void begin();
void update();
bool poll(Event& out);         // true, wenn ein Ereignis abgeholt wurde
bool isPressed(Button b);      // entprellter aktueller Zustand
uint32_t heldMs(Button b);     // wie lange die Taste schon gedrückt ist (0 = nicht gedrückt)
bool anyPressed();             // irgendeine Taste unten (auch unentprellt) → nicht einschlafen
const char* name(Button b);    // "A", "B", "C"

}  // namespace input
