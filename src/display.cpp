#include "display.h"

#include <Arduino.h>
#include <U8g2lib.h>

#include "balance.h"
#include "battery.h"
#include "figur.h"
#include "game_state.h"
#include "inhalte.h"
#include "pins.h"
#include "spiel_fv.h"
#include "spiel_hu.h"
#include "spiel_lr.h"
#include "spiel_mm.h"
#include "spiel_or.h"
#include "spiel_rh.h"
#include "spiel_sd.h"
#include "spiel_wp.h"
#include "sprites.h"
#include "uhr.h"
#include "version.h"
#include "web.h"
#include "wlan.h"

namespace display {
namespace {

using sprites::Sprite;

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, pins::I2C_SCL, pins::I2C_SDA);

// Layout (Spieldesign Abschnitt 2)
constexpr int STATUS_H = 10;  // Statusleiste y 0–9
constexpr int MENU_Y = 48;    // Menüleiste y 48–63
constexpr int PET_Y = 13;     // Die Figur 32×32 in der Spielfläche
constexpr int PET_X_MITTE = 48;

const Sprite* const MENU_ICONS[app::MENU_COUNT] = {
    &sprites::ICON_ESSEN,  &sprites::ICON_GESCHICHTE, &sprites::ICON_SPIELHALLE,
    &sprites::ICON_PUTZEN, &sprites::ICON_MEDIZIN,    &sprites::ICON_LICHT,
    &sprites::ICON_STATUS, &sprites::ICON_MEHR,
};

// Essen: Bild und Name je app::Essen (Apfel = Menü-Symbol, Platzhalter bis ein eigenes Bild da ist)
const Sprite* const ESSEN_BILD[] = {sprites::FIG_MAHLZEIT, &sprites::FOOD_GUMMIBAER,
                                    &sprites::FOOD_MOEHRE, &sprites::ICON_ESSEN,
                                    &sprites::FOOD_KUCHEN, &sprites::FOOD_LOLLY};
const char* const ESSEN_NAME[] = {"Mahlzeit", "Snack", "Möhre", "Apfel", "Kuchen", "Lolly"};

// Häufchen liegen links und rechts am Rand, wo die Figur beim Hüpfen nicht hinkommt
constexpr int HAEUFCHEN_X[] = {2, 13, 107, 118};
constexpr int HAEUFCHEN_Y = PET_Y + 24;

bool powerSave = false;
bool dimmed = false;

void sprite(const Sprite& s, int x, int y) { u8g2.drawBitmap(x, y, s.w / 8, s.h, s.bits); }

// Bilder je Entwicklungsstufe (eigene Grafiken kommen später in sprites.h)
struct Satz {
  const Sprite *hop1, *hop2, *happy, *sad, *eat, *sleep, *links, *rechts;
};
const Satz SATZ_BABY = {&sprites::FIG_BABY_HOP_1, &sprites::FIG_BABY_HOP_2, &sprites::FIG_BABY_HAPPY,
                   &sprites::FIG_BABY_SAD,   &sprites::FIG_BABY_EAT,   &sprites::FIG_BABY_SLEEP,
                   &sprites::FIG_BABY_LINKS, &sprites::FIG_BABY_RECHTS};
const Satz SATZ_KIND = {&sprites::FIG_KIND_HOP_1, &sprites::FIG_KIND_HOP_2, &sprites::FIG_KIND_HAPPY,
                        &sprites::FIG_KIND_SAD,   &sprites::FIG_KIND_EAT,   &sprites::FIG_KIND_SLEEP,
                        &sprites::FIG_KIND_LINKS, &sprites::FIG_KIND_RECHTS};

const Satz SATZ_JUNG = {&sprites::FIG_JUNG_HOP_1, &sprites::FIG_JUNG_HOP_2, &sprites::FIG_JUNG_HAPPY,
                      &sprites::FIG_JUNG_SAD,   &sprites::FIG_JUNG_EAT,   &sprites::FIG_JUNG_SLEEP,
                      &sprites::FIG_JUNG_LINKS, &sprites::FIG_JUNG_RECHTS};
const Satz SATZ_ERWACHSEN = {&sprites::FIG_ERW_HOP_1, &sprites::FIG_ERW_HOP_2, &sprites::FIG_ERW_HAPPY,
                  &sprites::FIG_ERW_SAD,   &sprites::FIG_ERW_EAT,   &sprites::FIG_ERW_SLEEP,
                  &sprites::FIG_ERW_LINKS, &sprites::FIG_ERW_RECHTS};

const Satz& satz() {
  switch (game::stufe()) {
    case game::Stufe::Kind: return SATZ_KIND;
    case game::Stufe::Jung: return SATZ_JUNG;
    case game::Stufe::Erwachsen: return SATZ_ERWACHSEN;
    default: return SATZ_BABY;
  }
}

// Die Figur mit allem, was sie trägt: Variante (erwachsen), Ritual-Belohnung (Muhli:
// Kuhglocke), Forscherhut. Abzeichen und Lage stehen in figuren/<id>/figur_sprites.h.
void figurZeichnen(const Sprite& bild, int x, int y) {
  const Satz& b = satz();
  sprite(bild, x, y);
  if (&b == &SATZ_ERWACHSEN) {
    const uint8_t vi = static_cast<uint8_t>(game::variante());
    if (vi > 0 && vi < sizeof(sprites::FIG_VARIANTEN) / sizeof(sprites::FIG_VARIANTEN[0])) {
      const sprites::FigurVariante& vb = sprites::FIG_VARIANTEN[vi];
      const int tiefer = (&bild == b.hop2 || &bild == b.sleep) ? 1 : 0;  // gestauchte Bilder
      u8g2.setDrawColor(0);
      sprite(*vb.maske, x + vb.dx, y + vb.dy + tiefer);
      u8g2.setDrawColor(1);
      sprite(*vb.bild, x + vb.dx, y + vb.dy + tiefer);
    }
  }
  // Belohnung (Muhli: Kuhglocke unter dem Maul; ab Kind, das Baby hat noch keine)
  if (game::state().belohnung && &b != &SATZ_BABY && &bild != b.sleep) {
    sprite(*sprites::FIG_BELOHNUNG, x + sprites::FIG_BELOHNUNG_X, y + sprites::FIG_BELOHNUNG_Y);
  }
  // Forscherhut (Schatz aus Abenteuer 1) sitzt oben auf dem Kopf
  if (game::forscherhut()) {
    sprite(sprites::ACC_HUT, x + sprites::FIG_HUT_X,
           y + (&b == &SATZ_BABY ? sprites::FIG_HUT_Y_BABY : sprites::FIG_HUT_Y));
  }
}

// Funkeln rund um die Figur (blinkt versetzt)
void glitzer(uint32_t t) {
  static const int8_t pos[][2] = {{-14, 2}, {36, -2}, {-8, 24}, {40, 20}, {14, -4}, {30, 30}};
  for (uint8_t i = 0; i < 6; i++) {
    if ((t / 150 + i) % 3 == 0) continue;
    sprite(sprites::SYM_GLITZER, PET_X_MITTE + pos[i][0], PET_Y + pos[i][1]);
  }
}

// ------------------------------------------------------------------ Statusleiste
void statusleiste(const app::View& v, uint32_t now) {
  u8g2.setFont(u8g2_font_5x7_tf);
  tm l;
  if (uhr::lokal(uhr::jetzt(), l)) {  // Doppelpunkt blinkt im Sekundentakt
    char hm[6];
    snprintf(hm, sizeof(hm), l.tm_sec % 2 ? "%02d %02d" : "%02d:%02d", l.tm_hour, l.tm_min);
    u8g2.drawStr(0, 7, hm);
  } else {
    u8g2.drawStr(0, 7, "--:--");  // Uhr nicht gestellt (Eltern-Menü → Uhrzeit)
  }
  if (v.zeitraffer > 1) {  // Erinnerung: Zeitraffer ist an
    char z[6];
    snprintf(z, sizeof(z), "x%u", v.zeitraffer);
    u8g2.drawStr(28, 7, z);
  }

  if (v.ruf && (now / 400) % 2 == 0) sprite(sprites::SYM_NOTE, 44, 0);  // blinkendes ♪
  if (v.neuesKapitel) sprite(sprites::SYM_BUCH, 56, 0);  // ein neues Kapitel wartet

  sprite(sprites::SYM_STERN, 72, 0);
  char sterne[6];
  snprintf(sterne, sizeof(sterne), "%u", game::state().sterne);
  u8g2.drawStr(81, 7, sterne);

  if (v.stumm) sprite(sprites::SYM_STUMM, 104, 0);

  if (battery::hatAkku()) {  // Batterie-Symbol ganz rechts, 4 Füllstufen
    const uint8_t p = battery::prozent();
    const bool blinken = p < 15 && (now / 500) % 2;
    if (!blinken) {
      u8g2.drawFrame(114, 1, 12, 7);
      u8g2.drawBox(126, 3, 2, 3);
      const uint8_t stufen = (p + 24) / 25;  // 0–4
      if (stufen > 0) u8g2.drawBox(116, 3, stufen * 2, 3);  // Füllung, max. 8 px breit
    }
  }

  u8g2.drawHLine(0, STATUS_H, 128);
}

// ------------------------------------------------------------------ Menüleiste
void menueleiste(const app::View& v) {
  u8g2.drawHLine(0, MENU_Y - 1, 128);
  for (uint8_t i = 0; i < app::MENU_COUNT; i++) {
    const int x = i * 16;
    if (i == v.menu) {  // ausgewählt: invertiert
      u8g2.setDrawColor(1);
      u8g2.drawBox(x, MENU_Y, 16, 16);
      u8g2.setDrawColor(0);
      sprite(*MENU_ICONS[i], x, MENU_Y);
      u8g2.setDrawColor(1);
    } else {
      sprite(*MENU_ICONS[i], x, MENU_Y);
    }
  }
}

// ------------------------------------------------------------------ Figur
void figurSzene(const app::View& v, uint32_t now) {
  const uint32_t t = now - v.animStart;
  int x = PET_X_MITTE;
  int y = PET_Y;
  const Satz& b = satz();
  const Sprite* bild = b.hop1;

  switch (v.anim) {
    case app::Anim::Essen:
    case app::Anim::Snack: {
      const Sprite& futter = *ESSEN_BILD[static_cast<uint8_t>(v.essenArt)];
      bild = (t / 250) % 2 ? b.eat : b.hop1;
      if (t < 1200) sprite(futter, PET_X_MITTE - 20, PET_Y + 14);
      break;
    }

    case app::Anim::Medizin:
      bild = (t / 250) % 2 ? b.eat : b.hop1;
      if (t < 900) {
        sprite(sprites::ICON_MEDIZIN, PET_X_MITTE - 20, PET_Y + 14);
      } else {
        bild = game::state().krank ? b.sad : b.happy;
      }
      break;

    case app::Anim::Putzen: {
      // Schwamm wischt von links nach rechts, Häufchen verschwinden dahinter
      const int x0 = -16 + static_cast<int>(t * 160 / balance::ANIM_PUTZEN_MS);
      for (uint8_t i = 0; i < v.putzHaeufchen && i < 4; i++) {
        if (HAEUFCHEN_X[i] > x0 + 8) sprite(sprites::SYM_HAEUFCHEN, HAEUFCHEN_X[i], HAEUFCHEN_Y);
      }
      sprite(sprites::ICON_PUTZEN, x0, PET_Y + 18);
      bild = b.happy;
      break;
    }

    case app::Anim::Schluepfen: {
      constexpr int BX = PET_X_MITTE + 4, BY = PET_Y + 6;  // Heuballen 24×24 mittig
      if (t < 1300) {  // wackelt immer wilder
        const int dx = (t / (t < 700 ? 120 : 60)) % 2 ? 2 : -2;
        sprite((t / 100) % 2 ? sprites::FIG_EI_2 : sprites::FIG_EI_1, BX + dx, BY);
        return;
      }
      if (t < 1700) {  // platzt: Halme fliegen nach außen
        const int r = 6 + (t - 1300) / 15;
        const int cx = BX + 12, cy = BY + 12;
        static const int8_t dir[][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
        for (auto& d : dir) {
          u8g2.drawLine(cx + d[0] * r, cy + d[1] * r, cx + d[0] * (r + 4), cy + d[1] * (r + 3));
        }
        return;
      }
      bild = b.happy;
      y -= (t / 200) % 2 ? 2 : 0;
      glitzer(t);
      u8g2.setFont(u8g2_font_helvB10_tf);
      u8g2.drawUTF8(PET_X_MITTE + 36, PET_Y + 12, figur::LAUT);
      break;
    }

    case app::Anim::Entwicklung:  // erst flackern zwischen alt und neu, dann neu und froh
      glitzer(t);
      if (t < 1600) {
        bild = (t / 160) % 2 ? SATZ_BABY.hop1 : b.hop1;
      } else {
        bild = b.happy;
        y -= (t / 200) % 2 ? 2 : 0;
      }
      break;

    case app::Anim::Ritual:  // die Figur hüpft froh, daneben der Ertrag (Muhli: Flasche)
      bild = b.happy;
      y -= (t / 200) % 2 ? 2 : 0;
      sprite(*sprites::FIG_PRODUKT, PET_X_MITTE - 14, PET_Y + 20);
      u8g2.setFont(u8g2_font_5x7_tf);
      if (v.neueBelohnung) {
        glitzer(t);
        u8g2.drawUTF8(PET_X_MITTE + 30, PET_Y + 26, figur::BELOHNUNG_NEU);
      } else {
        u8g2.drawUTF8(PET_X_MITTE + 36, PET_Y + 26, figur::PRODUKT_PLUS);
      }
      break;

    case app::Anim::Kuscheln: {
      bild = b.happy;
      y -= (t / 150) % 2 ? 2 : 0;
      const int steigen = (t / 60) % 24;  // Herzen schweben nach oben
      sprite(sprites::SYM_HERZ, PET_X_MITTE - 10, PET_Y + 20 - steigen);
      sprite(sprites::SYM_HERZ, PET_X_MITTE + 34, PET_Y + 26 - (steigen + 10) % 24);
      break;
    }

    case app::Anim::Kopfschuetteln: {
      static const int8_t wackeln[] = {0, -3, 0, 3};
      bild = b.sad;
      x += wackeln[(t / 70) % 4];
      break;
    }

    case app::Anim::Stimmung:
      switch (game::mood()) {
        case game::Mood::Froehlich: {
          // hüpft hin und her durch die Spielfläche
          static const int8_t weg[] = {0, 6, 12, 18, 24, 18, 12, 6, 0, -6, -12, -18, -24, -18, -12, -6};
          x += weg[(now / 400) % 16];
          const bool sprung = (now / 200) % 2;
          bild = sprung ? b.hop1 : b.hop2;
          y -= sprung ? 2 : 0;
          break;
        }
        case game::Mood::Normal:
          bild = (now / 700) % 2 ? b.hop2 : b.hop1;
          break;
        case game::Mood::Hungrig:
        case game::Mood::Traurig:
        case game::Mood::Schmutzig:
          bild = b.sad;
          break;
        case game::Mood::Kindergarten:  // zeichnet kindergarten() statt der Figur
          return;
        case game::Mood::Ei: {
          // wackelt ab und zu, kurz vor dem Schlüpfen immer öfter
          const uint32_t alter = game::state().alterSekunden;
          const uint32_t rest = alter < balance::EI_SEK ? balance::EI_SEK - alter : 0;
          const uint32_t takt = rest > 120 ? 2000 : rest > 30 ? 900 : 300;
          const bool wackeln = (now % takt) < 400;
          const int dx = wackeln ? ((now / 100) % 2 ? 2 : -2) : 0;
          sprite(wackeln && (now / 100) % 2 ? sprites::FIG_EI_2 : sprites::FIG_EI_1,
                 PET_X_MITTE + 4 + dx, PET_Y + 6);
          return;
        }
        case game::Mood::Krank:  // traurig mit Thermometer, das leicht wackelt
          bild = b.sad;
          sprite(sprites::SYM_KRANK, PET_X_MITTE + 34, PET_Y + 4 + ((now / 500) % 2));
          break;
        case game::Mood::Muede:
          bild = (now / 1500) % 2 ? b.sleep : b.sad;
          break;
        case game::Mood::Schlaeft: {
          bild = b.sleep;
          u8g2.setFont(u8g2_font_6x10_tf);
          const uint32_t phase = (now / 700) % 4;
          if (phase >= 1) u8g2.drawStr(84, 34, "z");
          if (phase >= 2) u8g2.drawStr(91, 26, "z");
          if (phase >= 3) u8g2.drawStr(98, 18, "Z");
          break;
        }
      }
      break;
  }
  figurZeichnen(*bild, x, y);
}

// ------------------------------------------------------------------ Bildschirme
void haeufchen(const app::View& v) {
  if (v.anim == app::Anim::Putzen) return;  // zeichnet die Putz-Animation selbst
  const uint8_t n = game::state().haeufchen;
  for (uint8_t i = 0; i < n && i < 4; i++) sprite(sprites::SYM_HAEUFCHEN, HAEUFCHEN_X[i], HAEUFCHEN_Y);
}

// Schulzeit: Schulhaus statt der Figur (Spieldesign 8)
void kindergarten() {
  sprite(sprites::SCHULHAUS, 6, PET_Y);
  u8g2.setFont(u8g2_font_6x10_tf);
  char wer[24];
  snprintf(wer, sizeof(wer), "%s ist im", figur::NAME);
  u8g2.drawUTF8(44, 22, wer);
  u8g2.drawUTF8(44, 33, "Kindergarten.");
  const uint16_t bis = uhr::plan().schuleBis;
  char zeile[16];
  snprintf(zeile, sizeof(zeile), "Bis %u:%02u!", bis / 60, bis % 60);
  u8g2.drawUTF8(44, 44, zeile);
}

// ------------------------------------------------------------------ Hintergründe
// Nur am Rand und am Boden, damit nichts hinter der Figur (x 36–92) durchscheint
void hintergrund(uint32_t now) {
  const game::Hintergrund h = static_cast<game::Hintergrund>(game::state().hintergrund);
  switch (h) {
    case game::Hintergrund::Wiese: {
      u8g2.drawHLine(0, MENU_Y - 3, 128);  // Erdboden
      static const int8_t HALME[] = {24, 30, 97, 102};  // nicht auf den Häufchen-Plätzen
      for (int8_t x : HALME) {  // Grasbüschel
        u8g2.drawLine(x, MENU_Y - 4, x - 2, MENU_Y - 8);
        u8g2.drawLine(x, MENU_Y - 4, x, MENU_Y - 9);
        u8g2.drawLine(x, MENU_Y - 4, x + 2, MENU_Y - 8);
      }
      u8g2.drawCircle(10, 18, 4);  // Sonne
      for (uint8_t i = 0; i < 8; i++) {
        const int dx[] = {0, 5, 7, 5, 0, -5, -7, -5}, dy[] = {-7, -5, 0, 5, 7, 5, 0, -5};
        u8g2.drawPixel(10 + dx[i], 18 + dy[i]);
      }
      u8g2.drawCircle(96, 37, 2);  // Blume
      u8g2.drawVLine(96, 40, 4);
      break;
    }
    case game::Hintergrund::Weltraum: {
      static const uint8_t STERNE[][2] = {{3, 14}, {17, 12}, {28, 22}, {8, 30}, {22, 36},
                                          {33, 13}, {100, 32}, {120, 40}, {104, 15}, {124, 24},
                                          {96, 41}, {113, 30}, {2, 41}, {30, 42}};
      for (uint8_t i = 0; i < sizeof(STERNE) / sizeof(STERNE[0]); i++) {
        if ((now / 700 + i) % 7 == 0) continue;  // funkeln
        u8g2.drawPixel(STERNE[i][0], STERNE[i][1]);
      }
      u8g2.drawDisc(14, 22, 4);  // Planet mit Ring
      u8g2.drawEllipse(14, 22, 8, 2);
      break;
    }
    case game::Hintergrund::Unterwasser: {
      for (uint8_t i = 0; i < 4; i++) {  // Seegras wiegt hin und her
        const int x0 = i < 2 ? 4 + i * 8 : 108 + (i - 2) * 9;
        for (int y = MENU_Y - 2; y > MENU_Y - 18; y -= 2) {
          const int wiegen = ((y / 4 + now / 400 + i) % 4 < 2) ? 1 : -1;
          u8g2.drawPixel(x0 + wiegen, y);
          u8g2.drawPixel(x0 + wiegen, y - 1);
        }
      }
      for (uint8_t i = 0; i < 4; i++) {  // Blasen steigen auf
        const int x = i < 2 ? 22 + i * 8 : 96 + (i - 2) * 6;
        const int y = MENU_Y - 4 - static_cast<int>((now / 60 + i * 9) % 34);
        u8g2.drawCircle(x, y, i % 2 ? 1 : 2);
      }
      break;
    }
    default:
      break;
  }
}

// ------------------------------------------------------------------ Mehr und Laden
void mehrMenue(const app::View& v) {
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(4, 12, "Mehr");
  u8g2.drawHLine(0, 15, 128);
  static const char* HINTERGRUND[] = {"keiner", "Wiese", "Weltraum", "Wasser"};  // kurz, passt neben „Hintergrund“
  const char* werte[app::MEHR_COUNT] = {"", HINTERGRUND[game::state().hintergrund % 4],
                                        v.stumm ? "aus" : "an"};
  static const char* NAMEN[app::MEHR_COUNT] = {figur::LADEN, "Hintergrund", "Ton"};
  u8g2.setFont(u8g2_font_6x10_tf);
  for (uint8_t i = 0; i < app::MEHR_COUNT; i++) {
    const int y = 18 + i * 12;
    if (i == v.mehrItem) {
      u8g2.drawBox(0, y, 128, 12);
      u8g2.setDrawColor(0);
    }
    u8g2.drawUTF8(4, y + 9, NAMEN[i]);
    u8g2.drawUTF8(124 - u8g2.getUTF8Width(werte[i]), y + 9, werte[i]);
    u8g2.setDrawColor(1);
  }
}

void ladenSeite(const app::View& v) {
  const game::State& s = game::state();
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(4, 12, figur::LADEN);
  char z[32];
  u8g2.setFont(u8g2_font_6x10_tf);
  snprintf(z, sizeof(z), "%u", s.sterne);
  const int sw = u8g2.getUTF8Width(z);
  u8g2.drawUTF8(128 - sw, 11, z);
  sprite(sprites::SYM_STERN, 128 - sw - 10, 3);
  u8g2.drawHLine(0, 15, 128);

  static const char* NAMEN[] = {"Möhre", "Apfel", "Kuchen", "Lolly", figur::STAND, "Wiese",
                                "Weltraum", "Unterwasser"};
  constexpr uint8_t N = static_cast<uint8_t>(game::Ware::Count);
  constexpr uint8_t ZEILEN = 4;
  const uint8_t erste = v.ladenItem < ZEILEN ? 0 : v.ladenItem - (ZEILEN - 1);
  for (uint8_t i = erste; i < N && i < erste + ZEILEN; i++) {
    const int y = 17 + (i - erste) * 10;
    if (i == v.ladenItem) {
      u8g2.drawBox(0, y, 128, 10);
      u8g2.setDrawColor(0);
    }
    u8g2.drawUTF8(4, y + 8, NAMEN[i]);
    const auto w = static_cast<game::Ware>(i);
    if (w >= game::Ware::Wiese &&
        game::hintergrundGekauft(static_cast<game::Hintergrund>(i - static_cast<uint8_t>(game::Ware::Wiese) + 1))) {
      snprintf(z, sizeof(z), "%s", s.hintergrund == i - static_cast<uint8_t>(game::Ware::Wiese) + 1 ? "an" : "gekauft");
    } else if (w == game::Ware::Stand) {
      snprintf(z, sizeof(z), figur::STAND_PREIS, game::preis(w));
    } else {
      snprintf(z, sizeof(z), "%u", game::preis(w));
    }
    const int pw = u8g2.getUTF8Width(z);
    u8g2.drawUTF8(116 - pw, y + 8, z);
    if (!(w >= game::Ware::Wiese && game::hintergrundGekauft(static_cast<game::Hintergrund>(
                                        i - static_cast<uint8_t>(game::Ware::Wiese) + 1)))) {
      sprite(sprites::SYM_STERN, 118, y + 1);
    }
    u8g2.setDrawColor(1);
  }

  // unten: Rückmeldung oder Infos zum gewählten Eintrag
  u8g2.setFont(u8g2_font_5x7_tf);
  const auto w = static_cast<game::Ware>(v.ladenItem);
  if (v.ladenText) {
    snprintf(z, sizeof(z), "%s", v.ladenText);
  } else if (w == game::Ware::Stand) {
    snprintf(z, sizeof(z), figur::STAND_ANZAHL, s.produkte);
  } else if (w < game::Ware::Stand) {
    snprintf(z, sizeof(z), "Im Vorrat: %u", game::vorrat(static_cast<game::Leckerei>(v.ladenItem)));
  } else {
    snprintf(z, sizeof(z), "B = kaufen, C = zurück");
  }
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(z)) / 2, 63, z);
}

