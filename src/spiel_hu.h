#pragma once
// Minispiel „Hüpfer“ (Spieldesign 6a, Nr. 3).
// Die Figur läuft automatisch nach rechts, B = springen über Kakteen und Pfützen.
// HU_LEBEN Leben, Punkte = gelaufene Meter, wird langsam schneller.
//
// Koordinaten: Bildschirm-Pixel, Boden bei BODEN_Y. app ruft start(), springen() und
// update(); display zeichnet nach zustand().

#include <stdint.h>

#include "figur.h"
#include "game_state.h"

namespace spiel_hu {

constexpr int BODEN_Y = 60;    // Bodenlinie
constexpr int FIGUR_X = 6;     // die Figur (32×32) steht immer an derselben Stelle
// Treffer-Rechteck relativ zum Sprite: nur der Körper (je Figur in figur.h)
constexpr int KOERPER_X = figur::KOERPER_X, KOERPER_B = figur::KOERPER_B,
              KOERPER_Y = figur::KOERPER_Y, KOERPER_H = figur::KOERPER_H;
constexpr uint8_t MAX_HINDERNISSE = 3;

enum class Phase : uint8_t { Start, Laufen, Ende };
enum class Art : uint8_t { Kaktus, Pfuetze };

struct Hindernis {
  bool aktiv;
  Art art;
  float x;
};

struct Zustand {
  Phase phase;
  uint8_t leben;
  float hoehe;          // Die Figur über dem Boden (0 = steht)
  float steig;          // Pixel/s nach oben
  float tempo;          // Pixel/s
  float strecke;        // gelaufene Pixel
  float naechstesIn;    // Pixel bis zum nächsten Hindernis
  Hindernis hind[MAX_HINDERNISSE];
  uint32_t phaseStart;  // millis()
  uint32_t schutzBis;   // nach einem Treffer unverwundbar bis (millis)
  uint16_t meter() const;
  game::SpielErgebnis ergebnis;  // gilt in Phase::Ende
};

void start();
void springen();         // B gedrückt (nur am Boden)
bool update(uint32_t now);  // false, sobald das Kind im Ende-Bildschirm eine Taste gedrückt hat
void weiter();
const Zustand& zustand();

// Breite/Höhe der Hindernisse (für Zeichnen und Treffer)
int breite(Art a);
int hoehe(Art a);

}  // namespace spiel_hu
