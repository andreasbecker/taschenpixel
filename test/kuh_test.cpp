#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "balance.h"
using namespace game;
int main() {
  static_assert(sizeof(State) >= 104, "v9");
  reset();
  wertSetzen(Wert::Stufe, 1);  // Baby
  State x = state(); x.punkteSpiele = 5; x.punkteLesen = 3; restore(x);
  advance(balance::BABY_BIS_SEK + 60);
  assert(stufe() == Stufe::Kind);
  advance(balance::KIND_BIS_SEK - balance::BABY_BIS_SEK);
  assert(stufe() == Stufe::Jung && variante() == Variante::Keine);
  advance(balance::JUNG_BIS_SEK - balance::KIND_BIS_SEK);
  assert(stufe() == Stufe::Erwachsen && variante() == Variante::Sport);
  advance(30 * 24 * 3600);
  assert(stufe() == Stufe::Erwachsen);
  x = state(); x.punkteLesen = 5; restore(x);
  assert(varianteBerechnen() == Variante::Forscher);  // Gleichstand → Forscher
  assert(ritualMoeglich() || state().schlaeft);
  puts("kuh_test ok");
}
