#pragma once
// Firmware-Update übers WLAN (Schritt 31).
//
// Zwei Wege, beide nur im Eltern-Menü „WLAN an“:
//   - Webseite: .bin-Datei hochladen (web → uploadStart/Schreiben/Ende)
//   - pio:      `pio run -e ota -t upload` (ArduinoOTA, in web gestartet)
//
// Sicherheit:
//   - Nur am Kabel oder mit Akku ≥ OTA_MIN_MV (stromOk).
//   - Die neue Firmware landet im freien Programm-Platz; die laufende bleibt unberührt.
//   - Rückfall: Nach dem Neustart gilt die neue Firmware erst als gut, wenn sie
//     OTA_PRUEF_MS lang läuft (oder vorher sauber schlafen geht). Startet sie vorher neu
//     (Absturz, Hänger, Spannungseinbruch), nimmt der Bootloader wieder die alte.

#include <stddef.h>
#include <stdint.h>

namespace ota {

void begin();         // in setup(): meldet, ob eine neue Firmware auf Prüfung wartet
void update();        // in loop(): als gut markieren, geplanten Neustart ausführen
void gutMarkieren();  // vor dem Deep Sleep (ein Schlaf-Wecken wäre sonst ein „Absturz“)

bool stromOk();             // Update jetzt erlaubt?
bool aufPruefung();         // läuft gerade eine neue Firmware, die noch nicht bestätigt ist?
const char* platz();        // laufender Programm-Platz, "app0" oder "app1"
bool laeuft();              // gerade wird ein Update geschrieben
uint8_t prozent();          // Fortschritt des laufenden Updates

// Upload über die Webseite. Bei false steht der Grund in fehler().
bool uploadStart(size_t groesse);  // groesse 0 = unbekannt
bool uploadSchreiben(const uint8_t* daten, size_t len);
bool uploadEnde();
void uploadAbbrechen();
const char* fehler();

void neustartIn(uint32_t ms);  // nach erfolgreichem Update (Antwort soll noch rausgehen)
void merkeNachUpdate();        // vor dem Neustart: danach gleich wieder „WLAN an“
bool nachUpdate();             // einmalig true nach einem Update-Neustart

}  // namespace ota