void hauptbildschirm(const app::View& v, uint32_t now) {
  statusleiste(v, now);
  if (game::mood() == game::Mood::Kindergarten && v.anim == app::Anim::Stimmung) {
    kindergarten();
    menueleiste(v);
    return;
  }
  if (v.hinweis) {  // kurzer Text über der Figur, z. B. „Müde!“
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.drawUTF8(PET_X_MITTE + 34, PET_Y + 10, v.hinweis);
  }
  if (v.wunsch != app::KEIN_WUNSCH && v.anim == app::Anim::Stimmung && (now / 500) % 4 != 3) {
    sprite(sprites::SYM_BLASE, PET_X_MITTE - 18, PET_Y - 2);  // Sprechblase: B öffnet sie
  }
  hintergrund(now);
  haeufchen(v);
  if (v.ritualFaellig && v.anim == app::Anim::Stimmung) {  // Euter voll: Milcheimer oben rechts
    sprite(*sprites::FIG_RITUAL, 110, PET_Y - 1 + ((now / 600) % 2));
  }
  figurSzene(v, now);
  menueleiste(v);
}

void herzen(int x, int y, uint8_t anzahl) {
  for (uint8_t i = 0; i < 4; i++) {
    sprite(i < anzahl ? sprites::SYM_HERZ : sprites::SYM_HERZ_LEER, x + i * 10, y);
  }
}

