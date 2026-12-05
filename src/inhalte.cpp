#include "inhalte.h"

#include <string.h>

#include "inhalte_daten.h"

#if __has_include("persoenlich.h")
#include "persoenlich.h"
#endif
#ifndef KIND_NAME
#define KIND_NAME ""
#endif

namespace inhalte {

uint8_t abenteuerAnzahl() { return daten::ABENTEUER_ANZAHL; }

uint8_t echteAbenteuer() {
  uint8_t n = 0;
  while (n < daten::ABENTEUER_ANZAHL && !daten::abenteuer[n].test) n++;
  return n;
}

const Abenteuer& abenteuer(uint8_t i) { return daten::abenteuer[i < daten::ABENTEUER_ANZAHL ? i : 0]; }

uint8_t wunschAnzahl() { return daten::WUNSCH_ANZAHL; }
const Wunsch& wunsch(uint8_t i) { return daten::wuensche[i < daten::WUNSCH_ANZAHL ? i : 0]; }
uint8_t satzAnzahl() { return daten::SATZ_ANZAHL; }
uint8_t wortAnzahl() { return daten::WORT_ANZAHL; }
const Wort& wort(uint8_t i) { return daten::woerter[i < daten::WORT_ANZAHL ? i : 0]; }
uint8_t wortMaxStufe() { return daten::WORT_MAX_STUFE; }

const char* satz(uint8_t i) { return daten::saetze[i < daten::SATZ_ANZAHL ? i : 0]; }

const char* kind() { return KIND_NAME; }

namespace {
constexpr char MARKE_NAME[] = "{name}";
constexpr char MARKE_KIND[] = "{kind}";
constexpr size_t LAENGE = sizeof(MARKE_NAME) - 1;  // beide Marken sind gleich lang
static_assert(sizeof(MARKE_NAME) == sizeof(MARKE_KIND), "Marken gleich lang");
}  // namespace

const char* mitName(const char* text, char* puffer, size_t groesse) {
  size_t n = 0;
  for (const char* p = text; *p && n + 1 < groesse;) {
    const bool istName = strncmp(p, MARKE_NAME, LAENGE) == 0;
    const bool istKind = strncmp(p, MARKE_KIND, LAENGE) == 0;
    if (istName || istKind) {
      const char* wert = istName ? NAME : kind();
      if (!*wert) {  // kein Kindername: Leerzeichen und Komma davor mit weglassen
        while (n > 0 && (puffer[n - 1] == ' ' || puffer[n - 1] == ',')) n--;
      }
      for (const char* q = wert; *q && n + 1 < groesse; q++) puffer[n++] = *q;
      p += LAENGE;
    } else {
      puffer[n++] = *p++;
    }
  }
  puffer[n] = 0;
  return puffer;
}

bool brauchtKind(const char* text) {
  return !*kind() && strncmp(text, MARKE_KIND, LAENGE) == 0;
}

}  // namespace inhalte
