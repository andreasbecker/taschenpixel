#include "wlan.h"

#include <Arduino.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include <esp_sntp.h>
#include <esp_system.h>
#include <esp_timer.h>
#include <string.h>
#include <sys/time.h>

#include "balance.h"
#include "battery.h"
#include "figur.h"
#include "storage.h"
#include "uhr.h"
#include "web.h"

#if __has_include("wlan_geheim.h")
#include "wlan_geheim.h"
#endif
#ifndef WLAN_NAME
#define WLAN_NAME ""
#endif
#ifndef WLAN_PASSWORT
#define WLAN_PASSWORT ""
#endif

namespace wlan {
namespace {

enum class Zustand : uint8_t {
  Ruhe,         // aus, noch nichts versucht
  Verbindet,
  HoltZeit,
  Fertig,       // Uhr gestellt, WLAN wieder aus
  KeinNetz,     // WLAN nicht gefunden
  FalschesPw,   // Verbindung abgelehnt
  KeineZeit,    // verbunden, aber keine Antwort vom Zeitserver
  AkkuSchwach,  // auf Akku unter WLAN_MIN_MV
  Gesperrt,     // nach Brownout-Reset
  WebLaeuft,    // Web-Modus: verbunden, Webseite erreichbar
};

constexpr const char* ZEITSERVER_1 = "de.pool.ntp.org";
constexpr const char* ZEITSERVER_2 = "pool.ntp.org";

// RTC_DATA_ATTR: übersteht den Deep Sleep, nach Kaltstart wieder 0 → sofort abgleichen
RTC_DATA_ATTR time_t letzterAbgleich = 0;  // erfolgreich
RTC_DATA_ATTR time_t letzterVersuch = 0;   // auch erfolglos

Zustand zustand = Zustand::Ruhe;
bool webModus = false;          // Eltern-Menü „WLAN an“
uint32_t letzterReconnectMs = 0;
uint32_t startMs = 0;
uint32_t letztePruefungMs = 0;

// Die Antwort des Zeitservers kommt in einer anderen Aufgabe (lwIP) an. Sie wird hier nur
// abgelegt und in update() übernommen – so stellt nur loop() die Uhr und kann
// power::uhrVerstellt() im selben Atemzug aufrufen (sonst zählte der Sprung von 1970
// auf heute als vergangene Spielzeit).
portMUX_TYPE sperre = portMUX_INITIALIZER_UNLOCKED;
volatile bool zeitDa = false;
timeval ntpZeit{};
int64_t ntpEmpfangenUs = 0;

bool stromOk() {
  return !battery::hatAkku() || HWCDC::isPlugged() || battery::millivolt() >= balance::WLAN_MIN_MV;
}

void abschalten() {
  esp_sntp_stop();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

void beenden(Zustand z) {
  if (zustand == Zustand::WebLaeuft) {
    web::stoppen();
    MDNS.end();
  }
  webModus = false;
  abschalten();
  zustand = z;
  Serial.printf("WLAN aus nach %lu ms (Zustand %u)\n", static_cast<unsigned long>(millis() - startMs),
                static_cast<unsigned>(z));
}

void starten() {
  if (!stromOk()) {
    zustand = Zustand::AkkuSchwach;
    return;
  }
  storage::save();  // falls die Spannung doch einbricht: nichts verlieren
  letzterVersuch = uhr::jetzt();
  zeitDa = false;
  startMs = millis();
  WiFi.persistent(false);  // Zugangsdaten nicht zusätzlich im Flash ablegen
  WiFi.setAutoReconnect(false);
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(figur::ID);
  WiFi.begin(WLAN_NAME, WLAN_PASSWORT);
  // Weniger Sendeleistung: kleinere Stromspitzen; viele SuperMinis verbinden sich so
  // auch zuverlässiger (bekanntes Antennenproblem bei voller Leistung).
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  zustand = Zustand::Verbindet;
  Serial.printf("WLAN verbinde mit \"%s\" ...\n", WLAN_NAME);
}

// Liegt eine Antwort des Zeitservers vor? Dann Uhr stellen (true).
bool zeitUebernehmen() {
  if (!zeitDa) return false;
  portENTER_CRITICAL(&sperre);
  timeval tv = ntpZeit;
  const int64_t seit = esp_timer_get_time() - ntpEmpfangenUs;
  zeitDa = false;
  portEXIT_CRITICAL(&sperre);
  // die Zeit, die seit der Antwort vergangen ist, dazurechnen
  const int64_t us = static_cast<int64_t>(tv.tv_usec) + seit;
  tv.tv_sec += static_cast<time_t>(us / 1000000);
  tv.tv_usec = static_cast<suseconds_t>(us % 1000000);
  uhr::stellenUtc(tv);
  letzterAbgleich = uhr::jetzt();
  return true;
}

bool faellig() {
  if (!eingerichtet() || zustand == Zustand::Gesperrt) return false;
  const time_t jetzt = uhr::jetzt();
  if (letzterVersuch != 0 && jetzt - letzterVersuch < static_cast<time_t>(balance::WLAN_WIEDERHOLEN_S))
    return false;
  if (uhr::gueltig() && letzterAbgleich != 0 &&
      jetzt - letzterAbgleich < static_cast<time_t>(balance::WLAN_ABGLEICH_ALLE_S))
    return false;
  return true;
}

}  // namespace
}  // namespace wlan

// Ersetzt die (schwach gelinkte) Funktion von ESP-IDF, die sonst selbst
// settimeofday() aufrufen würde. Läuft in der lwIP-Aufgabe.
extern "C" void sntp_sync_time(struct timeval* tv) {
  portENTER_CRITICAL(&wlan::sperre);
  wlan::ntpZeit = *tv;
  wlan::ntpEmpfangenUs = esp_timer_get_time();
  wlan::zeitDa = true;
  portEXIT_CRITICAL(&wlan::sperre);
}

namespace wlan {

bool eingerichtet() { return strlen(WLAN_NAME) > 0; }

bool beschaeftigt() {
  return zustand == Zustand::Verbindet || zustand == Zustand::HoltZeit ||
         zustand == Zustand::WebLaeuft;
}

void webAn() {
  if (!eingerichtet() || zustand == Zustand::Gesperrt || webAktiv()) return;
  if (beschaeftigt()) beenden(Zustand::Ruhe);  // laufenden Uhr-Abgleich neu starten
  webModus = true;
  starten();
  if (zustand != Zustand::Verbindet) webModus = false;  // z. B. Akku zu schwach
}

void webAus() {
  if (!webModus) return;
  beenden(Zustand::Ruhe);
}

bool webAktiv() { return webModus; }

bool webLaeuft() { return zustand == Zustand::WebLaeuft && WiFi.status() == WL_CONNECTED; }

void adresse(char* out, size_t len) { snprintf(out, len, "%s", WiFi.localIP().toString().c_str()); }

void begin(power::Wake) {
  if (esp_reset_reason() == ESP_RST_BROWNOUT) {
    zustand = Zustand::Gesperrt;
    Serial.println("WLAN gesperrt: letzter Neustart war ein Spannungseinbruch (Brownout)");
    return;
  }
  if (faellig()) starten();
}

void uhrHolen() {
  if (!eingerichtet() || beschaeftigt() || zustand == Zustand::Gesperrt) return;
  starten();
}

void update() {
  const uint32_t now = millis();
  switch (zustand) {
    case Zustand::Verbindet: {
      const wl_status_t s = WiFi.status();
      if (s == WL_CONNECTED) {
        Serial.printf("WLAN verbunden (%s, %d dBm), hole Uhrzeit\n",
                      WiFi.localIP().toString().c_str(), WiFi.RSSI());
        configTzTime(uhr::zeitzone(), ZEITSERVER_1, ZEITSERVER_2);  // Uhr immer mitnehmen
        if (webModus) {
          MDNS.begin(figur::ID);  // → http://<id>.local, bei Muhli http://muhli.local
          MDNS.addService("http", "tcp", 80);
          web::starten();
          zustand = Zustand::WebLaeuft;
        } else {
          zustand = Zustand::HoltZeit;
        }
      } else if (s == WL_NO_SSID_AVAIL) {
        beenden(Zustand::KeinNetz);
      } else if (s == WL_CONNECT_FAILED) {
        beenden(Zustand::FalschesPw);
      } else if (now - startMs >= balance::WLAN_TIMEOUT_MS) {
        beenden(Zustand::KeinNetz);
      }
      break;
    }
    case Zustand::HoltZeit:
      if (zeitUebernehmen()) {
        beenden(Zustand::Fertig);
      } else if (now - startMs >= balance::WLAN_TIMEOUT_MS) {
        beenden(Zustand::KeineZeit);
      }
      break;
    case Zustand::WebLaeuft:
      if (zeitUebernehmen()) esp_sntp_stop();  // Uhr gestellt, Zeitserver nicht mehr nötig
      web::update();
      if (WiFi.status() != WL_CONNECTED && now - letzterReconnectMs >= 10000) {
        letzterReconnectMs = now;  // Router weg? Alle 10 s neu verbinden
        WiFi.reconnect();
      }
      break;
    default:
      // Lange wach (z. B. am Ladekabel)? Einmal pro Minute nachsehen, ob es Zeit ist.
      if (now - letztePruefungMs >= 60000) {
        letztePruefungMs = now;
        if (faellig() && stromOk()) starten();
      }
      break;
  }
}

void statusText(char* out, size_t len) {
  if (!eingerichtet()) {
    snprintf(out, len, "WLAN nicht eingetragen");
    return;
  }
  switch (zustand) {
    case Zustand::Verbindet: snprintf(out, len, "WLAN verbindet ..."); return;
    case Zustand::HoltZeit: snprintf(out, len, "WLAN holt Uhrzeit ..."); return;
    case Zustand::KeinNetz: snprintf(out, len, "WLAN nicht gefunden"); return;
    case Zustand::FalschesPw: snprintf(out, len, "WLAN Passwort falsch?"); return;
    case Zustand::KeineZeit: snprintf(out, len, "WLAN: keine Uhrzeit"); return;
    case Zustand::AkkuSchwach: snprintf(out, len, "WLAN: Akku zu schwach"); return;
    case Zustand::Gesperrt: snprintf(out, len, "WLAN aus (Brownout)"); return;
    case Zustand::WebLaeuft: snprintf(out, len, "WLAN an (Webseite)"); return;
    default: break;
  }
  tm l;
  if (letzterAbgleich != 0 && uhr::lokal(letzterAbgleich, l)) {
    snprintf(out, len, "Uhr v. WLAN %02d:%02d", l.tm_hour, l.tm_min);
  } else {
    snprintf(out, len, "WLAN: B = Uhr holen");
  }
}

}  // namespace wlan
