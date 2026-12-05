#include "web.h"

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

#include <ArduinoOTA.h>

#include "balance.h"
#include "battery.h"
#include "display.h"
#include "ota.h"
#include "storage.h"
#include "web_seite.h"
#include "figur.h"
#include "game_state.h"
#include "inhalte.h"
#include "uhr.h"
#include "version.h"

#if __has_include("wlan_geheim.h")
#include "wlan_geheim.h"
#endif
#ifndef WEB_PASSWORT
#define WEB_PASSWORT ""
#endif

namespace web {
namespace {

constexpr const char* BENUTZER = "eltern";

WebServer server(80);
bool laeuft = false;
uint32_t letzteAnfrage = 0;

const char* stimmungName(game::Mood m) {
  switch (m) {
    case game::Mood::Ei: return figur::NOCH_IM_EI;
    case game::Mood::Froehlich: return "fröhlich";
    case game::Mood::Normal: return "normal";
    case game::Mood::Hungrig: return "hungrig";
    case game::Mood::Traurig: return "traurig";
    case game::Mood::Muede: return "müde";
    case game::Mood::Schmutzig: return "schmutzig";
    case game::Mood::Krank: return "krank";
    case game::Mood::Schlaeft: return "schläft";
    default: return "im Kindergarten";
  }
}

// Text als JSON-String (mit Anführungszeichen) anhängen
void jsonText(String& out, const char* s) {
  out += '"';
  for (; *s; s++) {
    if (*s == '"' || *s == '\\') out += '\\';
    out += *s;
  }
  out += '"';
}

void feld(String& out, const char* name, const char* text) {
  out += '"'; out += name; out += "\":"; jsonText(out, text); out += ',';
}
void feld(String& out, const char* name, long zahl) {
  out += '"'; out += name; out += "\":"; out += zahl; out += ',';
}
void feld(String& out, const char* name, bool ja) {
  out += '"'; out += name; out += "\":"; out += ja ? "true" : "false"; out += ',';
}
template <size_t N>
void liste(String& out, const char* name, const char* const (&texte)[N]) {
  out += '"'; out += name; out += "\":[";
  for (size_t i = 0; i < N; i++) {
    if (i) out += ',';
    jsonText(out, texte[i]);
  }
  out += "],";
}

// Alles, was die Webseite über die Figur wissen muss (Namen und Texte aus figur.h)
void figurFeld(String& j) {
  j += "\"figur\":{";
  feld(j, "id", figur::ID);
  liste(j, "stufen", figur::STUFEN_KURZ);
  liste(j, "varianten", figur::VARIANTEN);  // Reihenfolge wie game::Variante
  feld(j, "artikel", figur::VARIANTE_ARTIKEL);
  feld(j, "ritualSerie", figur::RITUAL_SERIE);
  feld(j, "produkt", figur::PRODUKT_MEHRZAHL);
  feld(j, "belohnungGewonnen", figur::BELOHNUNG_GEWONNEN);
  feld(j, "belohnungBis", figur::BELOHNUNG_BIS);
  feld(j, "serieZiel", static_cast<long>(balance::RITUAL_SERIE_BELOHNUNG));
  j.setCharAt(j.length() - 1, '}');  // letztes Komma → Ende des Objekts
  j += ',';
}

bool erlaubt() {
  letzteAnfrage = millis();
  if (!mitPasswort()) return true;
  if (server.authenticate(BENUTZER, WEB_PASSWORT)) return true;
  server.requestAuthentication(BASIC_AUTH, figur::NAME);
  return false;
}

void zustandSenden() {
  if (!erlaubt()) return;
  const game::State& s = game::state();
  String j;
  j.reserve(1800);
  j += '{';
  feld(j, "name", inhalte::NAME);
  figurFeld(j);
  const game::Stufe st = game::stufe();
  feld(j, "stufe", game::stufeName(st));
  feld(j, "stufeIndex", static_cast<long>(st));
  {
    const uint32_t alter = s.alterSekunden;
    const uint32_t grenze = st == game::Stufe::Baby        ? balance::BABY_BIS_SEK
                            : st == game::Stufe::Kind ? balance::KIND_BIS_SEK
                            : st == game::Stufe::Jung   ? balance::JUNG_BIS_SEK
                            : st == game::Stufe::Ei ? balance::EI_SEK
                                                           : 0;
    feld(j, "naechsteStufeSek", static_cast<long>(grenze > alter ? grenze - alter : 0));
  }
  if (st == game::Stufe::Erwachsen) feld(j, "variante", game::variantenName(game::variante()));
  feld(j, "stimmung", stimmungName(game::mood()));
  feld(j, "hunger", static_cast<long>(s.hunger));
  feld(j, "laune", static_cast<long>(s.laune));
  feld(j, "energie", static_cast<long>(s.energie));
  feld(j, "sauberkeit", static_cast<long>(s.sauberkeit));
  feld(j, "schlaeft", s.schlaeft);
  feld(j, "krank", s.krank);
  feld(j, "rufOffen", s.rufOffen);
  feld(j, "haeufchen", static_cast<long>(s.haeufchen));
  feld(j, "gewicht", static_cast<long>(s.gewicht));
  feld(j, "alterSekunden", static_cast<long>(s.alterSekunden));
  feld(j, "sterne", static_cast<long>(s.sterne));
  feld(j, "produkte", static_cast<long>(s.produkte));
  feld(j, "ritualSerie", static_cast<long>(s.ritualSerie));
  feld(j, "belohnung", s.belohnung);
  feld(j, "lesestufe", static_cast<long>(s.lesestufe));
  feld(j, "rechenstufe", static_cast<long>(s.rechenstufe));
  feld(j, "lollies", static_cast<long>(s.lollies));
  feld(j, "pflegepunkte", static_cast<long>(s.pflegepunkte));
  feld(j, "punkteKuscheln", static_cast<long>(s.punkteKuscheln));
  feld(j, "punkteSnacks", static_cast<long>(s.punkteSnacks));
  feld(j, "punkteSpiele", static_cast<long>(s.punkteSpiele));
  feld(j, "punkteLesen", static_cast<long>(s.punkteLesen));
  // Lese-Abenteuer
  if (s.abenteuerNr < inhalte::echteAbenteuer()) {
    const inhalte::Abenteuer& a = inhalte::abenteuer(s.abenteuerNr);
    feld(j, "abenteuer", a.titel);
    feld(j, "kapitelGelesen", static_cast<long>(s.kapitelGelesen));
    feld(j, "kapitelFrei", static_cast<long>(s.kapitelFrei));
    feld(j, "kapitelAnzahl", static_cast<long>(a.anzahl));
  }
  feld(j, "forscherhut", (s.schaetze & 1) != 0);
  // Uhr und Gerät
  tm l;
  char text[32];
  if (uhr::lokal(uhr::jetzt(), l)) {
    strftime(text, sizeof(text), "%d.%m.%Y %H:%M", &l);
    feld(j, "uhr", text);
  }
  const zeitplan::Ruhe r = uhr::ruheBei(uhr::jetzt());
  feld(j, "ruhe", r == zeitplan::Ruhe::Nacht ? "Schlafenszeit" : r == zeitplan::Ruhe::Schule ? "Schulzeit" : "");
  feld(j, "akkuMv", static_cast<long>(battery::hatAkku() ? battery::millivolt() : 0));
  feld(j, "akkuProzent", static_cast<long>(battery::hatAkku() ? battery::prozent() : 0));
  feld(j, "usb", HWCDC::isPlugged());
  feld(j, "firmware", version::FIRMWARE);
  feld(j, "wlanDbm", static_cast<long>(WiFi.RSSI()));
  feld(j, "platz", ota::platz());
  feld(j, "aufPruefung", ota::aufPruefung());
  feld(j, "updateErlaubt", ota::stromOk());
  // Rekorde
  j += "\"rekorde\":[";
  for (uint8_t i = 0; i < static_cast<uint8_t>(game::Spiel::Count); i++) {
    if (i) j += ',';
    j += "{\"spiel\":";
    jsonText(j, game::spielName(static_cast<game::Spiel>(i)));
    j += ",\"wert\":";
    j += s.rekord[i];
    j += '}';
  }
  j += "]}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json; charset=utf-8", j);
}

void seiteSenden() {
  if (!erlaubt()) return;
  server.sendHeader("Cache-Control", "no-store");
  server.sendHeader("Content-Encoding", "gzip");
  server.send_P(200, "text/html; charset=utf-8", reinterpret_cast<const char*>(SEITE_GZ),
                SEITE_GZ_LEN);
}

// Display als 1024 Bytes (siehe display::abbild), für das Live-Bild der Seite
void bildSenden() {
  if (!erlaubt()) return;
  static uint8_t puffer[display::ABBILD_BYTES];
  display::abbild(puffer);
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "application/octet-stream", reinterpret_cast<const char*>(puffer),
                sizeof(puffer));
}

