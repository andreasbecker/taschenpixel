#include <cstdio>
#include <cassert>
#include "game_state.h"
using namespace game;
static void show(const char* t){auto&s=state();printf("%-28s H%u L%u E%u S%u schlaeft=%d alter=%us mood=%d\n",t,s.hunger,s.laune,s.energie,s.sauberkeit,s.schlaeft,(unsigned)s.alterSekunden,(int)mood());}
int main(){
  reset(); wertSetzen(Wert::Stufe, 2); entwicklungGezeigt(); show("Start");
  advance(59); assert(state().hunger==3); 
  advance(1);  show("nach 60 s");
  advance(119*60); show("nach 2 h (Hunger -1)"); assert(state().hunger==2);
  assert(mahlzeit()==Result::Ok); assert(state().hunger==3);
  assert(mahlzeit()==Result::Ok); assert(mahlzeit()==Result::Satt); show("2x gegessen, dann satt");
  assert(kuscheln()==Result::Ok); assert(kuscheln()==Result::KeineWirkung); show("gekuschelt");
  advance(10*3600); show("nach 10 h wach");
  assert(brauchtHilfe());
  lichtUmschalten(); uint8_t h=state().hunger; advance(3*3600); show("3 h geschlafen");
  assert(state().hunger==h); assert(mahlzeit()==Result::Schlaeft);
  lichtUmschalten(); advance(86400); show("1 Tag später"); printf("alterTage=%u\n",(unsigned)alterTage());
  puts("OK");
}
