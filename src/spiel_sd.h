#pragma once
// Minispiel „Schnell-Drücker“ (Spieldesign 6a, Nr. 7).
// „Warte … warte …“, nach zufälliger Zeit „JETZT!“ → so schnell wie möglich B drücken.
// Zu früh = ausgetrickst. SD_RUNDEN Runden, Sterne je nach Tempo, Rekord = Bestzeit (ms).
//
// app ruft start(), druecken(now) (B gerade heruntergedrückt) und update(); display zeichnet.

#include <stdint.h>

#include "game_state.h"

namespace spiel_sd {

enum class Phase : uint8_t {
  Erklaerung,  // „Drücke B bei JETZT!“ – A startet
  Warten,      // „Warte …“ – jetzt drücken ist zu früh
  Jetzt,       // „JETZT!“ – Zeit läuft
  Treffer,     // Zeit der Runde zeigen
  ZuFrueh,     // ausgetrickst
  ZuLangsam,   // nach SD_ZU_LANGSAM_MS nicht gedrückt
  Ende,
};

struct Zustand {
  Phase phase;
  uint8_t runde;          // 1 … SD_RUNDEN
  uint16_t zeitMs;        // Reaktionszeit der Runde (Phase::Treffer)
  uint16_t bestzeit;      // beste Zeit in diesem Spiel, 0 = noch keine
  uint8_t sterne;         // gesammelt in diesem Spiel
  uint8_t ergebnisse[8];  // je Runde: 0 = verpasst/zu früh, sonst Sterne der Runde (1–3)
  uint32_t phaseStart;    // millis()
  uint32_t jetztUm;       // wann „JETZT!“ kommt
  game::SpielErgebnis ergebnis;  // gilt in Phase::Ende
};

void start(uint32_t now);  // zeigt erst die Erklärung
void los(uint32_t now);    // A in der Erklärung: erste Runde beginnt
void druecken(uint32_t now);
bool update(uint32_t now);  // false, sobald das Kind im Ende-Bildschirm eine Taste gedrückt hat
void weiter();
const Zustand& zustand();

}  // namespace spiel_sd