void statusseite(const app::View& v) {
  const game::State& s = game::state();
  u8g2.setFont(u8g2_font_6x10_tf);
  if (v.statusPage == 0) {
    const char* namen[] = {"Hunger", "Laune", "Energie", "Sauber"};
    const uint8_t werte[] = {s.hunger, s.laune, s.energie, s.sauberkeit};
    for (uint8_t i = 0; i < 4; i++) {
      const int y = 2 + i * 14;
      u8g2.drawUTF8(0, y + 8, namen[i]);
      herzen(64, y, werte[i]);
    }
  } else if (v.statusPage == 2) {  // tägliches Ritual (Muhli: Melken)
    char zeile[32];
    u8g2.setFont(u8g2_font_helvB10_tf);
    u8g2.drawUTF8(0, 12, figur::RITUAL);
    u8g2.setFont(u8g2_font_6x10_tf);
    sprite(*sprites::FIG_PRODUKT, 0, 18);
    snprintf(zeile, sizeof(zeile), figur::PRODUKT_STATUS, s.produkte);
    u8g2.drawUTF8(12, 26, zeile);
    snprintf(zeile, sizeof(zeile), "Serie: %u %s", s.ritualSerie, s.ritualSerie == 1 ? "Tag" : "Tage");
    u8g2.drawUTF8(0, 39, zeile);
    if (s.belohnung) {
      sprite(*sprites::FIG_BELOHNUNG, 0, 44);
      u8g2.drawUTF8(12, 52, figur::BELOHNUNG_NEU);
    } else {
      snprintf(zeile, sizeof(zeile), figur::BELOHNUNG_BEI, balance::RITUAL_SERIE_BELOHNUNG);
      u8g2.drawUTF8(0, 52, zeile);
    }
  } else {
    char zeile[32];
    u8g2.setFont(u8g2_font_helvB10_tf);
    u8g2.drawUTF8(0, 12, figur::NAME);
    u8g2.setFont(u8g2_font_6x10_tf);
    // erwachsene Kuh: Variante statt nur „Kuh“
    u8g2.drawUTF8(40, 12, game::stufe() == game::Stufe::Erwachsen ? game::variantenName(game::variante())
                                                            : game::stufeName(game::stufe()));
    snprintf(zeile, sizeof(zeile), "Alter: %lu Tage", static_cast<unsigned long>(game::alterTage()));
    u8g2.drawUTF8(0, 26, zeile);
    sprite(sprites::SYM_STERN, 0, 31);
    snprintf(zeile, sizeof(zeile), "Sterne: %u", s.sterne);
    u8g2.drawUTF8(12, 39, zeile);
    snprintf(zeile, sizeof(zeile), "Gewicht: %u kg", s.gewicht);
    u8g2.drawUTF8(0, 52, zeile);
  }
  // Seitenzahl + Hinweis unten rechts
  char seite[8];
  snprintf(seite, sizeof(seite), "%u/%u", v.statusPage + 1, app::STATUS_PAGES);
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(110, 63, seite);
  if (v.statusPage + 1 < app::STATUS_PAGES) u8g2.drawTriangle(102, 57, 102, 63, 106, 60);  // ▶
}

void baldseite(const app::View& v) {
  sprite(*MENU_ICONS[v.menu], 56, 4);
  u8g2.setFont(u8g2_font_helvB10_tf);
  const char* name = app::menuName(v.menu);
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(name)) / 2, 36, name);
  u8g2.setFont(u8g2_font_6x10_tf);
  const char* text = "Kommt bald!";
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(text)) / 2, 54, text);
}

// ------------------------------------------------------------------ Essen-Untermenü
void weiterPfeil();  // ▶ unten rechts (steht beim Lesen)

void essenseite(const app::View& v) {
  // Was es gerade gibt (Mahlzeit, Snack + Leckereien im Vorrat); 2 Felder sichtbar
  uint8_t liste[static_cast<uint8_t>(app::Essen::Count)];
  uint8_t n = 0, gewaehltIndex = 0;
  for (uint8_t e = 0; e < static_cast<uint8_t>(app::Essen::Count); e++) {
    if (!app::essenDa(static_cast<app::Essen>(e))) continue;
    if (e == v.essenWahl) gewaehltIndex = n;
    liste[n++] = e;
  }
  const uint8_t erstes = gewaehltIndex & ~1u;  // Seiten zu je 2
  u8g2.setFont(u8g2_font_6x10_tf);
  for (uint8_t k = 0; k < 2 && erstes + k < n; k++) {
    const uint8_t i = liste[erstes + k];
    const int x = 4 + k * 64;  // zwei Felder à 56 px
    const bool gewaehlt = i == v.essenWahl;
    if (gewaehlt) {
      u8g2.drawRBox(x, 4, 56, 44, 4);
      u8g2.setDrawColor(0);
    } else {
      u8g2.drawRFrame(x, 4, 56, 44, 4);
    }
    sprite(*ESSEN_BILD[i], x + 20, 8);
    u8g2.drawUTF8(x + (56 - u8g2.getUTF8Width(ESSEN_NAME[i])) / 2, 35, ESSEN_NAME[i]);
    if (i >= static_cast<uint8_t>(app::Essen::Moehre)) {  // Vorrat
      char z[8];
      snprintf(z, sizeof(z), "x%u", game::vorrat(static_cast<game::Leckerei>(
                                        i - static_cast<uint8_t>(app::Essen::Moehre))));
      u8g2.drawUTF8(x + (56 - u8g2.getUTF8Width(z)) / 2, 45, z);
    }
    u8g2.setDrawColor(1);
  }
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawUTF8(4, 62, "B = essen, C = zurück");
  if (erstes + 2 < n) weiterPfeil();  // es gibt noch eine Seite
}

// ------------------------------------------------------------------ Tägliches Ritual (Melken)
void ritualSeite(const app::View& v, uint32_t now) {
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(4, 12, figur::RITUAL_AUFRUF);
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawUTF8(88, 8, "B=zurück");

  // Die beiden Hände: die nächste (andere) blinkt
  const uint8_t naechste = v.ritualLetzte == 0 ? 2 : 0;
  const bool blink = (now / 300) % 2;
  u8g2.setFont(u8g2_font_10x20_tf);
  for (uint8_t hand = 0; hand <= 2; hand += 2) {
    const int x = hand == 0 ? 6 : 100;
    const bool hervor = (v.ritualLetzte == 255 || hand == naechste) && blink;
    if (hervor) {
      u8g2.drawRBox(x, 24, 22, 24, 3);
      u8g2.setDrawColor(0);
    } else {
      u8g2.drawRFrame(x, 24, 22, 24, 3);
    }
    u8g2.drawStr(x + 6, 43, hand == 0 ? "A" : "C");
    u8g2.setDrawColor(1);
  }

  // Eimer füllt sich von unten
  constexpr int EX = 44, EY = 24, EW = 40, EH = 36;
  u8g2.drawFrame(EX, EY, EW, EH);
  u8g2.drawHLine(EX - 2, EY, EW + 4);  // Rand
  const int fuell = v.ritualDruecke * (EH - 4) / balance::RITUAL_DRUECKE;
  if (fuell > 0) u8g2.drawBox(EX + 2, EY + EH - 2 - fuell, EW - 4, fuell);

  // Tropfen fällt nach jedem „Plitsch“
  const uint32_t seit = now - v.plitschZeit;
  if (v.ritualDruecke > 0 && seit < 250) {
    const int ty = 14 + seit * (EY + EH - 2 - fuell - 14) / 250;
    u8g2.drawDisc(EX + EW / 2, ty, 2);
  }
}

// ------------------------------------------------------------------ Spielhalle
void spielhalle(const app::View& v) {
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(4, 12, "Spielhalle");
  u8g2.drawHLine(0, 15, 128);
  constexpr uint8_t ANZAHL = static_cast<uint8_t>(game::Spiel::Count);
  constexpr uint8_t ZEILEN = 4;  // mehr passen nicht → Liste scrollt mit
  char zeile[24];
  snprintf(zeile, sizeof(zeile), "%u/%u", v.spielItem + 1, ANZAHL);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(128 - u8g2.getStrWidth(zeile), 12, zeile);
  const uint8_t erste = v.spielItem < ZEILEN ? 0 : v.spielItem - (ZEILEN - 1);
  for (uint8_t i = erste; i < ANZAHL && i < erste + ZEILEN; i++) {
    const int y = 17 + (i - erste) * 10;  // 4 Zeilen à 10 px
    if (i == v.spielItem) {
      u8g2.drawBox(0, y, 128, 10);
      u8g2.setDrawColor(0);
    }
    u8g2.drawUTF8(4, y + 8, game::spielName(static_cast<game::Spiel>(i)));
    u8g2.setDrawColor(1);
  }
  const int y = 56;  // unterste Zeile
  const game::Spiel sp = static_cast<game::Spiel>(v.spielItem);
  const char* einheit = sp == game::Spiel::Huepfer ? " m" : sp == game::Spiel::Obstregen ? " Obst"
                        : sp == game::Spiel::FlatterVogel ? " Röhren"
                        : sp == game::Spiel::SchnellDruecker ? " ms" : "";
  if (sp == game::Spiel::SchnellDruecker && game::state().rekord[v.spielItem] == 0) {
    snprintf(zeile, sizeof(zeile), "Rekord: -");  // noch keine Bestzeit
  } else {
    snprintf(zeile, sizeof(zeile), "Rekord: %u%s", game::state().rekord[v.spielItem], einheit);
  }
  sprite(sprites::SYM_STERN, 4, y);
  u8g2.drawUTF8(14, y + 8, zeile);
  if (sp == game::Spiel::RechenHuepfer) {  // kleine Schrift, damit es neben „Rekord“ passt
    u8g2.setFont(u8g2_font_5x7_tf);
    snprintf(zeile, sizeof(zeile), "%s", game::rechenstufeName(game::rechenstufe()));
    u8g2.drawUTF8(126 - u8g2.getUTF8Width(zeile), y + 7, zeile);
    u8g2.setFont(u8g2_font_6x10_tf);
  }
  if (static_cast<game::Spiel>(v.spielItem) == game::Spiel::WasPasst) {
    snprintf(zeile, sizeof(zeile), "Stufe %u", game::lesestufe());
    u8g2.drawUTF8(124 - u8g2.getUTF8Width(zeile), y + 8, zeile);
  }

}

