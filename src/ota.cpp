#include "ota.h"

#include <Arduino.h>
#include <Update.h>
#include <esp_ota_ops.h>
#include <esp_system.h>

#include "balance.h"
#include "battery.h"
#include "display.h"
#include "storage.h"

// Arduino würde eine neue Firmware sonst gleich beim Start als gut markieren.
// Wir prüfen erst, ob sie eine Weile läuft (ota::update).
extern "C" bool verifyRollbackLater() { return true; }

namespace ota {
namespace {

// Übersteht ESP.restart() (nicht Strom weg): Nach dem Update gleich wieder „WLAN an“,
// damit die Webseite die neue Version sieht.
constexpr uint32_t MERKER = 0x4D55484C;  // "MUHL"
RTC_NOINIT_ATTR uint32_t nachUpdateMerker;

bool pruefung = false;      // neue Firmware wartet auf Bestätigung
uint32_t neustartUm = 0;    // millis(), 0 = keiner geplant
bool schreibt = false;
size_t gesamt = 0;
size_t geschrieben = 0;
uint8_t gezeigt = 255;      // zuletzt auf dem Display gezeigter Fortschritt
char grund[64] = "";

void setzeFehler(const char* text) {
  snprintf(grund, sizeof(grund), "%s", text);
  Serial.printf("OTA-Fehler: %s\n", grund);
}

void fortschrittZeigen() {
  const uint8_t p = prozent();
  if (p / 5 == gezeigt / 5 && gezeigt != 255) return;  // nur alle 5 %
  gezeigt = p;
  display::updateFortschritt(p);
}

}  // namespace

void begin() {
  const esp_partition_t* lauf = esp_ota_get_running_partition();
  esp_ota_img_states_t zustand;
  if (esp_ota_get_state_partition(lauf, &zustand) == ESP_OK &&
      zustand == ESP_OTA_IMG_PENDING_VERIFY) {
    pruefung = true;
    Serial.printf("Neue Firmware in %s – gilt nach %lu s Laufzeit als gut\n", lauf->label,
                  static_cast<unsigned long>(balance::OTA_PRUEF_MS / 1000));
  }
}

void gutMarkieren() {
  if (!pruefung) return;
  esp_ota_mark_app_valid_cancel_rollback();
  pruefung = false;
  Serial.println("Neue Firmware als gut markiert");
}

void update() {
  if (pruefung && millis() >= balance::OTA_PRUEF_MS) gutMarkieren();
  if (neustartUm != 0 && static_cast<int32_t>(millis() - neustartUm) >= 0) {
    storage::save();
    Serial.println("Neustart mit der neuen Firmware");
    Serial.flush();
    delay(100);
    ESP.restart();
  }
}

bool stromOk() {
  return !battery::hatAkku() || HWCDC::isPlugged() || battery::millivolt() >= balance::OTA_MIN_MV;
}

bool aufPruefung() { return pruefung; }

const char* platz() { return esp_ota_get_running_partition()->label; }

bool laeuft() { return schreibt; }

uint8_t prozent() {
  if (gesamt == 0) return 0;
  return static_cast<uint8_t>(geschrieben * 100 / gesamt);
}

bool uploadStart(size_t groesse) {
  grund[0] = 0;
  if (!stromOk()) {
    setzeFehler("Akku zu schwach – bitte Ladekabel anstecken");
    return false;
  }
  storage::save();  // falls etwas schiefgeht: Spielstand ist sicher
  if (!Update.begin(groesse ? groesse : UPDATE_SIZE_UNKNOWN, U_FLASH)) {
    setzeFehler(Update.errorString());
    return false;
  }
  schreibt = true;
  gesamt = groesse;
  geschrieben = 0;
  gezeigt = 255;
  Serial.printf("OTA: Update startet (%u Bytes)\n", static_cast<unsigned>(groesse));
  fortschrittZeigen();
  return true;
}

bool uploadSchreiben(const uint8_t* daten, size_t len) {
  if (!schreibt) return false;
  if (Update.write(const_cast<uint8_t*>(daten), len) != len) {
    setzeFehler(Update.errorString());
    uploadAbbrechen();
    return false;
  }
  geschrieben += len;
  fortschrittZeigen();
  return true;
}

bool uploadEnde() {
  if (!schreibt) return false;
  schreibt = false;
  if (!Update.end(true)) {  // prüft die Prüfsumme und stellt den neuen Platz als Startplatz ein
    setzeFehler(Update.errorString());
    return false;
  }
  Serial.printf("OTA: %u Bytes geschrieben, fertig\n", static_cast<unsigned>(geschrieben));
  gesamt = geschrieben;
  return true;
}

void uploadAbbrechen() {
  if (schreibt) Update.abort();
  schreibt = false;
}

const char* fehler() { return grund; }

void neustartIn(uint32_t ms) {
  merkeNachUpdate();
  neustartUm = millis() + ms;
}

void merkeNachUpdate() { nachUpdateMerker = MERKER; }

bool nachUpdate() {
  const bool ja = nachUpdateMerker == MERKER && esp_reset_reason() == ESP_RST_SW;
  nachUpdateMerker = 0;
  return ja;
}

}  // namespace ota
