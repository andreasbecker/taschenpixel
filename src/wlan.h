#pragma once
// WLAN (Schritt 29): holt die Uhrzeit per NTP aus dem Internet.
// WLAN ist nur kurz an – verbinden, Zeit holen, wieder aus –, weil es viel Strom zieht
// (Sendespitzen ~0,3 A, nah an der Akku-Grenze). Zugangsdaten in include/wlan_geheim.h.
//
// Wann: nach dem Einschalten (Uhr unbekannt) und dann einmal am Tag beim nächsten
// Aufwachen. Nach einem Fehlschlag frühestens nach WLAN_WIEDERHOLEN_S erneut.
// Auf Akku nur ab WLAN_MIN_MV. Nach einem Brownout-Reset (Spannungseinbruch) bis zum
// nächsten Kaltstart gar nicht mehr – sonst könnte sich das endlos wiederholen.

#include <stddef.h>

#include "power.h"

namespace wlan {

void begin(power::Wake wake);  // nach uhr::begin() und storage::load()
void update();                 // in loop()

bool eingerichtet();   // WLAN-Name in wlan_geheim.h eingetragen?
bool beschaeftigt();   // gerade aktiv → noch nicht schlafen gehen
void uhrHolen();       // sofort versuchen (Eltern-Menü „Info“, B)

// Eltern-Menü „WLAN an“ (Schritt 30): verbinden und die Webseite (web) starten.
// Bleibt an bis webAus() (app schaltet nach WEB_AUS_NACH_MS ohne Taste/Aufruf ab).
void webAn();
void webAus();
bool webAktiv();      // Web-Modus eingeschaltet (auch während des Verbindens)
bool webLaeuft();     // verbunden, Seite erreichbar
void adresse(char* out, size_t len);  // IP-Adresse, z. B. "192.168.4.65"

// Kurzer Zustand für das Eltern-Menü (passt in eine Zeile mit 6x10-Schrift)
void statusText(char* out, size_t len);

}  // namespace wlan