// „Links oder Rechts?“: ganzer Bildschirm
void spielLR(uint32_t now) {
  const spiel_lr::Zustand& z = spiel_lr::zustand();
  const Satz& b = satz();

  if (z.phase == spiel_lr::Phase::Ende) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* titel = z.treffer >= balance::LR_JUBEL_AB ? "Super!" : "Geschafft!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
    char zeile[24];
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "%u von %u richtig", z.treffer, balance::LR_RUNDEN);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 30, zeile);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 36);
    u8g2.drawUTF8((128 - w) / 2 + 10, 44, zeile);
    if (z.ergebnis.rekord && (now / 400) % 2) {
      const char* rekord = "Neuer Rekord!";
      u8g2.drawUTF8((128 - u8g2.getUTF8Width(rekord)) / 2, 58, rekord);
    }
    return;
  }

  // oben: Frage bzw. Ergebnis der Runde
  const bool zeigen = z.phase == spiel_lr::Phase::Zeigen;
  const bool treffer = zeigen && z.tippLinks == z.figurLinks;
  u8g2.setFont(zeigen ? u8g2_font_helvB10_tf : u8g2_font_6x10_tf);
  char frage[32];
  snprintf(frage, sizeof(frage), "Wohin schaut %s?", figur::NAME);
  const char* oben = !zeigen ? frage : treffer ? "Richtig!" : "Daneben!";
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(oben)) / 2, zeigen ? 12 : 9, oben);

  // Die Figur: geradeaus, beim Zeigen zur Seite gerückt und mit Blick dorthin
  int x = PET_X_MITTE;
  const Sprite* bild = b.hop1;
  if (zeigen) {
    bild = z.figurLinks ? b.links : b.rechts;
    x += z.figurLinks ? -12 : 12;
  } else if ((now / 600) % 2) {
    bild = b.hop2;
  }
  sprite(*bild, x, 14);

  // unten: A ◀ links, rechts ▶ C; der Tipp des Kindes wird beim Zeigen invertiert
  u8g2.setFont(u8g2_font_6x10_tf);
  for (uint8_t seite = 0; seite < 2; seite++) {
    const bool links = seite == 0;
    const int bx = links ? 0 : 104;
    const bool getippt = zeigen && z.tippLinks == links;
    if (getippt) {
      u8g2.drawBox(bx, 52, 24, 12);
      u8g2.setDrawColor(0);
    }
    if (links) {
      u8g2.drawTriangle(bx + 3, 58, bx + 9, 54, bx + 9, 62);
      u8g2.drawStr(bx + 13, 62, "A");
    } else {
      u8g2.drawStr(bx + 5, 62, "C");
      u8g2.drawTriangle(bx + 21, 58, bx + 15, 54, bx + 15, 62);
    }
    u8g2.setDrawColor(1);
  }

  // Mitte unten: eine Markierung pro Runde (Stern = Treffer, Strich = daneben, Kreis = offen)
  for (uint8_t r = 0; r < balance::LR_RUNDEN; r++) {
    const int mx = 64 - balance::LR_RUNDEN * 5 + r * 10 + 1;
    const bool fertig = r + 1 < z.runde || (r + 1 == z.runde && zeigen);
    if (!fertig) {
      u8g2.drawCircle(mx + 3, 58, 3);
    } else if (z.trefferBits & (1u << r)) {
      sprite(sprites::SYM_STERN, mx, 54);
    } else {
      u8g2.drawHLine(mx, 58, 7);
    }
  }
}

// ------------------------------------------------------------------ Lesen: Text umbrechen
// Zeichnet text mit der aktuellen Schrift in den Kasten (x, y, w, h); y = Oberkante.
// Umbruch nur zwischen Wörtern (Spieldesign 7), Wörter werden nie getrennt.
// Gibt false zurück, wenn nicht alles hineinpasst (dann später auf 2 Seiten verteilen).
bool textKasten(const char* text, int x, int y, int w, int h) {
  const int zeilenHoehe = u8g2.getAscent() - u8g2.getDescent() + 2;
  int zy = y + u8g2.getAscent();
  char zeile[64] = "";
  const char* p = text;
  while (*p) {
    // nächstes Wort (bis Leerzeichen) holen
    const char* ende = p;
    while (*ende && *ende != ' ') ende++;
    char versuch[64];
    snprintf(versuch, sizeof(versuch), "%s%s%.*s", zeile, zeile[0] ? " " : "",
             static_cast<int>(ende - p), p);
    if (zeile[0] && u8g2.getUTF8Width(versuch) > w) {  // passt nicht mehr: Zeile ausgeben
      if (zy - u8g2.getDescent() > y + h) return false;
      u8g2.drawUTF8(x, zy, zeile);
      zy += zeilenHoehe;
      snprintf(zeile, sizeof(zeile), "%.*s", static_cast<int>(ende - p), p);
    } else {
      snprintf(zeile, sizeof(zeile), "%s", versuch);
    }
    p = *ende ? ende + 1 : ende;
  }
  if (zeile[0]) {
    if (zy - u8g2.getDescent() > y + h) return false;
    u8g2.drawUTF8(x, zy, zeile);
  }
  return true;
}

// Kandidaten für die Lese-Schrift (alle mit Umlauten, ß und »«; „“ kennen sie nicht)
const uint8_t* const LESE_SCHRIFTEN[app::SCHRIFT_ANZAHL] = {
    u8g2_font_6x10_tf,   // 1: klein, Pixel
    u8g2_font_helvR10_tf,  // 2: wie im Buch
    u8g2_font_helvB10_tf,  // 3: wie im Buch, fett
    u8g2_font_7x13_tf,   // 4: groß, Pixel
};

// ------------------------------------------------------------------ Lesen
// Lese-Schrift: vom Kind ausgesucht (Schriftproben, Schrift 2 „wie im Buch“)
const uint8_t* const LESE_SCHRIFT = u8g2_font_helvR10_tf;
constexpr int BILD_BREITE = 28;  // 24 px Bild + Abstand

// Umbruch einer Seite in Zeilen (nur zwischen Wörtern). Die Zeilen zeigen in u.text.
struct Umbruch {
  char text[200];
  uint8_t zeilen;
  uint8_t start[16];
  uint8_t laenge[16];
};

void umbrechen(const char* roh, int breite, Umbruch& u) {
  inhalte::mitName(roh, u.text, sizeof(u.text));
  u.zeilen = 0;
  char probe[200];
  int zStart = -1, zLaenge = 0;  // aktuelle Zeile
  const char* p = u.text;
  while (*p && u.zeilen < 16) {
    while (*p == ' ') p++;
    if (!*p) break;
    const char* ende = p;
    while (*ende && *ende != ' ') ende++;
    const int wStart = p - u.text, wLaenge = ende - p;
    if (zStart < 0) {  // erstes Wort der Zeile passt immer (notfalls zu breit)
      zStart = wStart;
      zLaenge = wLaenge;
    } else {
      const int neu = wStart + wLaenge - zStart;
      snprintf(probe, sizeof(probe), "%.*s", neu, u.text + zStart);
      if (u8g2.getUTF8Width(probe) <= breite) {
        zLaenge = neu;
      } else {
        u.start[u.zeilen] = zStart;
        u.laenge[u.zeilen++] = zLaenge;
        zStart = wStart;
        zLaenge = wLaenge;
      }
    }
    p = ende;
  }
  if (zStart >= 0 && u.zeilen < 16) {
    u.start[u.zeilen] = zStart;
    u.laenge[u.zeilen++] = zLaenge;
  }
}

int zeilenHoehe() { return u8g2.getAscent() - u8g2.getDescent() + 2; }
int zeilenProBildschirm() { return 64 / zeilenHoehe(); }

// Aufteilung einer Seite auf Bildschirme. Bei einer Wahl stehen die beiden
// A/C-Zeilen unten auf dem letzten Bildschirm, darüber der Rest des Textes.
struct Aufteilung {
  uint8_t teile;
  uint8_t volle;  // Bildschirme mit vollen P Textzeilen vor dem letzten
};

Aufteilung aufteilen(uint8_t zeilen, bool wahl) {
  const uint8_t P = zeilenProBildschirm();
  if (!wahl) {
    const uint8_t t = zeilen == 0 ? 1 : (zeilen + P - 1) / P;
    return {t, static_cast<uint8_t>(t - 1)};
  }
  const uint8_t rest = P > 2 ? P - 2 : 0;  // Platz für Text auf dem Wahl-Bildschirm
  if (zeilen <= rest) return {1, 0};
  const uint8_t volle = (zeilen - rest + P - 1) / P;
  return {static_cast<uint8_t>(volle + 1), volle};
}

void weiterPfeil() { u8g2.drawTriangle(121, 57, 121, 63, 126, 60); }  // ▶

void leseSeite(const app::LeseStand& l, const inhalte::Kapitel& k) {
  u8g2.setFont(LESE_SCHRIFT);
  const inhalte::Seite& s = k.seiten[l.seite];
  const bool bild = s.bild != nullptr;
  const int x = bild ? BILD_BREITE : 0;
  Umbruch u;
  umbrechen(s.text, 128 - x - (bild ? 0 : 0), u);
  const bool wahl = s.wahlAnzahl == 2;
  const Aufteilung a = aufteilen(u.zeilen, wahl);
  const uint8_t P = zeilenProBildschirm();
  const int zh = zeilenHoehe();
  const uint8_t von = l.teil * P;
  uint8_t bis = von + P;
  if (bis > u.zeilen) bis = u.zeilen;
  if (bild) sprite(*s.bild, 0, (64 - 24) / 2);

  char zeile[200];
  int y = u8g2.getAscent() + 1;
  for (uint8_t i = von; i < bis; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8(x, y, zeile);
    y += zh;
  }

  const bool letzter = l.teil + 1 >= a.teile;
  if (wahl && letzter) {  // A/C-Zeilen unten, Taste als invertiertes Kästchen
    for (uint8_t i = 0; i < 2; i++) {
      const int zy = 64 - (2 - i) * zh;
      u8g2.drawRBox(0, zy + 1, 12, zh - 2, 2);
      u8g2.setDrawColor(0);
      u8g2.setFont(u8g2_font_6x10_tf);
      u8g2.drawStr(3, zy + zh - 4, i == 0 ? "A" : "C");
      u8g2.setDrawColor(1);
      u8g2.setFont(LESE_SCHRIFT);
      u8g2.drawUTF8(16, zy + u8g2.getAscent() + 1, s.wahl[i].text);
    }
  } else {
    weiterPfeil();  // es geht immer weiter: nächster Bildschirm, nächste Seite oder „Ende“
  }
}

void leseTitel(const inhalte::Kapitel& k, uint8_t nr) {
  char zeile[64];
  u8g2.setFont(u8g2_font_6x10_tf);
  snprintf(zeile, sizeof(zeile), "Kapitel %u", nr + 1);
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 12, zeile);
  u8g2.setFont(u8g2_font_helvB10_tf);
  Umbruch u;
  umbrechen(k.titel, 124, u);
  int y = 32;
  for (uint8_t i = 0; i < u.zeilen && i < 2; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, y, zeile);
    y += 15;
  }
  weiterPfeil();
}

void leseEnde(bool mitFrage) {
  u8g2.setFont(u8g2_font_helvB10_tf);
  const char* t1 = "Ende";
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(t1)) / 2, 18, t1);
  u8g2.setFont(LESE_SCHRIFT);
  Umbruch u;  // umbrechen, damit nichts über den Rand ragt
  umbrechen(mitFrage ? "Jetzt kommt eine Frage." : "Toll gelesen!", 116, u);
  char zeile[64];
  int y = 38;
  for (uint8_t i = 0; i < u.zeilen && i < 2; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, y, zeile);
    y += zeilenHoehe();
  }
  if (mitFrage) weiterPfeil();
}

void lesen(const app::View& v) {
  const app::LeseStand& l = v.lesen;
  const inhalte::Kapitel& k = inhalte::abenteuer(l.abenteuer).kapitel[l.kapitel];
  if (l.seite == app::LESEN_TITEL) {
    leseTitel(k, l.kapitel);
  } else if (l.seite == app::LESEN_ENDE) {
    leseEnde(l.mitFrage);
  } else {
    leseSeite(l, k);
  }
}

// Figurenbilder aus der Wortliste (FIG_KIND_*) zeigen die Figur so, wie sie gerade aussieht
const Sprite& figurWieJetzt(const Sprite* s) {
  const Satz& b = satz();
  if (s == &sprites::FIG_KIND_SLEEP) return *b.sleep;
  if (s == &sprites::FIG_KIND_EAT) return *b.eat;
  if (s == &sprites::FIG_KIND_HAPPY) return *b.happy;
  if (s == &sprites::FIG_KIND_SAD) return *b.sad;
  if (s == &sprites::FIG_KIND_LINKS) return *b.links;
  if (s == &sprites::FIG_KIND_RECHTS) return *b.rechts;
  return *s;
}

