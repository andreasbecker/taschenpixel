#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "balance.h"
using namespace game;
int main() {
  // Häufchen kommt 60–120 min nach der Mahlzeit
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt();
  wertSetzen(Wert::Hunger, 2);
  assert(mahlzeit() == Result::Ok);
  uint16_t in = state().haeufchenInMin;
  printf("Häufchen in %u min\n", in);
  assert(in >= 60 && in <= 120);
  advance((in - 1) * 60); assert(state().haeufchen == 0);
  advance(60); assert(state().haeufchen == 1 && state().sauberkeit == 3);
  // Im Schlaf friert der Countdown ein
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Hunger, 2); mahlzeit(); in = state().haeufchenInMin;
  lichtUmschalten(); advance(5 * 3600); assert(state().haeufchen == 0 && state().haeufchenInMin == in);
  lichtUmschalten();
  // Putzen
  advance(in * 60); assert(state().haeufchen == 1);
  assert(putzen() == Result::Ok); assert(state().haeufchen == 0 && state().sauberkeit == 4);
  assert(putzen() == Result::KeineWirkung);
  // 2 Häufchen 2 h liegen → krank, braucht 2 Gaben
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Hunger, 0);
  mahlzeit(); advance(state().haeufchenInMin * 60);
  mahlzeit(); advance(state().haeufchenInMin * 60);
  assert(state().haeufchen == 2 && !state().krank);
  advance(118 * 60); assert(!state().krank);
  advance(60); assert(state().krank && mood() == Mood::Krank && brauchtHilfe());
  assert(medizin() == Result::Ok && state().krank);
  assert(medizin() == Result::Geheilt && !state().krank);
  assert(medizin() == Result::KeineWirkung);
  // Snacks: Laune, Gewicht, beim 4. krank, 1 Gabe
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Laune, 1);
  assert(snack() == Result::Ok && state().laune == 2 && state().gewicht == 31);
  assert(snack() == Result::Ok); assert(snack() == Result::Ok);
  assert(snack() == Result::Krank && state().krank);
  assert(state().hunger == balance::START_HUNGER);
  assert(medizin() == Result::Geheilt);
  // Snacks bauen sich ab: 3 Snacks, 3 h später wieder 3 erlaubt ohne krank
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); snack(); snack(); snack(); advance(3 * 3600); assert(state().snacks == 0);
  assert(snack() == Result::Ok);
  // Gewicht sinkt langsam zurück
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); snack(); snack(); advance(12 * 3600); assert(state().gewicht == 31);
  // Unbeantworteter Ruf kostet höchstens 1 Herz
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Hunger, 0); wertSetzen(Wert::Laune, 4);
  assert(rufFaellig()); rufMerken();
  advance(14 * 60); assert(state().laune == 4);
  advance(60); assert(state().laune == 3);
  for (int i = 0; i < 4; i++) { advance(15 * 60); if (rufFaellig()) rufMerken(); advance(15 * 60); }
  printf("Laune nach 2 h ohne Antwort: %u\n", state().laune);
  rufBeantwortet(); assert(!state().rufStrafeVerbraucht);
  // Alter stimmt auch bei krummen Sekunden
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); { const uint32_t a0 = state().alterSekunden; advance(30); advance(100); advance(3601); assert(state().alterSekunden == a0 + 3731); }
  puts("OK");
}
