#pragma once
// Minispiel „Links oder Rechts?“ (Spieldesign 6a, Nr. 1).
// Die Figur schaut gleich nach links oder rechts – das Kind rät vorher mit A (links) oder C (rechts).
// LR_RUNDEN Runden, 1 Stern pro Treffer (mind. 1), ab LR_JUBEL_AB Treffern großer Jubel.
//
// app ruft start(), taste() und update(); display zeichnet nach zustand().

#include <stdint.h>

#include "game_state.h"

namespace spiel_lr {

enum class Phase : uint8_t {
  Raten,   // wartet auf A oder C
  Zeigen,  // Die Figur schaut zur Seite, Treffer oder daneben
  Ende,    // Ergebnis; jede Taste → zurück
};

struct Zustand {
  Phase phase;
  uint8_t runde;        // 1 … LR_RUNDEN
  uint8_t treffer;
  uint8_t trefferBits;  // Bit n = Runde n+1 getroffen (für die Punkte-Anzeige)
  bool tippLinks;       // Tipp des Kindes
  bool figurLinks;      // wohin die Figur schaut
  uint32_t phaseStart;  // millis()
  game::SpielErgebnis ergebnis;  // gilt in Phase::Ende
};

void start();
void taste(bool links);  // A = links, C = rechts (nur in Phase::Raten)
// true, solange das Spiel läuft; false, sobald das Kind im Ende-Bildschirm eine Taste gedrückt hat
bool update(uint32_t now);
void weiter();           // im Ende-Bildschirm: Spiel verlassen
const Zustand& zustand();

}  // namespace spiel_lr