// „Flatter-Vogel“: Röhren von rechts, Vogel links, oben Röhren-Zahl und Leben
void spielFV(uint32_t now) {
  const spiel_fv::Zustand& z = spiel_fv::zustand();
  char zeile[28];

  if (z.phase == spiel_fv::Phase::Erklaerung) {
    sprite(sprites::VOGEL_1, 56, 6);
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* z1 = "B = flattern";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(z1)) / 2, 34, z1);
    u8g2.setFont(u8g2_font_6x10_tf);
    const char* z2 = "Fliege durch Lücken!";  // kürzer, sonst ragt es links heraus
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(z2)) / 2, 47, z2);
    u8g2.setFont(u8g2_font_5x7_tf);
    const char* z3 = "A drücken zum Starten";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(z3)) / 2, 62, z3);
    return;
  }

  if (z.phase == spiel_fv::Phase::Ende) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* titel = z.roehren >= balance::FV_JUBEL_AB ? "Super geflogen!" : "Geschafft!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "%u Röhren", z.roehren);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 30, zeile);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 36);
    u8g2.drawUTF8((128 - w) / 2 + 10, 44, zeile);
    if (z.ergebnis.rekord && (now / 400) % 2) {
      const char* rekord = "Neuer Rekord!";
      u8g2.drawUTF8((128 - u8g2.getUTF8Width(rekord)) / 2, 58, rekord);
    }
    return;
  }

  // Kopfzeile
  u8g2.setFont(u8g2_font_5x7_tf);
  snprintf(zeile, sizeof(zeile), "%u", z.roehren);
  u8g2.drawStr(0, 7, zeile);
  for (uint8_t i = 0; i < balance::FV_LEBEN; i++) {
    sprite(i < z.leben ? sprites::SYM_HERZ : sprites::SYM_HERZ_LEER, 128 - (balance::FV_LEBEN - i) * 9, 0);
  }
  u8g2.drawHLine(0, spiel_fv::OBEN - 1, 128);

  // Röhren: oben und unten je ein Rohr mit breiterem Rand an der Lücke
  for (const spiel_fv::Roehre& r : z.r) {
    if (!r.aktiv) continue;
    const int x = static_cast<int>(r.x), b = balance::FV_ROEHRE_B;
    const int obenEnde = r.lueckeY, untenAnfang = r.lueckeY + r.luecke;
    if (obenEnde > spiel_fv::OBEN) u8g2.drawFrame(x + 1, spiel_fv::OBEN, b - 2, obenEnde - spiel_fv::OBEN);
    u8g2.drawBox(x, obenEnde - 4, b, 4);
    u8g2.drawBox(x, untenAnfang, b, 4);
    if (untenAnfang + 4 < spiel_fv::UNTEN) {
      u8g2.drawFrame(x + 1, untenAnfang + 4, b - 2, spiel_fv::UNTEN - untenAnfang - 4);
    }
  }

  // Vogel: Flügel kurz nach dem Flattern unten, sonst oben; blinkt nach einem Treffer
  const bool blinkt = static_cast<int32_t>(now - z.schutzBis) < 0 && (now / 120) % 2;
  if (!blinkt) {
    const bool schlag = now - z.flatterZeit < 150;
    sprite(schlag ? sprites::VOGEL_2 : sprites::VOGEL_1, spiel_fv::VOGEL_X, static_cast<int>(z.y));
  }
}

// „Schnell-Drücker“: „Warte …“, dann heller Bildschirm mit „JETZT!“
void spielSD(uint32_t now) {
  const spiel_sd::Zustand& z = spiel_sd::zustand();
  char zeile[28];
  const Satz& b = satz();

  if (z.phase == spiel_sd::Phase::Ende) {
    u8g2.setFont(u8g2_font_6x10_tf);
    const char* titel = "Deine Bestzeit";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 10, titel);
    u8g2.setFont(u8g2_font_helvB18_tf);
    if (z.bestzeit > 0) {
      snprintf(zeile, sizeof(zeile), "%u ms", z.bestzeit);
    } else {
      snprintf(zeile, sizeof(zeile), "-");
    }
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 32, zeile);
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 37);
    u8g2.drawUTF8((128 - w) / 2 + 10, 45, zeile);
    if (z.ergebnis.rekord && (now / 400) % 2) {
      const char* rekord = "Neuer Rekord!";
      u8g2.drawUTF8((128 - u8g2.getUTF8Width(rekord)) / 2, 60, rekord);
    }
    return;
  }

  if (z.phase == spiel_sd::Phase::Erklaerung) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* z1 = "Drücke B bei";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(z1)) / 2, 18, z1);
    u8g2.setFont(u8g2_font_helvB18_tf);
    const char* z2 = "JETZT!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(z2)) / 2, 42, z2);
    u8g2.setFont(u8g2_font_5x7_tf);
    const char* z3 = "A drücken zum Starten";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(z3)) / 2, 62, z3);
    return;
  }

  if (z.phase == spiel_sd::Phase::Jetzt) {  // ganzer Bildschirm hell
    u8g2.drawBox(0, 0, 128, 64);
    u8g2.setDrawColor(0);
    u8g2.setFont(u8g2_font_helvB18_tf);
    const char* t = "JETZT!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(t)) / 2, 40, t);
    u8g2.setDrawColor(1);
    return;
  }

  const Sprite* bild = b.hop1;
  const char* oben = nullptr;
  int mx = PET_X_MITTE;
  switch (z.phase) {
    case spiel_sd::Phase::Warten: {
      static const char* PUNKTE[] = {"Warte", "Warte .", "Warte . .", "Warte . . ."};
      oben = PUNKTE[(now / 400) % 4];
      break;
    }
    case spiel_sd::Phase::Treffer:
      snprintf(zeile, sizeof(zeile), "%u ms", z.zeitMs);
      oben = zeile;
      bild = b.happy;
      break;
    case spiel_sd::Phase::ZuFrueh:  // Die Figur kichert und wackelt hin und her
      oben = "Ausgetrickst!";
      bild = (now / 120) % 2 ? b.links : b.rechts;
      mx += (now / 120) % 2 ? -3 : 3;
      break;
    default:  // zu langsam
      oben = "Zu langsam!";
      bild = b.sad;
      break;
  }
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(oben)) / 2, 12, oben);
  figurZeichnen(*bild, mx, 16);
  if (z.phase == spiel_sd::Phase::ZuFrueh) {
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawStr(mx + 34, 26, "hihi");
  }
  if (z.phase == spiel_sd::Phase::Treffer) {  // Sterne der Runde links neben der Figur
    for (uint8_t i = 0; i < z.ergebnisse[z.runde - 1]; i++) sprite(sprites::SYM_STERN, 8 + i * 10, 28);
  }
  // unten rechts: eine Markierung pro Runde (Punkt = geschafft, Strich = verpasst, Kreis = offen)
  for (uint8_t r = 0; r < balance::SD_RUNDEN; r++) {
    const int px = 128 - (balance::SD_RUNDEN - r) * 8;
    const bool fertig = r + 1 < z.runde || (r + 1 == z.runde && z.phase != spiel_sd::Phase::Warten);
    if (!fertig) {
      u8g2.drawCircle(px, 59, 2);
    } else if (z.ergebnisse[r] > 0) {
      u8g2.drawDisc(px, 59, 2);
    } else {
      u8g2.drawHLine(px - 2, 59, 5);
    }
  }
}

// „Rechen-Hüpfer“: Aufgabe oben groß, drei Antworten unten, A/B/C
void spielRH(uint32_t now) {
  const spiel_rh::Zustand& z = spiel_rh::zustand();
  char zeile[28];

  if (z.phase == spiel_rh::Phase::Ende) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* titel = z.richtige >= balance::RH_JUBEL_AB ? "Super gerechnet!" : "Geschafft!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "%u von %u richtig", z.richtige, balance::RH_AUFGABEN);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 30, zeile);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 36);
    u8g2.drawUTF8((128 - w) / 2 + 10, 44, zeile);
    if (z.ergebnis.rekord && (now / 400) % 2) {
      const char* rekord = "Neuer Rekord!";
      u8g2.drawUTF8((128 - u8g2.getUTF8Width(rekord)) / 2, 58, rekord);
    }
    return;
  }

  u8g2.drawHLine(0, 0, 128 * (z.nr - 1) / balance::RH_AUFGABEN);  // Fortschritt
  const game::Aufgabe& a = z.aufgabe;
  const bool zeigen = z.phase == spiel_rh::Phase::Zeigen;
  static const char* ZEICHEN[] = {"+", "-", "×"};  // × ist in Latin-1, also in der Schrift
  const char* zeichen = ZEICHEN[static_cast<uint8_t>(a.art)];
  if (zeigen) {  // mit Ergebnis statt „?“
    snprintf(zeile, sizeof(zeile), "%u %s %u = %u", a.a, zeichen, a.b, a.antworten[a.richtig]);
  } else {
    snprintf(zeile, sizeof(zeile), "%u %s %u = ?", a.a, zeichen, a.b);
  }
  u8g2.setFont(u8g2_font_helvB14_tf);
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 21, zeile);

  static const char* TASTEN[3] = {"A", "B", "C"};
  for (uint8_t pos = 0; pos < 3; pos++) {
    const int x = 2 + pos * 42;
    int y = 30;
    const bool richtig = pos == a.richtig;
    if (zeigen && richtig && z.gewaehlt == a.richtig && (now / 150) % 2) y -= 4;  // hüpft
    snprintf(zeile, sizeof(zeile), "%u", a.antworten[pos]);
    u8g2.setFont(u8g2_font_helvB14_tf);
    const int zx = x + (40 - u8g2.getStrWidth(zeile)) / 2;
    if (zeigen && richtig) {  // richtige Antwort: invertiert
      u8g2.drawRBox(x, y, 40, 24, 4);
      u8g2.setDrawColor(0);
      u8g2.drawStr(zx, y + 19, zeile);
      u8g2.setDrawColor(1);
    } else {
      u8g2.drawRFrame(x, y, 40, 24, 4);
      u8g2.drawStr(zx, y + 19, zeile);
      if (zeigen && pos == z.gewaehlt) {  // falsch gewählt: durchgestrichen
        u8g2.drawLine(x + 2, y + 2, x + 37, y + 21);
        u8g2.drawLine(x + 37, y + 2, x + 2, y + 21);
      }
    }
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawStr(x + 18, 63, TASTEN[pos]);
  }
}

// „Obstregen“: oben Zeit und Obst, die Figur unten, Teile fallen von oben
void spielOR(uint32_t now) {
  const spiel_or::Zustand& z = spiel_or::zustand();
  char zeile[24];

  if (z.phase == spiel_or::Phase::Ende) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* titel = z.obst >= balance::OR_JUBEL_AB ? "Super gefangen!" : "Geschafft!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "%u Obst gefangen", z.obst);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 30, zeile);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 36);
    u8g2.drawUTF8((128 - w) / 2 + 10, 44, zeile);
    if (z.ergebnis.rekord && (now / 400) % 2) {
      const char* rekord = "Neuer Rekord!";
      u8g2.drawUTF8((128 - u8g2.getUTF8Width(rekord)) / 2, 58, rekord);
    }
    return;
  }

  // Kopfzeile: Sekunden links, Obst rechts
  u8g2.setFont(u8g2_font_5x7_tf);
  snprintf(zeile, sizeof(zeile), "%lu s", static_cast<unsigned long>((spiel_or::restMs(now) + 999) / 1000));
  u8g2.drawStr(0, 7, zeile);
  snprintf(zeile, sizeof(zeile), "%u", z.obst);
  const int w = u8g2.getStrWidth(zeile);
  u8g2.drawStr(128 - w, 7, zeile);
  sprite(sprites::OBST_APFEL, 128 - w - 10, 0);
  u8g2.drawHLine(0, 8, 128);

  static const Sprite* const BILDER[4] = {&sprites::OBST_APFEL, &sprites::OBST_BIRNE,
                                          &sprites::OBST_KIRSCHE, &sprites::OBST_STEIN};
  for (const spiel_or::Teil& t : z.teile) {
    if (t.aktiv) sprite(*BILDER[static_cast<uint8_t>(t.art)], static_cast<int>(t.x), static_cast<int>(t.y));
  }

  // Die Figur: schaut in Laufrichtung, freut sich beim Fangen, traurig wenn benommen
  const Satz& b = satz();
  const bool benommen = static_cast<int32_t>(now - z.benommenBis) < 0;
  const Sprite* bild = z.blick < 0 ? b.links : z.blick > 0 ? b.rechts : b.hop1;
  if (static_cast<int32_t>(now - z.gefangenBis) < 0) bild = b.happy;
  if (benommen) bild = b.sad;
  const int mx = static_cast<int>(z.figurX);
  figurZeichnen(*bild, mx, spiel_or::FIGUR_Y);
  if (benommen && (now / 150) % 2) {  // Sternchen über dem Kopf
    sprite(sprites::SYM_STERN, mx + 4, spiel_or::FIGUR_Y - 6);
    sprite(sprites::SYM_STERN, mx + 20, spiel_or::FIGUR_Y - 4);
  }

  if (z.phase == spiel_or::Phase::Start) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* t = "A < Obst > C";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(t)) / 2, 26, t);
  }
}

