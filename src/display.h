#pragma once
// Anzeige: zeichnet den aktuellen View (app.h) auf das SH1106-OLED.
// Entscheidet nichts selbst – nur Darstellung. Layout: docs/spieldesign.md, Abschnitt 2.

#include <stdint.h>

#include "app.h"
#include "inhalte.h"

namespace display {

void begin();
void draw(const app::View& view, uint32_t now);
void akkuLeer();  // Hinweis „Akku leer – bitte laden“ (vor dem Abschalten)
void aus();       // Display in den Stromsparmodus
void updateFortschritt(uint8_t prozent);  // OTA: „Update 45 %“ mit Balken, sofort gezeigt

// Für die Webseite: zeichnet den Hauptbildschirm (wie gerade auf dem Gerät, ohne Menü-Zustand
// zu ändern) in den Puffer und kopiert ihn nach out (1024 Bytes, U8g2-Format: 8 Zeilen à
// 128 Bytes, jedes Byte = 8 Pixel senkrecht, Bit 0 oben). Schickt nichts ans Display –
// das nächste draw() malt wieder den echten Bildschirm.
constexpr uint16_t ABBILD_BYTES = 1024;
void abbild(uint8_t* out);

// Lesen: auf wie viele Bildschirme verteilt sich diese Seite (Umbruch mit der Lese-Schrift)?
uint8_t leseTeile(const inhalte::Seite& seite);

}  // namespace display
