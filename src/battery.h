#pragma once
// Akku: misst die LiPo-Spannung über den Spannungsteiler an GPIO 0
// (Verdrahtung: docs/verdrahtung.md, Schritt 7).
// Ohne Akku (nur USB) misst der Pin ~0 V → hatAkku() == false, kein Symbol.

#include <stdint.h>

namespace battery {

void begin();      // erste Messung sofort
void update();     // misst alle AKKU_MESSEN_ALLE_MS neu

bool hatAkku();
uint16_t millivolt();  // Akkuspannung (nach dem Teiler zurückgerechnet)
uint8_t prozent();     // 0–100, grob nach LiPo-Entladekurve
bool leer();           // Akku da und unter AKKU_LEER_MV

}  // namespace battery
