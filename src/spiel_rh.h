#pragma once
// Minispiel „Rechen-Hüpfer“ (Spieldesign 6a, Nr. 6).
// Oben eine Aufgabe („4 + 3 = ?“), unten drei Antworten, A/B/C wählt. RH_AUFGABEN Aufgaben,
// 1 Stern pro richtiger Antwort. Richtig: die Zahl hüpft. Falsch: die richtige wird gezeigt.
// Zahlenraum = Rechenstufe aus dem Eltern-Menü (game::rechenstufe).
//
// app ruft start(), taste(pos, now) und update(); display zeichnet nach zustand().

#include <stdint.h>

#include "game_state.h"

namespace spiel_rh {

enum class Phase : uint8_t { Rechnen, Zeigen, Ende };

struct Zustand {
  Phase phase;
  uint8_t stufe;
  uint8_t nr;           // 1 … RH_AUFGABEN
  uint8_t richtige;
  game::Aufgabe aufgabe;
  uint8_t gewaehlt;     // 0–2 (gilt in Phase::Zeigen)
  uint32_t phaseStart;  // millis()
  game::SpielErgebnis ergebnis;  // gilt in Phase::Ende
};

void start(uint32_t now);
void taste(uint8_t pos, uint32_t now);  // nur in Phase::Rechnen
bool update(uint32_t now);  // false, sobald das Kind im Ende-Bildschirm eine Taste gedrückt hat
void weiter();
const Zustand& zustand();

}  // namespace spiel_rh
