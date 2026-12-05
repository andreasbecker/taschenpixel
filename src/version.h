#pragma once
// Firmware-Version, angezeigt im Eltern-Menü unter „Info“.
// Bei jedem Schritt, der aufs Board geht, hochzählen.

namespace version {

constexpr const char* FIRMWARE = "0.35";     // 0.35 = Eltern-Menü (statt Papa-Menü), Web-Benutzer „eltern“
constexpr const char* GEBAUT = __DATE__;     // z. B. "Nov 14 2026"

}  // namespace version
