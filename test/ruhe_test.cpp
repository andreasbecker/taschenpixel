#include <cassert>
#include <cstdio>
#include "game_state.h"
#include "zeitplan.h"
using namespace game;
using zeitplan::Ruhe;
int main() {
  auto p = zeitplan::standard();
  // Schlafenszeit über Mitternacht 19:30–7:00
  assert(zeitplan::ruheBei(p, 3, 19 * 60 + 29) == Ruhe::Keine);
  assert(zeitplan::ruheBei(p, 3, 19 * 60 + 30) == Ruhe::Nacht);
  assert(zeitplan::ruheBei(p, 3, 0) == Ruhe::Nacht);
  assert(zeitplan::ruheBei(p, 3, 6 * 60 + 59) == Ruhe::Nacht);
  assert(zeitplan::ruheBei(p, 3, 7 * 60) == Ruhe::Keine);
  // Schule Mo–Fr 7:45–13:00, nicht am Wochenende, nicht in den Ferien
  assert(zeitplan::ruheBei(p, 1, 7 * 60 + 45) == Ruhe::Schule);  // Montag
  assert(zeitplan::ruheBei(p, 5, 12 * 60 + 59) == Ruhe::Schule); // Freitag
  assert(zeitplan::ruheBei(p, 5, 13 * 60) == Ruhe::Keine);
  assert(zeitplan::ruheBei(p, 6, 9 * 60) == Ruhe::Keine);        // Samstag
  assert(zeitplan::ruheBei(p, 0, 9 * 60) == Ruhe::Keine);        // Sonntag
  p.schuleAn = false;
  assert(zeitplan::ruheBei(p, 1, 9 * 60) == Ruhe::Keine);
  assert(!zeitplan::imFenster(600, 600, 600));

  // Werte frieren in der Schule ein, kein Ruf
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Hunger, 0);
  advance(3 * 3600, Ruhe::Schule);
  assert(mood() == Mood::Kindergarten && !brauchtHilfe() && !rufFaellig());
  assert(state().laune == 3 && state().energie == 4);
  // Nachts: schlafend lädt Energie, sonst friert alles ein
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Energie, 1); einschlafen();
  advance(30 * 60, Ruhe::Nacht);  // 15 min pro Herz
  assert(state().energie == 3 && state().hunger == 3);
  advance(3600, Ruhe::Nacht);       // voll – aber nachts weckt das niemanden
  assert(state().energie == 4 && state().schlaeft && !ausgeschlafen());
  aufwachen(); assert(!state().schlaeft);
  // nachts wach (Licht an): nichts sinkt, kein Ruf
  wertSetzen(Wert::Hunger, 0);
  advance(4 * 3600, Ruhe::Nacht);
  assert(state().laune == 3 && state().energie == 4 && !rufFaellig());
  // Häufchen-Countdown friert in der Schule ein
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Hunger, 1); mahlzeit(); uint16_t in = state().haeufchenInMin;
  advance(5 * 3600, Ruhe::Schule); assert(state().haeufchenInMin == in && state().haeufchen == 0);
  // Ruf vor der Ruhezeit kostet in der Ruhezeit keine Laune
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); wertSetzen(Wert::Hunger, 0); wertSetzen(Wert::Laune, 4); rufMerken();
  advance(30 * 60, Ruhe::Nacht); assert(state().laune == 4);
  puts("OK");
}
