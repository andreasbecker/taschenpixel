#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "balance.h"
using namespace game;
int main() {
  reset();
  assert(spielenMoeglich() == Result::KeineWirkung);      // Heuballen
  wertSetzen(Wert::Stufe, 1); entwicklungGezeigt();        // Baby darf spielen
  assert(spielenMoeglich() == Result::Ok);
  wertSetzen(Wert::Laune, 2);
  auto e = spielBeenden(Spiel::LinksRechts, 0, 1);         // 0 Treffer → trotzdem 1 Stern
  assert(e.sterne == 1 && !e.rekord && state().sterne == 1);
  // Energie: nur jedes 2. Spiel kostet ein Herz
  assert(state().laune == 3 && state().energie == 4 && state().punkteSpiele == 1);
  e = spielBeenden(Spiel::LinksRechts, 3, 1);
  assert(e.sterne == 3 && e.rekord && state().rekord[0] == 3 && state().sterne == 4);
  assert(state().energie == 3);
  e = spielBeenden(Spiel::LinksRechts, 2, 1); assert(!e.rekord && state().rekord[0] == 3);
  assert(state().energie == 3);
  wertSetzen(Wert::Energie, 1);
  spielBeenden(Spiel::LinksRechts, 1, 1);
  assert(state().energie == 0 && spielenMoeglich() == Result::Muede);
  lichtUmschalten(); assert(spielenMoeglich() == Result::Schlaeft);
  // Gewicht sinkt durchs Spielen, aber nicht unter das Startgewicht
  reset(); wertSetzen(Wert::Stufe, 2); snack(); assert(state().gewicht == 31);
  spielBeenden(Spiel::LinksRechts, 1, 1); assert(state().gewicht == 30);
  spielBeenden(Spiel::LinksRechts, 1, 1); assert(state().gewicht == 30);
  puts("OK");
}
