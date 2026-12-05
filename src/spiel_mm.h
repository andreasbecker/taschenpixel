#pragma once
// Minispiel „Melodie-Memory“ (Spieldesign 6a, Nr. 4).
// A, B und C haben je einen Ton und eine Form (Dreieck, Kreis, Quadrat). Die Figur spielt eine
// Folge vor, das Kind spielt sie nach. Jede Runde kommt ein Ton dazu. Ein Fehler beendet das
// Spiel. Kein Zeitlimit beim Nachspielen. Punkte = geschaffte Runden.
//
// app ruft start(), taste() und update(); display zeichnet nach zustand().

#include <stdint.h>

#include "balance.h"
#include "game_state.h"

namespace spiel_mm {

constexpr uint8_t KEINE = 255;

enum class Phase : uint8_t {
  Start,        // „Hör gut zu!“
  Vorspielen,   // Die Figur spielt die Folge
  Nachspielen,  // das Kind ist dran
  Richtig,      // Runde geschafft, kurze Pause
  Falsch,       // falscher Knopf: der richtige leuchtet kurz
  Ende,
};

struct Zustand {
  Phase phase;
  uint8_t folge[balance::MM_MAX];
  uint8_t laenge;       // aktuelle Länge der Folge
  uint8_t position;     // beim Nachspielen: so viele Töne schon richtig
  uint8_t geschafft;    // fertige Runden (= Punkte)
  uint8_t leuchtet;     // 0–2 = dieser Knopf leuchtet, KEINE = keiner
  uint32_t leuchtBis;   // millis(), nur beim Nachspielen
  uint32_t phaseStart;  // millis()
  game::SpielErgebnis ergebnis;  // gilt in Phase::Ende
};

void start();
// 0 = A, 1 = B, 2 = C (wirkt nur in Phase::Nachspielen). now = dasselbe millis() wie für
// update() – nicht neu lesen, sonst liegt phaseStart nach now und now − phaseStart läuft über.
void taste(uint8_t pos, uint32_t now);
bool update(uint32_t now);  // false, sobald das Kind im Ende-Bildschirm eine Taste gedrückt hat
void weiter();
const Zustand& zustand();

}  // namespace spiel_mm
