#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "balance.h"
using namespace game;
int main() {
  static_assert(sizeof(State) >= 88, "neue Größe");
  reset();
  assert(lesestufe() == 1 && state().guteRunden == 0);
  // 2 gute Runden, eine schlechte dazwischen zählt nicht zurück
  assert(!wasPasstRunde(7, 2));
  assert(!wasPasstRunde(3, 2));
  assert(!wasPasstRunde(8, 2));
  assert(state().guteRunden == 2);
  assert(wasPasstRunde(7, 2));          // 3. gute Runde → Stufe 2
  assert(lesestufe() == 2 && state().guteRunden == 0);
  for (int i = 0; i < 5; i++) assert(!wasPasstRunde(8, 2));  // höchste Stufe: kein Aufstieg
  assert(lesestufe() == 2);
  lesestufeSetzen(1);
  assert(lesestufe() == 1 && state().guteRunden == 0);
  assert(state().punkteLesen == 9);
  // Spiel beenden zählt Rekord im Platz für WasPasst
  wertSetzen(Wert::Stufe, 2);
  SpielErgebnis e = spielBeenden(Spiel::WasPasst, 6, balance::WP_STERNE_PRO_RICHTIG);
  assert(e.sterne == 6 && state().rekord[1] == 6);
  // alte Spielstände (lesestufe 0) gelten als Stufe 1
  State s = state(); s.lesestufe = 0; restore(s);
  assert(lesestufe() == 1);
  puts("wp_test ok");
}
