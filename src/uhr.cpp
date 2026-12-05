#include "uhr.h"

#include <Arduino.h>
#include <stdlib.h>
#include <sys/time.h>

#include "power.h"
#include "storage.h"

namespace uhr {
namespace {

// Mitteleuropa mit Sommerzeit (letzter So im März 2:00 → letzter So im Oktober 3:00)
constexpr const char* ZEITZONE = "CET-1CEST,M3.5.0,M10.5.0/3";

// Alles vor 2025 heißt: Die Uhr wurde nie gestellt (startet nach Strom weg bei 1970).
constexpr time_t GUELTIG_AB = 1735689600;  // 1.1.2025

zeitplan::Plan derPlan = zeitplan::standard();

}  // namespace

void begin() {
  setenv("TZ", ZEITZONE, 1);
  tzset();
  storage::ladeZeitplan(derPlan);
}

time_t jetzt() { return time(nullptr); }

bool gueltig() { return jetzt() >= GUELTIG_AB; }

bool lokal(time_t t, tm& out) {
  if (t < GUELTIG_AB) return false;
  localtime_r(&t, &out);
  return true;
}

void stellen(int jahr, int monat, int tag, int stunde, int minute) {
  tm t{};
  t.tm_year = jahr - 1900;
  t.tm_mon = monat - 1;
  t.tm_mday = tag;
  t.tm_hour = stunde;
  t.tm_min = minute;
  t.tm_isdst = -1;  // Sommerzeit selbst bestimmen
  const time_t neu = mktime(&t);
  const time_t alt = jetzt();
  timeval tv{neu, 0};
  settimeofday(&tv, nullptr);
  power::uhrVerstellt(static_cast<int64_t>(neu) - static_cast<int64_t>(alt));
  Serial.printf("Uhr gestellt: %04d-%02d-%02d %02d:%02d\n", jahr, monat, tag, stunde, minute);
}

void stellenUtc(const timeval& tv) {
  timeval alt;
  gettimeofday(&alt, nullptr);
  settimeofday(&tv, nullptr);
  const int64_t deltaUs = (static_cast<int64_t>(tv.tv_sec) - alt.tv_sec) * 1000000 +
                          (static_cast<int64_t>(tv.tv_usec) - alt.tv_usec);
  power::uhrVerstellt((deltaUs + (deltaUs >= 0 ? 500000 : -500000)) / 1000000);
  tm l;
  localtime_r(&tv.tv_sec, &l);
  Serial.printf("Uhr per WLAN: %04d-%02d-%02d %02d:%02d:%02d (%+lld s)\n", l.tm_year + 1900,
                l.tm_mon + 1, l.tm_mday, l.tm_hour, l.tm_min, l.tm_sec,
                static_cast<long long>(deltaUs / 1000000));
}

const char* zeitzone() { return ZEITZONE; }

zeitplan::Plan& plan() { return derPlan; }

void planSpeichern() { storage::speichereZeitplan(derPlan); }

zeitplan::Ruhe ruheBei(time_t t) {
  tm l;
  if (!lokal(t, l)) return zeitplan::Ruhe::Keine;
  return zeitplan::ruheBei(derPlan, static_cast<uint8_t>(l.tm_wday),
                           static_cast<uint16_t>(l.tm_hour * 60 + l.tm_min));
}

uint16_t tagNummer(time_t t) {
  tm l;
  if (!lokal(t, l)) return 0;
  return zeitplan::tagNummer(l.tm_year + 1900, l.tm_mon + 1, l.tm_mday);
}

bool ritualFenster(time_t t) {
  tm l;
  if (!lokal(t, l)) return false;
  return zeitplan::ritualFenster(derPlan, static_cast<uint8_t>(l.tm_wday),
                               static_cast<uint16_t>(l.tm_hour * 60 + l.tm_min));
}

bool kapitelZeit(time_t t) {
  tm l;
  if (!lokal(t, l)) return false;
  return zeitplan::kapitelZeit(derPlan, static_cast<uint8_t>(l.tm_wday),
                               static_cast<uint16_t>(l.tm_hour * 60 + l.tm_min));
}

bool ritualSchluss(time_t t) {
  tm l;
  if (!lokal(t, l)) return false;
  return l.tm_hour * 60 + l.tm_min == zeitplan::ritualSchluss(derPlan, static_cast<uint8_t>(l.tm_wday));
}

}  // namespace uhr
