#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "balance.h"
using namespace game;
int main() {
  reset();
  const auto& s = state();
  wertSetzen(Wert::Stufe, 2);
  assert(kaufen(Ware::Moehre) == Result::ZuTeuer);
  State x = s; x.sterne = 40; x.produkte = 2; restore(x);
  assert(kaufen(Ware::Stand) == Result::Ok && s.sterne == 43 && s.produkte == 1);
  assert(kaufen(Ware::Moehre) == Result::Ok && s.vorrat[0] == 1 && s.sterne == 40);
  assert(kaufen(Ware::Kuchen) == Result::Ok && s.sterne == 34);
  assert(kaufen(Ware::Wiese) == Result::Ok && s.sterne == 19 && s.hintergrund == 1);
  assert(kaufen(Ware::Wiese) == Result::Ok && s.sterne == 19);  // schon gekauft: nur auswählen
  assert(kaufen(Ware::Weltraum) == Result::ZuTeuer);
  hintergrundWechseln(); assert(s.hintergrund == 0);
  hintergrundWechseln(); assert(s.hintergrund == 1);
  // essen
  x = s; x.hunger = 1; x.laune = 1; restore(x);
  assert(leckereiEssen(Leckerei::Moehre) == Result::Ok && s.hunger == 2 && s.laune == 2 && s.vorrat[0] == 0);
  assert(leckereiEssen(Leckerei::Moehre) == Result::KeineWirkung);
  const uint8_t kg = s.gewicht;
  assert(leckereiEssen(Leckerei::Kuchen) == Result::Ok && s.laune == 4 && s.gewicht == kg + 1);
  x = s; x.vorrat[1] = balance::LECKEREI_MAX; x.sterne = 100; restore(x);
  assert(kaufen(Ware::Apfel) == Result::Voll);
  // Lolly: 8 Sterne, Energie +1, zwei kurz hintereinander → Bauchweh
  reset(); wertSetzen(Wert::Stufe, 2);
  x = s; x.sterne = 20; x.energie = 1; restore(x);
  assert(kaufen(Ware::Lolly) == Result::Ok && s.sterne == 12 && vorrat(Leckerei::Lolly) == 1);
  assert(kaufen(Ware::Lolly) == Result::Ok && s.sterne == 4 && s.lollies == 2);
  assert(kaufen(Ware::Lolly) == Result::ZuTeuer);
  assert(leckereiEssen(Leckerei::Lolly) == Result::Ok && s.energie == 2 && s.snacks == 2 && !s.krank);
  assert(leckereiEssen(Leckerei::Lolly) == Result::Krank && s.energie == 3 && s.krank);
  assert(vorrat(Leckerei::Lolly) == 0);
  // ein Lolly pro Stunde geht (1 Snack baut sich in 60 min Wachzeit ab)
  reset(); wertSetzen(Wert::Stufe, 2);
  x = s; x.lollies = 2; restore(x);
  assert(leckereiEssen(Leckerei::Lolly) == Result::Ok);
  advance(60 * 60);
  assert(leckereiEssen(Leckerei::Lolly) == Result::Ok && !s.krank);
  // Nickerchen tagsüber: nach 15 min pro Herz voll → ausgeschlafen (einmal)
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Energie, 2);
  einschlafen();
  advance(15 * 60); assert(s.energie == 3 && !ausgeschlafen());
  advance(15 * 60); assert(s.energie == 4 && ausgeschlafen() && !ausgeschlafen());
  puts("laden_test ok");
}
