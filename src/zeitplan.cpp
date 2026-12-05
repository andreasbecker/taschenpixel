#include "zeitplan.h"

#include "balance.h"

namespace zeitplan {

Plan standard() {
  Plan p{};
  p.schlafVon = balance::SCHLAF_VON;
  p.schlafBis = balance::SCHLAF_BIS;
  p.schuleVon = balance::SCHULE_VON;
  p.schuleBis = balance::SCHULE_BIS;
  p.schultage = balance::SCHULTAGE;
  p.schuleAn = true;
  return p;
}

bool imFenster(uint16_t von, uint16_t bis, uint16_t minute) {
  if (von == bis) return false;  // leeres Fenster
  if (von < bis) return minute >= von && minute < bis;
  return minute >= von || minute < bis;  // über Mitternacht
}

bool schultag(const Plan& p, uint8_t wday) { return p.schuleAn && (p.schultage & (1u << wday)); }

bool kapitelZeit(const Plan& p, uint8_t wday, uint16_t minute) {
  if (ruheBei(p, wday, minute) != Ruhe::Keine) return false;
  return !schultag(p, wday) || minute >= p.schuleBis;
}

bool ritualFenster(const Plan& p, uint8_t wday, uint16_t minute) {
  if (imFenster(p.schlafBis, balance::RITUAL_BIS, minute)) return true;
  return schultag(p, wday) && imFenster(p.schuleBis, balance::RITUAL_NACH_SCHULE_BIS, minute);
}

uint16_t ritualSchluss(const Plan& p, uint8_t wday) {
  return schultag(p, wday) ? balance::RITUAL_NACH_SCHULE_BIS : balance::RITUAL_BIS;
}

uint16_t tagNummer(int jahr, int monat, int tag) {
  // „days from civil“ (H. Hinnant): zählt Tage ab 1.3.0000, dann auf 1970 verschoben
  jahr -= monat <= 2;
  const int era = jahr / 400;
  const int yoe = jahr - era * 400;
  const int doy = (153 * (monat + (monat > 2 ? -3 : 9)) + 2) / 5 + tag - 1;
  const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return static_cast<uint16_t>(era * 146097 + doe - 719468);
}

Ruhe ruheBei(const Plan& p, uint8_t wday, uint16_t minute) {
  if (imFenster(p.schlafVon, p.schlafBis, minute)) return Ruhe::Nacht;
  if (schultag(p, wday) && imFenster(p.schuleVon, p.schuleBis, minute)) {
    return Ruhe::Schule;
  }
  return Ruhe::Keine;
}

}  // namespace zeitplan
