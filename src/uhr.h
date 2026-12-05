#pragma once
// Uhrzeit (Spieldesign Abschnitt 8): wird per WLAN/NTP (wlan) oder im Eltern-Menü gestellt
// und läuft dann über die RTC weiter – auch im Deep Sleep und nach RESET/Flashen.
// Nur nach Strom weg ist sie unbekannt: dann „--:--“ und keine Ruhezeiten.

#include <stdint.h>
#include <sys/time.h>
#include <time.h>

#include "zeitplan.h"

namespace uhr {

void begin();          // Zeitzone Europe/Berlin setzen, Ruhezeiten aus dem Flash laden
bool gueltig();        // ist die Uhr gestellt?
time_t jetzt();        // Sekunden seit 1970 (UTC)
bool lokal(time_t t, tm& out);  // Ortszeit (mit Sommerzeit); false, wenn ungültig

// Stellt die Uhr auf die angegebene Ortszeit (Monat 1–12).
void stellen(int jahr, int monat, int tag, int stunde, int minute);
// Stellt die Uhr auf eine UTC-Zeit (aus dem Internet, wlan).
void stellenUtc(const timeval& tv);
const char* zeitzone();  // POSIX-Zeitzone (Europe/Berlin), für configTzTime

// Ruhezeiten
zeitplan::Plan& plan();
void planSpeichern();
zeitplan::Ruhe ruheBei(time_t t);  // Keine, wenn die Uhr nicht gestellt ist

// Melken
uint16_t tagNummer(time_t t);       // heutiger Tag (zeitplan::tagNummer), 0 wenn ungültig
bool ritualFenster(time_t t);          // jetzt ist Melkzeit (false, wenn Uhr ungültig)
bool ritualSchluss(time_t t);
bool kapitelZeit(time_t t);          // ein neues Lese-Kapitel darf kommen (false ohne Uhr)          // genau die Minute, in der die letzte Melkzeit endet

}  // namespace uhr