// „Melodie-Memory“: oben Hinweis + Runde, unten drei Knöpfe (Dreieck, Kreis, Quadrat)
void knopfForm(uint8_t pos, int mx, int my) {
  switch (pos) {
    case 0: u8g2.drawTriangle(mx, my - 8, mx - 9, my + 7, mx + 9, my + 7); break;
    case 1: u8g2.drawDisc(mx, my, 8); break;
    default: u8g2.drawBox(mx - 7, my - 7, 15, 15); break;
  }
}

void spielMM(uint32_t now) {
  const spiel_mm::Zustand& z = spiel_mm::zustand();
  char zeile[28];

  if (z.phase == spiel_mm::Phase::Ende) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* titel = z.geschafft >= balance::MM_JUBEL_AB ? "Super gemerkt!" : "Geschafft!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "%u %s geschafft", z.geschafft, z.geschafft == 1 ? "Runde" : "Runden");
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 30, zeile);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 36);
    u8g2.drawUTF8((128 - w) / 2 + 10, 44, zeile);
    if (z.ergebnis.rekord && (now / 400) % 2) {
      const char* rekord = "Neuer Rekord!";
      u8g2.drawUTF8((128 - u8g2.getUTF8Width(rekord)) / 2, 58, rekord);
    }
    return;
  }

  const char* oben = "Hör gut zu!";
  switch (z.phase) {
    case spiel_mm::Phase::Nachspielen: oben = "Jetzt du!"; break;
    case spiel_mm::Phase::Richtig: oben = "Richtig!"; break;
    case spiel_mm::Phase::Falsch: oben = "Schade!"; break;
    default: break;
  }
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(0, 12, oben);
  u8g2.setFont(u8g2_font_6x10_tf);
  snprintf(zeile, sizeof(zeile), "%u %s", z.laenge, z.laenge == 1 ? "Ton" : "Töne");
  u8g2.drawUTF8(128 - u8g2.getUTF8Width(zeile), 11, zeile);
  // beim Nachspielen: Punkte für schon richtig gespielte Töne
  if (z.phase == spiel_mm::Phase::Nachspielen) {
    for (uint8_t i = 0; i < z.laenge && i < 32; i++) {
      const int px = 64 - z.laenge * 2 + i * 4;
      if (i < z.position) u8g2.drawBox(px, 16, 2, 2); else u8g2.drawPixel(px, 16);
    }
  }

  static const char* TASTEN[3] = {"A", "B", "C"};
  for (uint8_t pos = 0; pos < 3; pos++) {
    const int x = 2 + pos * 42, y = 22;
    const bool an = z.leuchtet == pos;
    // falsch: der richtige Knopf blinkt
    const bool blinkt = z.phase == spiel_mm::Phase::Falsch && (now / 200) % 2;
    if (an && !blinkt) {
      u8g2.drawRBox(x, y, 40, 34, 4);
      u8g2.setDrawColor(0);
      knopfForm(pos, x + 20, y + 16);
      u8g2.setDrawColor(1);
    } else {
      u8g2.drawRFrame(x, y, 40, 34, 4);
      knopfForm(pos, x + 20, y + 16);
    }
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawStr(x + 18, 63, TASTEN[pos]);
  }
}

// „Hüpfer“: die Figur links, Hindernisse kommen von rechts, Boden unten
void spielHU(uint32_t now) {
  const spiel_hu::Zustand& z = spiel_hu::zustand();
  char zeile[24];

  if (z.phase == spiel_hu::Phase::Ende) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* titel = z.meter() >= 100 ? "Super gehüpft!" : "Geschafft!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "%u Meter", z.meter());
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 30, zeile);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 36);
    u8g2.drawUTF8((128 - w) / 2 + 10, 44, zeile);
    if (z.ergebnis.rekord && (now / 400) % 2) {
      const char* rekord = "Neuer Rekord!";
      u8g2.drawUTF8((128 - u8g2.getUTF8Width(rekord)) / 2, 58, rekord);
    }
    return;
  }

  // oben: Meter links, Leben rechts
  u8g2.setFont(u8g2_font_5x7_tf);
  snprintf(zeile, sizeof(zeile), "%u m", z.meter());
  u8g2.drawStr(0, 7, zeile);
  for (uint8_t i = 0; i < balance::HU_LEBEN; i++) {
    sprite(i < z.leben ? sprites::SYM_HERZ : sprites::SYM_HERZ_LEER, 128 - (balance::HU_LEBEN - i) * 9, 0);
  }

  // Boden mit kleinen Strichen, die mitlaufen
  u8g2.drawHLine(0, spiel_hu::BODEN_Y, 128);
  const int versatz = static_cast<int>(z.strecke) % 16;
  for (int x = 16 - versatz; x < 128; x += 16) u8g2.drawPixel(x, spiel_hu::BODEN_Y + 2);

  for (const spiel_hu::Hindernis& h : z.hind) {
    if (!h.aktiv) continue;
    const Sprite& s = h.art == spiel_hu::Art::Kaktus ? sprites::HIND_KAKTUS : sprites::HIND_PFUETZE;
    sprite(s, static_cast<int>(h.x), spiel_hu::BODEN_Y - s.h);
  }

  // Die Figur: läuft (2 Bilder), in der Luft fröhlich, nach einem Treffer blinkt sie
  const Satz& b = satz();
  const bool blinkt = static_cast<int32_t>(now - z.schutzBis) < 0 && (now / 120) % 2;
  if (!blinkt) {
    const Sprite* bild = z.hoehe > 0 ? b.happy : ((now / 150) % 2 ? b.hop1 : b.hop2);
    const int y = spiel_hu::BODEN_Y - 29 - static_cast<int>(z.hoehe);
    figurZeichnen(*bild, spiel_hu::FIGUR_X, y);
  }

  if (z.phase == spiel_hu::Phase::Start) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* t = "B = springen";
    u8g2.drawUTF8(52 + (76 - u8g2.getUTF8Width(t)) / 2, 30, t);
  }
}

// „Was passt?“: Wort/Satz oben (max. 2 Zeilen), drei Bilder unten mit A/B/C
void spielWP(uint32_t now) {
  const spiel_wp::Zustand& z = spiel_wp::zustand();

  if (z.phase == spiel_wp::Phase::Ende) {
    u8g2.setFont(u8g2_font_helvB10_tf);
    const char* titel = z.richtige >= balance::WP_JUBEL_AB ? "Super gelesen!" : "Geschafft!";
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
    char zeile[28];
    u8g2.setFont(u8g2_font_6x10_tf);
    snprintf(zeile, sizeof(zeile), "%u von %u richtig", z.richtige, balance::WP_AUFGABEN);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, 30, zeile);
    snprintf(zeile, sizeof(zeile), "+%u", z.ergebnis.sterne);
    const int w = 10 + u8g2.getUTF8Width(zeile);
    sprite(sprites::SYM_STERN, (128 - w) / 2, 36);
    u8g2.drawUTF8((128 - w) / 2 + 10, 44, zeile);
    const char* unten = z.aufstieg ? nullptr : z.ergebnis.rekord ? "Neuer Rekord!" : nullptr;
    if (z.aufstieg) {
      snprintf(zeile, sizeof(zeile), "Jetzt Stufe %u!", game::lesestufe());
      unten = zeile;
    }
    if (unten && (now / 400) % 2) u8g2.drawUTF8((128 - u8g2.getUTF8Width(unten)) / 2, 58, unten);
    return;
  }

  // Fortschritt: dünne Linie ganz oben
  u8g2.drawHLine(0, 0, 128 * (z.aufgabe - 1) / balance::WP_AUFGABEN);

  const inhalte::Wort& w = inhalte::wort(z.wort);
  u8g2.setFont(LESE_SCHRIFT);
  Umbruch u;
  umbrechen(w.text, 128, u);
  char zeile[200];
  int y = u8g2.getAscent() + 2;
  if (u.zeilen == 1) y += zeilenHoehe() / 2;  // ein Wort: etwas tiefer, mittig über den Bildern
  for (uint8_t i = 0; i < u.zeilen && i < 2; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, y, zeile);
    y += zeilenHoehe();
  }

  // Bilder: 24 × 24 (oder die Figur 32 × 32) je in einem Drittel, Buchstabe links daneben
  uint8_t hoehe = 24;
  for (uint8_t pos = 0; pos < 3; pos++) {
    if (z.bilder[pos]->h > hoehe) hoehe = z.bilder[pos]->h;
  }
  const int by = 64 - hoehe;
  const bool zeigen = z.phase == spiel_wp::Phase::Zeigen;
  static const char* TASTEN[3] = {"A", "B", "C"};
  for (uint8_t pos = 0; pos < 3; pos++) {
    const Sprite& s = figurWieJetzt(z.bilder[pos]);
    const int x = pos * 43;
    const int bx = x + 10 + (32 - s.w) / 2;
    const int sy = by + (hoehe - s.h) / 2;
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.drawStr(x + 1, by + hoehe / 2 + 4, TASTEN[pos]);
    sprite(s, bx, sy);
    if (!zeigen) continue;
    if (pos == z.richtigPos) {  // richtiges Bild eingerahmt
      u8g2.drawRFrame(bx - 2, sy - 2, s.w + 4, s.h + 2, 3);
    } else if (pos == z.gewaehlt) {  // falsch gewählt: durchgestrichen
      u8g2.drawLine(bx - 1, sy - 1, bx + s.w, sy + s.h);
      u8g2.drawLine(bx + s.w, sy - 1, bx - 1, sy + s.h);
    }
  }
}

// Text zentriert über drei Bildern (max. 2 Zeilen) – Wunsch und Verständnisfrage
void textUeberBildern(const char* text) {
  u8g2.setFont(LESE_SCHRIFT);
  Umbruch u;
  umbrechen(text, 128, u);  // ersetzt auch {name}
  char zeile[200];
  int y = u8g2.getAscent() + 1;
  for (uint8_t i = 0; i < u.zeilen && i < 2; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8((128 - u8g2.getUTF8Width(zeile)) / 2, y, zeile);
    y += zeilenHoehe();
  }
}

// Drei 24×24-Bilder unten mit A/B/C, falsch probierte durchgestrichen
void dreiBilder(const Sprite* const bilder[3], uint8_t falsch) {
  static const char* TASTEN[3] = {"A", "B", "C"};
  for (uint8_t pos = 0; pos < 3; pos++) {
    const int x = pos * 43;
    const int bx = x + 13, by = 38;
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.drawStr(x + 3, by + 16, TASTEN[pos]);
    sprite(*bilder[pos], bx, by);
    if (falsch & (1u << pos)) {
      u8g2.drawLine(bx - 1, by - 1, bx + 24, by + 24);
      u8g2.drawLine(bx + 24, by - 1, bx - 1, by + 24);
    }
  }
}

// Kasten mitten auf dem Bildschirm (löscht, was darunter liegt)
void kasten(const char* text) {
  u8g2.setFont(u8g2_font_helvB10_tf);
  const int w = u8g2.getUTF8Width(text) + 12;
  const int x = (128 - w) / 2;
  u8g2.setDrawColor(0);
  u8g2.drawBox(x, 20, w, 22);
  u8g2.setDrawColor(1);
  u8g2.drawRFrame(x, 20, w, 22, 4);
  u8g2.drawUTF8(x + 6, 36, text);
}

// ------------------------------------------------------------------ Buch (Abenteuer)
const inhalte::Kapitel& kapitel(uint8_t a, uint8_t k) { return inhalte::abenteuer(a).kapitel[k]; }

void buchTitel(const char* titel) {
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(4, 12, titel);
  u8g2.drawHLine(0, 15, 128);
}

