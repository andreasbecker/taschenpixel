#include <cassert>
#include <cstdio>
#include "game_state.h"
using namespace game;
int main() {
  reset(); wertSetzen(Wert::Stufe, 2);
  auto e = spielBeendenBestzeit(Spiel::SchnellDruecker, 7, 420);
  assert(e.rekord && e.sterne == 7 && state().rekord[6] == 420);
  e = spielBeendenBestzeit(Spiel::SchnellDruecker, 3, 500);
  assert(!e.rekord && state().rekord[6] == 420);
  e = spielBeendenBestzeit(Spiel::SchnellDruecker, 0, 0);
  assert(!e.rekord && e.sterne == 1);
  e = spielBeendenBestzeit(Spiel::SchnellDruecker, 9, 300);
  assert(e.rekord && state().rekord[6] == 300);
  puts("bestzeit_test ok");
}
