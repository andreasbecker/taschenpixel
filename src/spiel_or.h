#pragma once
// Minispiel „Obstregen“ (Spieldesign 6a, Nr. 2).
// Die Figur läuft unten hin und her (A/C gedrückt halten) und fängt fallendes Obst.
// Ab und zu fällt ein Stein: Trifft er, ist die Figur kurz benommen und verliert 1 Obst.
// OR_DAUER_MS lang, wird langsam schneller. Punkte = gefangenes Obst.
//
// app ruft start() und update() (mit den gehaltenen Tasten); display zeichnet nach zustand().

#include <stdint.h>

#include "figur.h"
#include "game_state.h"

namespace spiel_or {

constexpr int FIGUR_Y = 64 - 29;  // die Figur (32×32) steht mit den Füßen am unteren Rand
constexpr int FIGUR_X_MAX = 128 - 32;
// Fang-Bereich relativ zum Sprite: Kopf/Maul (je Figur in figur.h)
constexpr int FANG_X = figur::FANG_X, FANG_B = figur::FANG_B, FANG_Y = figur::FANG_Y,
              FANG_H = figur::FANG_H;
constexpr uint8_t MAX_TEILE = 6;

enum class Phase : uint8_t { Start, Laufen, Ende };
enum class Art : uint8_t { Apfel, Birne, Kirsche, Stein };

struct Teil {
  bool aktiv;
  Art art;
  float x, y;  // linke obere Ecke, 8×8
};

struct Zustand {
  Phase phase;
  float figurX;
  int8_t blick;          // −1 links, 0 geradeaus, 1 rechts (letzte Laufrichtung)
  uint16_t obst;         // gefangen (= Punkte)
  Teil teile[MAX_TEILE];
  uint32_t phaseStart;   // millis()
  uint32_t benommenBis;  // Stein getroffen
  uint32_t gefangenBis;  // kurz fröhlich nach einem Fang
  game::SpielErgebnis ergebnis;  // gilt in Phase::Ende
};

void start(uint32_t now);
// links/rechts = A/C gerade gedrückt. false, sobald das Spiel verlassen wurde.
bool update(uint32_t now, bool links, bool rechts);
void weiter();
const Zustand& zustand();
uint32_t restMs(uint32_t now);  // verbleibende Spielzeit

}  // namespace spiel_or
