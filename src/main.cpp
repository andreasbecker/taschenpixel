// Taschenpixel – Firmware-Einstieg (setup/loop)
//
// Aufbau (jedes Modul eine Aufgabe):
//   input       Taster: Entprellung, kurz/lang          (src/input.*)
//   sound       Buzzer: Töne/Melodien im Hintergrund     (src/sound.*, src/melodies.h)
//   game_state  Spielregeln und Werte                   (src/game_state.*, src/balance.h)
//   app         Bedienung: Menü, Bildschirme, Animation  (src/app.*)
//   display     Zeichnen auf dem OLED                    (src/display.*, src/sprites.h)
//   storage     Spielstand im Flash (Preferences)        (src/storage.*)
//   power       Deep Sleep, Wecken, vergangene Zeit      (src/power.*)
//   uhr         Uhrzeit, Zeitzone, Ruhezeiten            (src/uhr.*, src/zeitplan.*)
//   wlan        Uhrzeit per WLAN/NTP, nur kurz an        (src/wlan.*)
//
// Ablauf: Display geht nach 30 s ohne Taste aus → Spielstand speichern → Deep Sleep.
// Wecken per Taste (Display an) oder alle 15 min per Timer (unsichtbar nachsehen,
// Zeit verrechnen, ggf. rufen). Jedes Wecken startet wieder bei setup().

#include <Arduino.h>

#include "app.h"
#include "balance.h"
#include "battery.h"
#include "display.h"
#include "figur.h"
#include "game_state.h"
#include "input.h"
#include "ota.h"
#include "power.h"
#include "sound.h"
#include "storage.h"
#include "uhr.h"
#include "wlan.h"

constexpr uint32_t FRAME_MS = 50;  // 20 Bilder pro Sekunde

// Akku leer (und nicht am USB des Boards): Spielstand sichern, Hinweis zeigen,
// schlafen bis zum Wecken per Taste – kein Timer mehr, um den Akku zu schonen.
void akkuLeerAbschalten(bool hinweisZeigen) {
  Serial.printf("Akku leer (%u mV) – schalte ab\n", battery::millivolt());
  storage::save();
  if (hinweisZeigen) {
    display::akkuLeer();
    delay(4000);
  }
  display::aus();
  ota::gutMarkieren();
  power::schlafen(0);
}

bool akkuKritisch() { return battery::leer() && !HWCDC::isPlugged(); }

void setup() {
  const power::Wake wake = power::begin();
  input::begin();  // früh, damit die Wecktaste sicher erkannt wird
  battery::begin();
  Serial.begin(115200);
  // Nie auf USB warten: Steckt das Kabel am Mac, ohne dass jemand die Ausgaben liest,
  // würde jede Ausgabe sonst bis zu 2 s blockieren (Tasten reagieren dann nicht).
  // Ausgaben, die nicht in den Puffer passen, gehen verloren – egal für Debug-Text.
  Serial.setTxTimeoutMs(0);
  ota::begin();  // neue Firmware nach einem Update? (Rückfall-Schutz)
  uhr::begin();  // Zeitzone + Ruhezeiten; die Uhr selbst läuft in der RTC weiter

  const bool geladen = storage::load();
  if (!geladen) game::reset();
  Serial.printf("%s startet (%s, %s, %lu s geschlafen)\n", figur::NAME, power::name(wake),
                geladen ? "Spielstand geladen" : "neues Spiel",
                static_cast<unsigned long>(power::verschlafeneSekunden()));

  display::begin();
  if (akkuKritisch()) akkuLeerAbschalten(wake != power::Wake::Timer);
  sound::begin();
  app::begin(wake);
  wlan::begin(wake);  // holt ggf. die Uhrzeit (läuft im Hintergrund weiter)
  if (ota::nachUpdate()) app::webOeffnen();  // Webseite soll die neue Version gleich sehen
}

void loop() {
  battery::update();
  if (akkuKritisch()) akkuLeerAbschalten(true);

  input::update();
  wlan::update();
  ota::update();
  app::update();
  sound::update();

  const uint32_t now = millis();
  static uint32_t lastFrame = 0;
  if (now - lastFrame >= FRAME_MS) {
    lastFrame = now;
    display::draw(app::view(), now);
  }

  static uint32_t lastSave = now;
  if (now - lastSave >= balance::SPEICHERN_ALLE_MS) {
    lastSave = now;
    storage::save();
  }

  if (app::schlafBereit() && !wlan::beschaeftigt()) {
    display::draw(app::view(), now);  // schaltet das Display sicher aus
    storage::save();
    ota::gutMarkieren();  // sauber bis zum Schlaf gekommen = die Firmware läuft
    power::schlafen(balance::WECKINTERVALL_S);
  }
  delay(1);
}
