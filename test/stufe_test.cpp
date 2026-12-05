#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "balance.h"
using namespace game;
int main() {
  reset();
  assert(stufe() == Stufe::Ei && mood() == Mood::Ei && !brauchtHilfe());
  assert(mahlzeit() == Result::KeineWirkung && kuscheln() == Result::KeineWirkung);
  advance(4 * 60); assert(!schluepfBereit());
  advance(60); assert(schluepfBereit());
  advance(3 * 3600); assert(state().hunger == 3 && stufe() == Stufe::Ei);  // eingefroren
  schluepfen(); assert(stufe() == Stufe::Baby && state().neueStufe);
  entwicklungGezeigt(); assert(!state().neueStufe);
  // Baby: Hunger alle 80 min
  advance(79 * 60); assert(state().hunger == 3);
  advance(60); assert(state().hunger == 2);
  // Pflegepunkte
  assert(mahlzeit() == Result::Ok); assert(kuscheln() == Result::Ok); snack();
  assert(state().pflegepunkte == 2 && state().punkteKuscheln == 1 && state().punkteSnacks == 1);
  // Nach 1 Tag Kälbchen (auch schlafend)
  lichtUmschalten();
  advance(24 * 3600);
  assert(stufe() == Stufe::Kind && state().neueStufe);
  printf("%s → %s\n", stufeName(Stufe::Baby), stufeName(stufe()));
  // Eltern-Menü: Stufe setzen
  wertSetzen(Wert::Stufe, 0); assert(stufe() == Stufe::Ei && schluepfBereit());
  wertSetzen(Wert::Stufe, 9); assert(stufe() == Stufe::Erwachsen && variante() != Variante::Keine);
  // Stufe setzen stellt auch das Alter zurück: eine alte Figur bleibt Baby
  // (Fehler 2026-11-16: nach dem Zeitraffer war sie nach wenigen Minuten wieder Kuh)
  reset(); wertSetzen(Wert::Stufe, 4); entwicklungGezeigt();
  advance(30UL * 24 * 3600);                       // sehr alt
  wertSetzen(Wert::Stufe, 1); entwicklungGezeigt();
  advance(10 * 60);
  assert(stufe() == Stufe::Baby && state().alterSekunden < balance::BABY_BIS_SEK);
  assert(state().letzterRuf == UINT32_MAX);
  advance(balance::BABY_BIS_SEK);                  // nach einem Tag wird sie normal größer
  assert(stufe() == Stufe::Kind);
  wertSetzen(Wert::Stufe, 3); advance(60);
  assert(stufe() == Stufe::Jung);
  puts("OK");
}