void buchMenue(const app::View& v) {
  buchTitel("Geschichte");
  const game::State& s = game::state();
  const bool da = s.abenteuerNr < inhalte::echteAbenteuer();
  char zeilen[3][28];
  if (!da) {
    snprintf(zeilen[0], sizeof(zeilen[0]), "Alles gelesen!");
  } else if (game::kapitelWartend() > 0) {
    snprintf(zeilen[0], sizeof(zeilen[0]), "Kapitel %u lesen", s.kapitelGelesen + 1);
  } else {
    snprintf(zeilen[0], sizeof(zeilen[0]), "Morgen geht's weiter");
  }
  snprintf(zeilen[1], sizeof(zeilen[1]), "Nochmal lesen");
  snprintf(zeilen[2], sizeof(zeilen[2]), "Forscherbuch (%u)", app::gelesenAnzahl());
  u8g2.setFont(u8g2_font_6x10_tf);
  for (uint8_t i = 0; i < app::BUCH_COUNT; i++) {
    const int y = 17 + i * 12;
    if (i == v.buchItem) {
      u8g2.drawBox(0, y, 128, 12);
      u8g2.setDrawColor(0);
    }
    u8g2.drawUTF8(4, y + 9, zeilen[i]);
    if (i == 0 && da && game::kapitelWartend() > 0) sprite(sprites::SYM_BUCH, 116, y + 2);
    u8g2.setDrawColor(1);
  }
  if (da) {  // unten: welches Abenteuer, wie weit
    char z[48];
    const inhalte::Abenteuer& ab = inhalte::abenteuer(s.abenteuerNr);
    snprintf(z, sizeof(z), "%u/%u %s", s.kapitelGelesen, ab.anzahl, ab.titel);
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawUTF8(2, 63, z);
  }
}

// Nochmal lesen: ein gelesenes Kapitel auswählen
void buchListe(const app::View& v) {
  buchTitel("Nochmal lesen");
  uint8_t a, k;
  app::gelesen(v.buchListe, a, k);
  char zeile[64];
  u8g2.setFont(u8g2_font_6x10_tf);
  snprintf(zeile, sizeof(zeile), "Kapitel %u", k + 1);
  u8g2.drawUTF8(4, 27, zeile);
  char titel[80];
  inhalte::mitName(kapitel(a, k).titel, titel, sizeof(titel));
  u8g2.setFont(u8g2_font_helvB10_tf);
  Umbruch u;
  umbrechen(titel, 124, u);
  int y = 42;
  for (uint8_t i = 0; i < u.zeilen && i < 2; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8(4, y, zeile);
    y += 14;
  }
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawUTF8(128 - u8g2.getUTF8Width("A anderes  B lesen"), 7 + 56, "A anderes  B lesen");
}

// Merksatz mit Bild (links 24×24) und Text rechts; ab y = oben
void merksatz(const inhalte::Kapitel& k, int oben) {
  u8g2.setFont(LESE_SCHRIFT);
  Umbruch u;
  umbrechen(k.merksatz, 104, u);
  const int zh = zeilenHoehe();
  const uint8_t platz = (64 - oben) / zh;
  const bool mitBild = u.zeilen <= platz;
  if (!mitBild) umbrechen(k.merksatz, 128, u);
  const int x = mitBild ? 24 : 0;
  if (mitBild) sprite(*k.frage.bilder[k.frage.richtig], 0, oben + ((64 - oben) - 24) / 2);
  char zeile[200];
  int y = oben + u8g2.getAscent() + 1;
  for (uint8_t i = 0; i < u.zeilen && i < platz; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8(x, y, zeile);
    y += zh;
  }
}

void forscherbuch(const app::View& v) {
  uint8_t a, k;
  app::gelesen(v.buchListe, a, k);
  char z[24];
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawUTF8(0, 8, "Forscherbuch");
  snprintf(z, sizeof(z), "%u/%u", v.buchListe + 1, app::gelesenAnzahl());
  u8g2.drawUTF8(128 - u8g2.getUTF8Width(z), 8, z);
  u8g2.drawHLine(0, 10, 128);
  merksatz(kapitel(a, k), 13);
}

void leseFrage(const app::View& v) {
  const app::LeseStand& l = v.lesen;
  const inhalte::Frage& f = kapitel(l.abenteuer, l.kapitel).frage;
  textUeberBildern(f.text);
  const Sprite* bilder[3];
  for (uint8_t pos = 0; pos < 3; pos++) bilder[pos] = f.bilder[l.reihe[pos]];
  dreiBilder(bilder, l.frageFalsch);
  if (v.frageHinweisBis != 0) kasten("Lies nochmal nach!");
}

// Frage richtig: Sterne und Merksatz (kommt ins Forscherbuch)
void merksatzSeite(const app::View& v) {
  const app::LeseStand& l = v.lesen;
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(0, 11, "Richtig!");
  if (v.kapitelSterne > 0) {
    char z[8];
    snprintf(z, sizeof(z), "+%u", v.kapitelSterne);
    u8g2.setFont(u8g2_font_6x10_tf);
    const int w = u8g2.getUTF8Width(z);
    u8g2.drawUTF8(128 - w, 10, z);
    sprite(sprites::SYM_STERN, 128 - w - 10, 2);
  }
  u8g2.drawHLine(0, 14, 128);
  merksatz(kapitel(l.abenteuer, l.kapitel), 16);
}

void schatzSeite(uint32_t now) {
  const game::State& s = game::state();
  const uint8_t a = s.abenteuerNr > 0 ? s.abenteuerNr - 1 : 0;
  u8g2.setFont(u8g2_font_helvB10_tf);
  const char* t = "Schatz gefunden!";
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(t)) / 2, 12, t);
  const Satz& b = satz();
  const int x = PET_X_MITTE, y = 18 - ((now / 400) % 2);  // Die Figur hüpft vor Freude
  figurZeichnen(*b.happy, x, y);
  sprite(sprites::SYM_GLITZER, x - 12, y + 4);
  sprite(sprites::SYM_GLITZER, x + 36, y + 10);
  u8g2.setFont(u8g2_font_6x10_tf);
  const char* name = inhalte::abenteuer(a).schatz;
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(name)) / 2, 62, name);
}

// Wunsch: oben max. 2 Zeilen Text, unten 3 Bilder mit A/B/C (Spieldesign 7: „Bei
// Bild-Auswahl-Aufgaben max. 2 Zeilen Text über den Bildern“)
void wunschSeite(const app::View& v, uint32_t now) {
  const inhalte::Wunsch& w = inhalte::wunsch(v.wunsch);
  textUeberBildern(w.text);
  const Sprite* bilder[3];
  for (uint8_t pos = 0; pos < 3; pos++) bilder[pos] = w.bilder[v.wunschPos[pos]];
  dreiBilder(bilder, v.wunschFalsch);  // falsch probiert: durchgestrichen
  (void)now;
}

// Kleiner Satz ohne Aufgabe: die Figur links, Sprechblase rechts
void spruchSeite(const app::View& v) {
  const Satz& b = satz();
  sprite(*b.happy, 0, 18);
  u8g2.drawRFrame(36, 1, 92, 62, 5);
  u8g2.drawLine(36, 40, 30, 46);  // Spitze der Blase zur Figur
  u8g2.drawLine(30, 46, 36, 46);
  u8g2.setFont(LESE_SCHRIFT);
  Umbruch u;
  umbrechen(v.spruchText ? v.spruchText : inhalte::satz(v.spruch), 84, u);
  char zeile[200];
  const int zh = zeilenHoehe();
  int y = (64 - u.zeilen * zh) / 2 + u8g2.getAscent() + 1;
  for (uint8_t i = 0; i < u.zeilen && i < 4; i++) {
    snprintf(zeile, sizeof(zeile), "%.*s", u.laenge[i], u.text + u.start[i]);
    u8g2.drawUTF8(40, y, zeile);
    y += zh;
  }
}

// Beispielseiten aus dem ersten Abenteuer (längste Seiten, mit/ohne Bild, mit Wahl)
void schriftprobe(const app::View& v, uint32_t now) {
  if (now - v.schriftSeit < 700) {  // nach dem Umschalten kurz die Nummer zeigen
    char n[4];
    snprintf(n, sizeof(n), "%u", v.schrift + 1);
    u8g2.setFont(u8g2_font_helvB24_tn);
    u8g2.drawStr((128 - u8g2.getStrWidth(n)) / 2, 44, n);
    return;
  }
  u8g2.setFont(LESE_SCHRIFTEN[v.schrift]);
  bool passt = true;
  switch (v.probe) {
    case 0:  // Bild links, Text rechts
      sprite(sprites::BILD_UNKE, 0, 4);
      passt = textKasten("Ulla ist traurig. »Der Wind hat mein Buch zerpustet!«", 28, 0, 100, 64);
      break;
    case 1: {  // Entscheidung: Text oben, Wahl-Zeilen unten
      const int zh = u8g2.getAscent() - u8g2.getDescent() + 2;
      char probe[80];
      inhalte::mitName("»Wo ist die Seite?«, fragt Ulla. Wohin soll {name} gehen?", probe,
                       sizeof(probe));
      passt = textKasten(probe, 0, 0, 128, 64 - 2 * zh);
      u8g2.drawUTF8(0, 64 - zh - u8g2.getDescent() - 1, "A: Über den Stamm");
      u8g2.drawUTF8(0, 64 - u8g2.getDescent() - 1, "C: Über die Steine");
      break;
    }
    default:  // längste Seite, mit Bild
      sprite(sprites::BILD_UNKE, 0, 4);
      passt = textKasten("Nach dem Anfassen von Tieren und Pflanzen: Hände waschen!", 28, 0, 100, 64);
      break;
  }
  if (!passt) u8g2.drawTriangle(122, 58, 122, 64, 127, 61);  // ▶ = geht auf 2. Seite weiter
}

// ------------------------------------------------------------------ Eltern-Menü
// Schlicht, nur Text: Das Eltern-Menü ist nicht für das Kind gedacht.
void elternTitel(const char* titel) {
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawUTF8(0, 8, titel);
  u8g2.drawHLine(0, 10, 128);
}

// Zeile mit invertiertem Balken, wenn ausgewählt. y = Oberkante.
void elternZeile(int y, int hoehe, bool ausgewaehlt) {
  if (ausgewaehlt) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, y, 128, hoehe);
    u8g2.setDrawColor(0);
  } else {
    u8g2.setDrawColor(1);
  }
}

void elternMenue(const app::View& v) {
  elternTitel("Eltern-Menü");
  char z[16];
  snprintf(z, sizeof(z), "%u/%u", v.elternItem + 1, app::ELTERN_COUNT);
  u8g2.drawStr(128 - u8g2.getStrWidth(z), 8, z);

  constexpr uint8_t ZEILEN = 4;  // mehr passen nicht → Liste scrollt mit
  const uint8_t erste = v.elternItem < ZEILEN ? 0 : v.elternItem - (ZEILEN - 1);
  for (uint8_t n = 0; n < ZEILEN && erste + n < app::ELTERN_COUNT; n++) {
    const uint8_t i = erste + n;
    const int y = 13 + n * 12;
    elternZeile(y, 12, i == v.elternItem);
    u8g2.drawUTF8(4, y + 9, app::elternName(i));
    z[0] = 0;
    tm l;
    switch (static_cast<app::ElternItem>(i)) {
      case app::ElternItem::Zeitraffer: snprintf(z, sizeof(z), "x%u", v.zeitraffer); break;
      case app::ElternItem::Uhrzeit:
        if (uhr::lokal(uhr::jetzt(), l)) {
          snprintf(z, sizeof(z), "%02d:%02d", l.tm_hour, l.tm_min);
        } else {
          snprintf(z, sizeof(z), "--:--");
        }
        break;
      case app::ElternItem::Schule:
        snprintf(z, sizeof(z), "%s", uhr::plan().schuleAn ? "an" : "Ferien");
        break;
      case app::ElternItem::Rechenstufe:
        snprintf(z, sizeof(z), "%u", game::rechenstufe());
        break;
      case app::ElternItem::Lesestufe:
        snprintf(z, sizeof(z), "%u (%u/%u)", game::lesestufe(), game::state().guteRunden,
                 balance::WP_AUFSTIEG_RUNDEN);
        break;
      default: break;
    }
    if (z[0]) u8g2.drawUTF8(124 - u8g2.getUTF8Width(z), y + 9, z);
  }
  u8g2.setDrawColor(1);
}

