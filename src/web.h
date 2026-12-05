#pragma once
// Kleine Webseite im WLAN (Schritt 30/31): zeigt den Zustand der Figur.
//   /              Seite (lädt alle 5 s /api/zustand nach)
//   /api/zustand   alle Werte als JSON
//   /api/bild      Display als 1024 Bytes (Live-Bild)
//   POST /update   Firmware hochladen (ota), danach Neustart
// Außerdem ArduinoOTA (Port 3232) für `pio run -e ota -t upload`.
// Die Seite selbst steht in web/index.html (gzip-komprimiert in src/web_seite.h).
// Geschützt mit Benutzer „eltern“ und WEB_PASSWORT aus include/wlan_geheim.h
// (leer = ohne Passwort). Läuft nur, solange wlan im Web-Modus ist.

#include <stdint.h>

namespace web {

void starten();
void stoppen();
void update();                // in loop(), beantwortet Anfragen
uint32_t letzteAnfrageMs();   // millis() des letzten Aufrufs (0 = noch keiner)
bool mitPasswort();

}  // namespace web