// ---- Firmware-Upload (POST /update, Datei im Feld „firmware“) ----
bool uploadErlaubt = false;
bool uploadOk = false;

void uploadTeil() {
  HTTPUpload& up = server.upload();
  switch (up.status) {
    case UPLOAD_FILE_START: {
      uploadErlaubt = !mitPasswort() || server.authenticate(BENUTZER, WEB_PASSWORT);
      uploadOk = false;
      if (!uploadErlaubt) return;
      letzteAnfrage = millis();
      const size_t groesse = static_cast<size_t>(server.header("X-Groesse").toInt());
      uploadOk = ota::uploadStart(groesse);
      break;
    }
    case UPLOAD_FILE_WRITE:
      if (uploadErlaubt && uploadOk) uploadOk = ota::uploadSchreiben(up.buf, up.currentSize);
      letzteAnfrage = millis();
      break;
    case UPLOAD_FILE_END:
      if (uploadErlaubt && uploadOk) uploadOk = ota::uploadEnde();
      break;
    case UPLOAD_FILE_ABORTED:
      ota::uploadAbbrechen();
      uploadOk = false;
      break;
  }
}

void uploadFertig() {
  if (!uploadErlaubt) {
    server.requestAuthentication(BASIC_AUTH, figur::NAME);
    return;
  }
  String j = "{\"ok\":";
  j += uploadOk ? "true" : "false";
  if (!uploadOk) {
    j += ",\"fehler\":";
    jsonText(j, ota::fehler()[0] ? ota::fehler() : "Upload abgebrochen");
  }
  j += '}';
  server.send(uploadOk ? 200 : 400, "application/json; charset=utf-8", j);
  if (uploadOk) ota::neustartIn(1500);  // Antwort soll noch beim Browser ankommen
}