// Eltern-Menü „WLAN an“: Adresse der Webseite oder was gerade schiefgeht
void elternWlan(const app::View&) {
  elternTitel("WLAN an");
  u8g2.setFont(u8g2_font_6x10_tf);
  char zeile[32];
  if (wlan::webLaeuft()) {
    snprintf(zeile, sizeof(zeile), "http://%s.local", figur::ID);
    u8g2.drawUTF8(0, 24, zeile);
    wlan::adresse(zeile, sizeof(zeile));
    char z2[40];
    snprintf(z2, sizeof(z2), "oder %s", zeile);
    u8g2.drawUTF8(0, 36, z2);
    u8g2.drawUTF8(0, 48, web::mitPasswort() ? "Benutzer: eltern" : "ohne Passwort");
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawUTF8(0, 63, "C = aus (sonst nach 10 min)");
  } else if (wlan::webAktiv()) {
    u8g2.drawUTF8(0, 30, "verbindet ...");
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawUTF8(0, 63, "C = abbrechen");
  } else {
    wlan::statusText(zeile, sizeof(zeile));
    u8g2.drawUTF8(0, 30, zeile);
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.drawUTF8(0, 63, "B = nochmal  C = zurück");
  }
}

// Uhr stellen / Ruhezeit einstellen. Große Ziffern, ausgewähltes Feld invertiert.
void elternZeit(const app::View& v) {
  const app::ZeitEditor& z = v.zeit;
  const bool istUhr = z.art == app::ZeitArt::Uhr;
  elternTitel(istUhr ? "Uhrzeit" : z.art == app::ZeitArt::Schlafenszeit ? "Schlafenszeit"
                                                                      : "Schulzeit");
  // „OK“ oben rechts ist das letzte Feld
  const bool okGewaehlt = z.feld == app::zeitFelder(z.art);
  elternZeile(0, 10, false);
  if (okGewaehlt) {
    u8g2.drawBox(104, 0, 24, 10);
    u8g2.setDrawColor(0);
  }
  u8g2.drawStr(110, 8, "OK");
  u8g2.setDrawColor(1);

  // Felder: Text, Spalte (in Zeichen à 10 px), Zeile
  struct Feld { char text[6]; uint8_t spalte; uint8_t zeile; };
  Feld f[5];
  uint8_t n = 0;
  const char* links[2] = {nullptr, nullptr};
  if (istUhr) {
    snprintf(f[0].text, 6, "%02d", z.wert[0]); f[0].spalte = 3; f[0].zeile = 0;  // HH
    snprintf(f[1].text, 6, "%02d", z.wert[1]); f[1].spalte = 6; f[1].zeile = 0;  // MM
    snprintf(f[2].text, 6, "%02d", z.wert[2]); f[2].spalte = 1; f[2].zeile = 1;  // TT
    snprintf(f[3].text, 6, "%02d", z.wert[3]); f[3].spalte = 4; f[3].zeile = 1;  // MM
    snprintf(f[4].text, 6, "%04d", z.wert[4]); f[4].spalte = 7; f[4].zeile = 1;  // JJJJ
    n = 5;
  } else {
    links[0] = "von";
    links[1] = "bis";
    for (uint8_t i = 0; i < 4; i++) {
      snprintf(f[i].text, 6, "%02d", z.wert[i]);
      f[i].spalte = i % 2 == 0 ? 5 : 8;
      f[i].zeile = i / 2;
    }
    n = 4;
  }
  constexpr int X0 = 9, ZEILE_Y[2] = {32, 56}, CW = 10;  // 10x20-Schrift
  u8g2.setFont(u8g2_font_10x20_tf);
  for (uint8_t zl = 0; zl < 2; zl++) {  // Trennzeichen und Beschriftung
    if (links[zl]) u8g2.drawStr(X0, ZEILE_Y[zl], links[zl]);
  }
  if (istUhr) {
    u8g2.drawStr(X0 + 5 * CW, ZEILE_Y[0], ":");
    u8g2.drawStr(X0 + 3 * CW, ZEILE_Y[1], ".");
    u8g2.drawStr(X0 + 6 * CW, ZEILE_Y[1], ".");
  } else {
    u8g2.drawStr(X0 + 7 * CW, ZEILE_Y[0], ":");
    u8g2.drawStr(X0 + 7 * CW, ZEILE_Y[1], ":");
  }
  for (uint8_t i = 0; i < n; i++) {
    const int x = X0 + f[i].spalte * CW, y = ZEILE_Y[f[i].zeile];
    if (i == z.feld) {
      u8g2.drawBox(x - 1, y - 16, strlen(f[i].text) * CW + 2, 19);
      u8g2.setDrawColor(0);
    }
    u8g2.drawStr(x, y, f[i].text);
    u8g2.setDrawColor(1);
  }
}

void elternWerte(const app::View& v) {
  const char* namen[] = {"Hunger", "Laune", "Energie", "Sauber", "Stufe"};
  u8g2.setFont(u8g2_font_6x10_tf);
  for (uint8_t i = 0; i < static_cast<uint8_t>(game::Wert::Count); i++) {
    const int y = 2 + i * 12;
    elternZeile(y, 12, i == v.werteItem);
    u8g2.drawUTF8(4, y + 9, namen[i]);
    const game::Wert w = static_cast<game::Wert>(i);
    const uint8_t n = game::wert(w);
    if (w == game::Wert::Stufe) {
      u8g2.drawUTF8(44, y + 9, game::stufeName(static_cast<game::Stufe>(n)));
    } else {
      for (uint8_t h = 0; h < 4; h++) {
        sprite(h < n ? sprites::SYM_HERZ : sprites::SYM_HERZ_LEER, 64 + h * 12, y + 2);
      }
    }
  }
  u8g2.setDrawColor(1);
}

void elternInfo(const app::View& v) {
  char zeile[32];
  u8g2.setFont(u8g2_font_6x10_tf);
  snprintf(zeile, sizeof(zeile), "FW %s %.6s", version::FIRMWARE, version::GEBAUT);
  u8g2.drawUTF8(0, 9, zeile);
  wlan::statusText(zeile, sizeof(zeile));
  u8g2.drawUTF8(0, 19, zeile);
  if (battery::hatAkku()) {
    snprintf(zeile, sizeof(zeile), "Akku %u mV %u%%", battery::millivolt(), battery::prozent());
  } else {  // Messwert trotzdem zeigen: so sieht man, was der offene Pin liefert
    snprintf(zeile, sizeof(zeile), "Akku keiner (%u mV)", battery::millivolt());
  }
  u8g2.drawUTF8(0, 30, zeile);
  snprintf(zeile, sizeof(zeile), "USB %s", HWCDC::isPlugged() ? "verbunden" : "nicht verbunden");
  u8g2.drawUTF8(0, 41, zeile);
  const uint32_t sek = game::state().alterSekunden;
  snprintf(zeile, sizeof(zeile), "Alter %lu T %02lu:%02lu", static_cast<unsigned long>(sek / 86400),
           static_cast<unsigned long>(sek / 3600 % 24), static_cast<unsigned long>(sek / 60 % 60));
  u8g2.drawUTF8(0, 52, zeile);
  snprintf(zeile, sizeof(zeile), "Zeitraffer x%u", v.zeitraffer);
  u8g2.drawUTF8(0, 63, zeile);
}

void elternReset(const app::View& v) {
  u8g2.setFont(u8g2_font_helvB10_tf);
  const char* titel = "Neues Spiel?";
  u8g2.drawUTF8((128 - u8g2.getUTF8Width(titel)) / 2, 14, titel);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawUTF8(4, 28, "Alles wird gelöscht.");
  u8g2.drawUTF8(4, 40, "Wirklich? B halten");
  u8g2.drawFrame(4, 44, 120, 9);
  u8g2.drawBox(6, 46, v.resetProzent * 116 / 100, 5);
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawUTF8(4, 63, "C = zurück");
}

}  // namespace

void begin() {
  u8g2.setBusClock(400000);  // schnelleres I2C → flüssigere Animation
  u8g2.begin();
  u8g2.setBitmapMode(1);     // Bitmaps transparent: 0-Bits übermalen nichts
}

void akkuLeer() {
  if (powerSave) {
    u8g2.setPowerSave(0);
    powerSave = false;
  }
  u8g2.setContrast(255);
  dimmed = false;
  u8g2.clearBuffer();
  sprite(sprites::FIG_KIND_SLEEP, 4, 16);
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(44, 26, "Akku leer");
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawUTF8(44, 44, "Bitte laden.");
  u8g2.sendBuffer();
}

uint8_t leseTeile(const inhalte::Seite& seite) {
  u8g2.setFont(LESE_SCHRIFT);
  Umbruch u;
  umbrechen(seite.text, seite.bild ? 128 - BILD_BREITE : 128, u);
  return aufteilen(u.zeilen, seite.wahlAnzahl == 2).teile;
}

void aus() {
  u8g2.setPowerSave(1);
  powerSave = true;
}

void updateFortschritt(uint8_t prozent) {
  if (powerSave) {
    u8g2.setPowerSave(0);
    powerSave = false;
  }
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_helvB10_tf);
  u8g2.drawUTF8(4, 16, "Neue Firmware");
  u8g2.setFont(u8g2_font_6x10_tf);
  char z[24];
  snprintf(z, sizeof(z), "wird geladen: %u %%", prozent);
  u8g2.drawUTF8(4, 32, z);
  u8g2.drawFrame(4, 40, 120, 10);
  u8g2.drawBox(6, 42, prozent * 116 / 100, 6);
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawUTF8(4, 62, "Nicht ausschalten!");
  u8g2.sendBuffer();
}

void abbild(uint8_t* out) {
  app::View v = app::view();
  v.screen = app::Screen::Main;
  v.displayOn = true;
  v.hinweis = nullptr;
  u8g2.clearBuffer();
  hauptbildschirm(v, millis());
  memcpy(out, u8g2.getBufferPtr(), ABBILD_BYTES);
}

void draw(const app::View& v, uint32_t now) {
  if (!v.displayOn) {
    if (!powerSave) {
      u8g2.setPowerSave(1);
      powerSave = true;
    }
    return;
  }
  if (powerSave) {
    u8g2.setPowerSave(0);
    powerSave = false;
  }

  const bool sollDunkel = game::state().schlaeft;  // „Display dunkler“ beim Schlafen
  if (sollDunkel != dimmed) {
    u8g2.setContrast(sollDunkel ? 8 : 255);
    dimmed = sollDunkel;
  }

  u8g2.clearBuffer();
  switch (v.screen) {
    case app::Screen::Main: hauptbildschirm(v, now); break;
    case app::Screen::Status: statusseite(v); break;
    case app::Screen::Bald: baldseite(v); break;
    case app::Screen::Essen: essenseite(v); break;
    case app::Screen::Ritual: ritualSeite(v, now); break;
    case app::Screen::Spielhalle: spielhalle(v); break;
    case app::Screen::SpielLR: spielLR(now); break;
    case app::Screen::SpielWP: spielWP(now); break;
    case app::Screen::SpielHU: spielHU(now); break;
    case app::Screen::SpielMM: spielMM(now); break;
    case app::Screen::SpielOR: spielOR(now); break;
    case app::Screen::SpielRH: spielRH(now); break;
    case app::Screen::SpielSD: spielSD(now); break;
    case app::Screen::SpielFV: spielFV(now); break;
    case app::Screen::Eltern: elternMenue(v); break;
    case app::Screen::ElternWerte: elternWerte(v); break;
    case app::Screen::ElternInfo: elternInfo(v); break;
    case app::Screen::ElternWlan: elternWlan(v); break;
    case app::Screen::ElternReset: elternReset(v); break;
    case app::Screen::ElternZeit: elternZeit(v); break;
    case app::Screen::Schriftprobe: schriftprobe(v, now); break;
    case app::Screen::Lesen: lesen(v); break;
    case app::Screen::Wunsch: wunschSeite(v, now); break;
    case app::Screen::Spruch: spruchSeite(v); break;
    case app::Screen::Buch: buchMenue(v); break;
    case app::Screen::BuchListe: buchListe(v); break;
    case app::Screen::Forscherbuch: forscherbuch(v); break;
    case app::Screen::LeseFrage: leseFrage(v); break;
    case app::Screen::Merksatz: merksatzSeite(v); break;
    case app::Screen::Schatz: schatzSeite(now); break;
    case app::Screen::Mehr: mehrMenue(v); break;
    case app::Screen::Laden: ladenSeite(v); break;
  }
  u8g2.sendBuffer();
}

}  // namespace display
