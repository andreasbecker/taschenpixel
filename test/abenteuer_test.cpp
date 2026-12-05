#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "zeitplan.h"
using namespace game;
int main() {
  static_assert(sizeof(State) >= 100, "Größe v7");
  reset();
  const auto& s = state();
  assert(s.kapitelFrei == 1 && kapitelWartend() == 1);
  assert(!kapitelFreischalten(0, 8));        // ohne Uhr nichts
  assert(!kapitelFreischalten(100, 8));      // erster Tag: nur merken
  assert(!kapitelFreischalten(100, 8));
  assert(kapitelFreischalten(101, 8) && kapitelWartend() == 2);
  assert(!kapitelFreischalten(102, 8));      // schon 2 warten
  auto e = kapitelGeschafft(true, 8);
  assert(e.sterne == 2 && !e.schatz && s.kapitelGelesen == 1 && kapitelWartend() == 1);
  assert(kapitelFreischalten(102, 8) && kapitelWartend() == 2);
  e = kapitelGeschafft(false, 8);
  assert(e.sterne == 1);
  // bis zum Ende durchspielen
  for (uint16_t tag = 103; s.abenteuerNr == 0; tag++) {
    kapitelFreischalten(tag, 8);
    while (kapitelWartend() > 0 && s.abenteuerNr == 0) e = kapitelGeschafft(true, 8);
  }
  assert(e.schatz && forscherhut() && s.abenteuerNr == 1 && s.kapitelGelesen == 0 && s.kapitelFrei == 0);
  wahlMerken(2, true); wahlMerken(3, false);
  assert(s.wahlGemacht == 0b1100 && s.wahlC == 0b100);
  // Kapitelzeit: Mo 12:00 Schule → nein, Mo 13:30 → ja, Sa 9:00 → ja, Sa 22:00 Nacht → nein
  const auto p = zeitplan::standard();
  assert(!zeitplan::kapitelZeit(p, 1, 12 * 60));
  assert(!zeitplan::kapitelZeit(p, 1, 7 * 60 + 10));
  assert(zeitplan::kapitelZeit(p, 1, 13 * 60 + 30));
  assert(zeitplan::kapitelZeit(p, 6, 9 * 60));
  assert(!zeitplan::kapitelZeit(p, 6, 22 * 60));
  puts("abenteuer_test ok");
}
