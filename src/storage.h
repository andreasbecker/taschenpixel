#pragma once
// Speicherung: legt game::State dauerhaft im Flash ab (Preferences/NVS).
// Übersteht Deep Sleep, Ausschalten und neues Flashen der Firmware.

#include "zeitplan.h"

namespace storage {

// Lädt den Spielstand in game_state. false = kein (passender) Stand → neues Spiel.
bool load();

// Speichert, aber nur wenn sich seit dem letzten Speichern etwas geändert hat
// (schont den Flash).
void save();

// Ruhezeiten (Eltern-Menü). false = nichts gespeichert → Standardwerte behalten.
bool ladeZeitplan(zeitplan::Plan& plan);
void speichereZeitplan(const zeitplan::Plan& plan);

// Löscht den Spielstand (für das Eltern-Menü „Spielstand zurücksetzen“).
void clear();

}  // namespace storage