// ---- Update aus pio (ArduinoOTA, Port 3232) ----
void netzOtaStarten() {
  ArduinoOTA.setHostname(figur::ID);
  ArduinoOTA.setMdnsEnabled(false);  // mDNS macht wlan schon
  if (mitPasswort()) ArduinoOTA.setPassword(WEB_PASSWORT);
  ArduinoOTA.setRebootOnSuccess(true);
  ArduinoOTA.onStart([] {
    storage::save();
    Serial.println("OTA (pio): Update startet");
    display::updateFortschritt(0);
  });
  ArduinoOTA.onProgress([](unsigned int fertig, unsigned int gesamt) {
    static uint8_t zuletzt = 255;
    const uint8_t p = gesamt ? fertig * 100 / gesamt : 0;
    if (p / 5 != zuletzt / 5 || zuletzt == 255) {
      zuletzt = p;
      display::updateFortschritt(p);
    }
  });
  ArduinoOTA.onEnd([] {
    ota::merkeNachUpdate();
    Serial.println("OTA (pio): fertig, Neustart");
  });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("OTA (pio): Fehler %u\n", e); });
  ArduinoOTA.begin();
}

}  // namespace

bool mitPasswort() { return strlen(WEB_PASSWORT) > 0; }

void starten() {
  if (laeuft) return;
  static bool eingerichtet = false;  // Handler nur einmal anmelden (sonst sammeln sie sich)
  if (!eingerichtet) {
    eingerichtet = true;
    server.on("/", HTTP_GET, seiteSenden);
    server.on("/api/zustand", HTTP_GET, zustandSenden);
    server.on("/api/bild", HTTP_GET, bildSenden);
    server.on("/update", HTTP_POST, uploadFertig, uploadTeil);
    static const char* kopfzeilen[] = {"X-Groesse", "Authorization"};
    server.collectHeaders(kopfzeilen, 2);
    server.onNotFound([] { server.send(404, "text/plain; charset=utf-8", "Gibt es nicht."); });
  }
  server.begin();
  netzOtaStarten();
  laeuft = true;
  Serial.printf("Webseite läuft: http://%s/ (oder http://%s.local/)\n",
                WiFi.localIP().toString().c_str(), figur::ID);
}

void stoppen() {
  if (!laeuft) return;
  server.stop();
  ArduinoOTA.end();
  laeuft = false;
}

void update() {
  if (!laeuft) return;
  server.handleClient();
  ArduinoOTA.handle();
}

uint32_t letzteAnfrageMs() { return letzteAnfrage; }

}  // namespace web
