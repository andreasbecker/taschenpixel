#include <cassert>
#include <cstdio>
#include <cstring>
#include "game_state.h"
#include "zeitplan.h"
#include "balance.h"
using namespace game;
int main() {
  // Tagnummern
  assert(zeitplan::tagNummer(1970, 1, 1) == 0);
  assert(zeitplan::tagNummer(2026, 11, 14) == 20771);
  assert(zeitplan::tagNummer(2027, 1, 1) - zeitplan::tagNummer(2026, 12, 31) == 1);
  assert(zeitplan::tagNummer(2028, 3, 1) - zeitplan::tagNummer(2028, 2, 28) == 2);  // Schaltjahr
  // Melkfenster: Sa 7:00–10:00, Mo zusätzlich 13:00–15:00
  auto p = zeitplan::standard();
  assert(!zeitplan::ritualFenster(p, 6, 6 * 60 + 59) && zeitplan::ritualFenster(p, 6, 7 * 60));
  assert(zeitplan::ritualFenster(p, 6, 9 * 60 + 59) && !zeitplan::ritualFenster(p, 6, 10 * 60));
  assert(!zeitplan::ritualFenster(p, 6, 14 * 60) && zeitplan::ritualFenster(p, 1, 14 * 60));
  assert(zeitplan::ritualSchluss(p, 6) == 600 && zeitplan::ritualSchluss(p, 1) == 900);
  // Baby gibt keine Milch
  reset(); wertSetzen(Wert::Stufe, 1);
  assert(!ritualMoeglich() && ritual(100) == Result::KeineWirkung);
  ritualVergessen(100); assert(state().laune == 3);
  // Kälbchen: melken
  wertSetzen(Wert::Stufe, 2); wertSetzen(Wert::Laune, 2);
  assert(bimmelnFaellig(100)); bimmelnMerken(100); assert(!bimmelnFaellig(100));
  assert(ritual(100) == Result::Ok && state().produkte == 1 && state().laune == 3);
  assert(ritual(100) == Result::KeineWirkung && ritualErledigt(100));
  ritualVergessen(100); assert(state().laune == 3);  // gemolken → kein Abzug
  // Serie bis 7 → Kuhglocke
  for (uint16_t tag = 101; tag <= 105; tag++) assert(ritual(tag) == Result::Ok);
  assert(state().ritualSerie == 6);
  assert(ritual(106) == Result::Belohnung && state().belohnung);
  assert(ritual(107) == Result::Ok);
  // vergessen: Laune −1 einmal, Serie weg
  wertSetzen(Wert::Laune, 3);
  ritualVergessen(108); ritualVergessen(108);
  assert(state().laune == 2 && state().ritualSerie == 0);
  assert(ritual(109) == Result::Ok && state().ritualSerie == 1);
  // nachts/schlafend keine Milch
  lichtUmschalten(); assert(!ritualMoeglich()); lichtUmschalten();
  advance(60, zeitplan::Ruhe::Schule); assert(!ritualMoeglich());
  puts("OK");
}
