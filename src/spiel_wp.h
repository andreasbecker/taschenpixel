#pragma once
// Lese-Spiel „Was passt?“ (Spieldesign 7.3).
// Oben ein Wort oder Satz aus content/woerter.md, unten drei Bilder – A/B/C wählt.
// WP_AUFGABEN Aufgaben, 1 Stern pro richtiger Antwort. Falsch: das richtige Bild wird
// kurz gezeigt, dann geht es weiter. Nach WP_AUFSTIEG_RUNDEN guten Runden: nächste Stufe.
//
// app ruft start(), taste() und update(); display zeichnet nach zustand().

#include <stdint.h>

#include "game_state.h"
#include "sprites.h"

namespace spiel_wp {

enum class Phase : uint8_t {
  Raten,   // wartet auf A, B oder C (ohne Zeitlimit)
  Zeigen,  // richtig/falsch, richtiges Bild markiert
  Ende,    // Ergebnis; jede Taste → zurück
};

struct Zustand {
  Phase phase;
  uint8_t stufe;               // gespielte Lesestufe
  uint8_t aufgabe;             // 1 … WP_AUFGABEN
  uint8_t richtige;
  uint8_t richtigBits;         // Bit n = Aufgabe n+1 richtig
  uint8_t wort;                // Index in inhalte::wort()
  const sprites::Sprite* bilder[3];  // Position A, B, C
  uint8_t richtigPos;          // 0–2
  uint8_t gewaehlt;            // 0–2 (gilt in Phase::Zeigen)
  uint32_t phaseStart;         // millis()
  game::SpielErgebnis ergebnis;  // gilt in Phase::Ende
  bool aufstieg;               // nächste Lesestufe erreicht (Phase::Ende)
};

bool moeglich();         // gibt es Wörter?
void start();
void taste(uint8_t pos); // 0 = A, 1 = B, 2 = C (nur in Phase::Raten)
// true, solange das Spiel läuft; false, sobald das Kind im Ende-Bildschirm eine Taste gedrückt hat
bool update(uint32_t now);
void weiter();           // im Ende-Bildschirm: Spiel verlassen
const Zustand& zustand();

}  // namespace spiel_wp
