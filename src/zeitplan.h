#pragma once
// Ruhezeiten (Spieldesign Abschnitt 8): Schlafenszeit und Schulzeit.
// Reine Logik ohne Arduino – lässt sich am Mac testen.

#include <stdint.h>

namespace zeitplan {

enum class Ruhe : uint8_t {
  Keine,
  Nacht,   // Schlafenszeit: die Figur schläft, Werte frieren ein (Energie lädt)
  Schule,  // Schulzeit: die Figur ist „im Kindergarten“, Werte frieren ein
};

// Einstellbar im Eltern-Menü, gespeichert im Flash (storage).
struct Plan {
  uint16_t schlafVon;  // Minuten seit Mitternacht
  uint16_t schlafBis;
  uint16_t schuleVon;
  uint16_t schuleBis;
  uint8_t schultage;   // Bit n = Wochentag n (0 = Sonntag, wie tm_wday)
  bool schuleAn;       // aus = Ferien
};

// Bei jeder Änderung an Plan hochzählen – alte gespeicherte Pläne werden verworfen.
constexpr uint8_t PLAN_VERSION = 1;

Plan standard();

// Liegt minute (seit Mitternacht) im Fenster [von, bis)? Fenster über Mitternacht
// (von > bis, z. B. 19:30–7:00) werden richtig behandelt.
bool imFenster(uint16_t von, uint16_t bis, uint16_t minute);

// Schultag laut Plan (Schule an und Wochentag ausgewählt)?
bool schultag(const Plan& p, uint8_t wday);

// Melken (Spieldesign 4a): vom Aufwachen bis RITUAL_BIS, an Schultagen zusätzlich
// nach der Schule bis RITUAL_NACH_SCHULE_BIS.
bool ritualFenster(const Plan& p, uint8_t wday, uint16_t minute);
uint16_t ritualSchluss(const Plan& p, uint8_t wday);  // Ende des letzten Fensters am Tag

// Lese-Abenteuer (Spieldesign 7.2): Ein neues Kapitel kommt „nach der Schulzeit“ –
// keine Ruhezeit und an Schultagen erst ab Schulende.
bool kapitelZeit(const Plan& p, uint8_t wday, uint16_t minute);

// Tage seit 1.1.1970 für ein Datum (Monat 1–12). Aufeinanderfolgende Tage = +1,
// auch über Monats- und Jahreswechsel – für die Melk-Serie.
uint16_t tagNummer(int jahr, int monat, int tag);

// Welche Ruhe gilt an Wochentag wday (0 = Sonntag) zur Minute minute?
Ruhe ruheBei(const Plan& p, uint8_t wday, uint16_t minute);

}  // namespace zeitplan
