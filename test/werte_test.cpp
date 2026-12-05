#include <cassert>
#include <cstdio>
#include "game_state.h"
int main() {
  game::reset(); game::wertSetzen(game::Wert::Stufe, 2);
  game::wertSetzen(game::Wert::Hunger, 0);
  assert(game::wert(game::Wert::Hunger) == 0 && game::mood() == game::Mood::Hungrig);
  assert(game::rufFaellig());
  game::wertSetzen(game::Wert::Laune, 9);  // wird auf 4 begrenzt
  assert(game::state().laune == 4);
  game::wertSetzen(game::Wert::Sauberkeit, 1);
  assert(game::wert(game::Wert::Sauberkeit) == 1);
  for (int i = 0; i < 5; i++) {  // B-Taste: +1, nach 4 wieder 0
    auto w = game::Wert::Energie;
    game::wertSetzen(w, (game::wert(w) + 1) % 5);
  }
  assert(game::state().energie == 4);
  puts("OK");
}
