#pragma once
// Energie: Deep Sleep mit Wecken per Taster (GPIO 3/4/5) oder Timer.
// Liefert die vergangene Zeit – wach UND im Schlaf –, damit die Spielzeit weiterläuft.
//
// Im Deep Sleep ist fast alles aus (auch USB!). Beim Aufwachen startet das
// Programm komplett neu bei setup() – nur Flash (storage) und die RTC bleiben.

#include <stdint.h>

namespace power {

enum class Wake : uint8_t {
  Kaltstart,  // Strom an, RESET-Taste oder neu geflasht
  Taste,      // ein Taster hat geweckt
  Timer,      // regelmäßiges Aufwachen zum Nachsehen
};

Wake begin();                      // in setup() als Erstes aufrufen
uint32_t verschlafeneSekunden();   // Dauer des letzten Schlafs (nur zur Info), 0 bei Kaltstart
const char* name(Wake w);

// Volle Sekunden seit dem letzten Aufruf – auch über Deep Sleep hinweg.
// Angebrochene Sekunden gehen nicht verloren, sie zählen beim nächsten Mal mit.
// Bei Kaltstart beginnt die Zählung neu (die Uhr ist dann unbekannt).
uint32_t vergangeneSekunden();

// Die Uhr wurde um deltaSekunden verstellt (Eltern-Menü). Verschiebt die interne Marke
// mit, damit das Verstellen nicht als vergangene Spielzeit zählt.
void uhrVerstellt(int64_t deltaSekunden);

// Geht in den Deep Sleep. Kehrt nie zurück (nächster Start = setup()).
// weckenNachSekunden = 0: kein Timer, nur Wecken per Taste.
[[noreturn]] void schlafen(uint32_t weckenNachSekunden);

}  // namespace power
