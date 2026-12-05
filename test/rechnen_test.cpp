#include <cassert>
#include <cstdio>
#include <cstdlib>
#include "game_state.h"
using namespace game;
uint32_t zufall(uint32_t n) { return n ? static_cast<uint32_t>(rand()) % n : 0; }
int main() {
  static_assert(sizeof(State) >= 108, "v10");
  reset();
  assert(rechenstufe() == 1);
  const char ZEICHEN[] = {'+', '-', 'x'};
  for (uint8_t st = 1; st <= RECHENSTUFEN; st++) {
    int arten[3] = {0, 0, 0}, uebergang = 0, n = 20000;
    for (int i = 0; i < n; i++) {
      Aufgabe g = aufgabeStellen(st, zufall);
      const int e = ergebnis(g);
      const int max = st >= 4 ? 100 : st >= 2 ? 20 : 10;
      assert(e >= 0 && e <= max);
      if (g.art == Rechenart::Minus) assert(g.a >= g.b);
      if (g.art == Rechenart::Plus) assert(g.a >= 1 && g.b >= 1);
      if (g.art == Rechenart::Mal) assert(g.a <= 10 && g.b <= 10 && g.a >= 1 && g.b >= 1);
      arten[static_cast<int>(g.art)]++;
      if (g.art == Rechenart::Plus && g.a % 10 + g.b % 10 >= 10) uebergang++;
      if (g.art == Rechenart::Minus && g.a % 10 < g.b % 10) uebergang++;
      assert(g.antworten[g.richtig] == e);
      assert(g.antworten[0] != g.antworten[1] && g.antworten[1] != g.antworten[2] && g.antworten[0] != g.antworten[2]);
    }
    printf("Stufe %u %-13s: + %5d  - %5d  x %5d  Übergang %3d%%  ", st, rechenstufeName(st), arten[0], arten[1], arten[2], uebergang * 100 / n);
    Aufgabe g = aufgabeStellen(st, zufall);
    printf("z.B. %u %c %u → %u/%u/%u\n", g.a, ZEICHEN[static_cast<int>(g.art)], g.b, g.antworten[0], g.antworten[1], g.antworten[2]);
  }
  rechenstufeSetzen(9); assert(rechenstufe() == 1);
  puts("rechnen_test ok");
}
