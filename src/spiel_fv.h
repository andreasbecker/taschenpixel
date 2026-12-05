#pragma once
// Minispiel „Flatter-Vogel“ (Spieldesign 6a, Nr. 8).
// B = flattern, ohne Drücken sinkt der Vogel. Durch die Lücken zwischen den Röhren fliegen.
// FV_LEBEN Leben: Röhre berührt → 1 Leben weg, kurz blinken und durchfliegen. Boden und
// Decke sind nur Grenzen. Punkte = geschaffte Röhren.
//
// app ruft start(), los(), flattern(now) (B gerade heruntergedrückt) und update(); display zeichnet.

#include <stdint.h>

#include "game_state.h"

namespace spiel_fv {

constexpr int OBEN = 9;        // unter der Kopfzeile
constexpr int UNTEN = 64;
constexpr int VOGEL_X = 24;    // Vogel (16×12) bleibt links, die Röhren kommen
// Treffer-Rechteck im Vogel-Sprite (nicht die Flügelspitzen)
constexpr int KOERPER_X = 2, KOERPER_B = 12, KOERPER_Y = 3, KOERPER_H = 7;
constexpr uint8_t MAX_ROEHREN = 3;

enum class Phase : uint8_t { Erklaerung, Fliegen, Ende };

struct Roehre {
  bool aktiv;
  bool gezaehlt;   // schon als geschafft gezählt
  float x;
  uint8_t lueckeY; // Oberkante der Lücke
  uint8_t luecke;  // Höhe der Lücke
};

struct Zustand {
  Phase phase;
  float y;           // Oberkante des Vogels
  float steig;       // Pixel/s, positiv = nach unten
  float tempo;
  uint8_t leben;
  uint16_t roehren;  // geschafft (= Punkte)
  Roehre r[MAX_ROEHREN];
  float naechsteIn;  // Pixel bis zur nächsten Röhre
  uint32_t phaseStart;
  uint32_t schutzBis;
  uint32_t flatterZeit;  // letzter Flügelschlag (für das Flügel-Bild)
  game::SpielErgebnis ergebnis;
};

void start(uint32_t now);  // zeigt erst die Erklärung
void los(uint32_t now);    // A in der Erklärung
void flattern(uint32_t now);
bool update(uint32_t now);
void weiter();
const Zustand& zustand();

}  // namespace spiel_fv
