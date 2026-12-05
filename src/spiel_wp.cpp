#include "spiel_wp.h"

#include <Arduino.h>
#include <string.h>

#include "balance.h"
#include "inhalte.h"
#include "melodies.h"
#include "sound.h"

namespace spiel_wp {
namespace {

Zustand z;
bool laeuft = false;
uint8_t reihe[balance::WP_AUFGABEN];  // Wort-Indizes der Aufgaben dieser Runde

uint32_t zufall(uint32_t n) { return n ? esp_random() % n : 0; }

void phase(Phase p) {
  z.phase = p;
  z.phaseStart = millis();
}

// Gibt es auf dieser Stufe Wörter?
bool stufeHatWoerter(uint8_t stufe) {
  for (uint8_t i = 0; i < inhalte::wortAnzahl(); i++) {
    if (inhalte::wort(i).stufe == stufe && !inhalte::brauchtKind(inhalte::wort(i).text)) return true;
  }
  return false;
}

// Länge des ersten Worts („Der Ball rollt.“ → 3)
size_t erstesWort(const char* t) {
  const char* leer = strchr(t, ' ');
  return leer ? static_cast<size_t>(leer - t) : strlen(t);
}

bool gleichesErstesWort(const char* a, const char* b) {
  const size_t n = erstesWort(a);
  return n == erstesWort(b) && strncmp(a, b, n) == 0;
}

// 8 Aufgaben aus der Stufe ziehen: gemischt, möglichst ohne Wiederholung
void reiheZiehen(uint8_t stufe) {
  uint8_t pool[255];
  uint8_t n = 0;
  for (uint8_t i = 0; i < inhalte::wortAnzahl() && n < sizeof(pool); i++) {
    if (inhalte::wort(i).stufe == stufe && !inhalte::brauchtKind(inhalte::wort(i).text)) pool[n++] = i;
  }
  uint8_t k = 0, rest = 0;
  while (k < balance::WP_AUFGABEN) {
    if (rest == 0) rest = n;  // Pool aufgebraucht (wenige Wörter): von vorn ziehen
    const uint8_t j = zufall(rest);
    uint8_t w = pool[j];
    if (k > 0 && w == reihe[k - 1] && rest > 1) {  // nicht zweimal hintereinander
      continue;
    }
    pool[j] = pool[rest - 1];  // gezogenes ans Ende tauschen
    pool[rest - 1] = w;
    rest--;
    reihe[k++] = w;
  }
}

bool schonDa(const sprites::Sprite* const* liste, uint8_t n, const sprites::Sprite* b) {
  for (uint8_t i = 0; i < n; i++) {
    if (liste[i] == b) return true;
  }
  return false;
}

// Zwei falsche Bilder aus derselben Stufe – bevorzugt von Sätzen mit demselben ersten Wort
void falscheWaehlen(const inhalte::Wort& w, const sprites::Sprite* falsch[2]) {
  if (w.falsch[0] && w.falsch[1]) {
    falsch[0] = w.falsch[0];
    falsch[1] = w.falsch[1];
    return;
  }
  const sprites::Sprite* nah[32];   // gleiches erstes Wort
  const sprites::Sprite* fern[64];  // alle anderen
  uint8_t nn = 0, nf = 0;
  const sprites::Sprite* nichtDoppelt[1] = {w.bild};
  for (uint8_t i = 0; i < inhalte::wortAnzahl(); i++) {
    const inhalte::Wort& x = inhalte::wort(i);
    if (x.stufe != w.stufe || schonDa(nichtDoppelt, 1, x.bild)) continue;
    if (schonDa(nah, nn, x.bild) || schonDa(fern, nf, x.bild)) continue;
    if (gleichesErstesWort(x.text, w.text)) {
      if (nn < 32) nah[nn++] = x.bild;
    } else if (nf < 64) {
      fern[nf++] = x.bild;
    }
  }
  for (uint8_t k = 0; k < 2; k++) {
    const sprites::Sprite** quelle = nn ? nah : fern;
    uint8_t& anzahl = nn ? nn : nf;
    if (anzahl == 0) {  // zu wenige Bilder (der Generator verhindert das eigentlich)
      falsch[k] = &sprites::BILD_FEHLT;
      continue;
    }
    const uint8_t j = zufall(anzahl);
    falsch[k] = quelle[j];
    quelle[j] = quelle[--anzahl];
  }
}

void aufgabeStellen() {
  z.wort = reihe[z.aufgabe - 1];
  const inhalte::Wort& w = inhalte::wort(z.wort);
  const sprites::Sprite* falsch[2];
  falscheWaehlen(w, falsch);
  z.richtigPos = zufall(3);
  uint8_t f = 0;
  for (uint8_t pos = 0; pos < 3; pos++) {
    z.bilder[pos] = pos == z.richtigPos ? w.bild : falsch[f++];
  }
  phase(Phase::Raten);
}

}  // namespace

bool moeglich() { return inhalte::wortMaxStufe() > 0; }

void start() {
  z = Zustand{};
  z.stufe = game::lesestufe();
  if (z.stufe > inhalte::wortMaxStufe() || !stufeHatWoerter(z.stufe)) z.stufe = 1;
  z.aufgabe = 1;
  laeuft = true;
  reiheZiehen(z.stufe);
  aufgabeStellen();
  Serial.printf("Was passt? Stufe %u\n", z.stufe);
}

void taste(uint8_t pos) {
  if (z.phase != Phase::Raten || pos > 2) return;
  z.gewaehlt = pos;
  if (pos == z.richtigPos) {
    z.richtige++;
    z.richtigBits |= 1u << (z.aufgabe - 1);
    sound::beep(melodies::TREFFER_FREQ, melodies::TREFFER_MS);
  } else {
    sound::play(melodies::NEIN);
  }
  phase(Phase::Zeigen);
}

bool update(uint32_t now) {
  if (!laeuft) return false;
  if (z.phase != Phase::Zeigen) return true;
  const bool richtig = z.gewaehlt == z.richtigPos;
  if (now - z.phaseStart < (richtig ? balance::WP_RICHTIG_MS : balance::WP_FALSCH_MS)) return true;

  if (z.aufgabe < balance::WP_AUFGABEN) {
    z.aufgabe++;
    aufgabeStellen();
    return true;
  }
  // vorbei: Sterne gibt es sofort, auch wenn danach das Display ausgeht
  z.ergebnis = game::spielBeenden(game::Spiel::WasPasst, z.richtige,
                                  balance::WP_STERNE_PRO_RICHTIG);
  z.aufstieg = game::wasPasstRunde(z.richtige, inhalte::wortMaxStufe());
  sound::play(z.aufstieg || z.ergebnis.rekord       ? melodies::FANFARE
              : z.richtige >= balance::WP_JUBEL_AB ? melodies::JUBEL
                                                   : melodies::NAJA);
  Serial.printf("Was passt? %u von %u, +%u Sterne%s%s\n", z.richtige, balance::WP_AUFGABEN,
                z.ergebnis.sterne, z.ergebnis.rekord ? ", Rekord!" : "",
                z.aufstieg ? ", nächste Stufe!" : "");
  phase(Phase::Ende);
  return true;
}

void weiter() {
  if (z.phase == Phase::Ende) laeuft = false;
}

const Zustand& zustand() { return z; }

}  // namespace spiel_wp
