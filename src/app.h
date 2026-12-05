#pragma once
// Steuerung: verbindet Tasten, Spielzustand, Sound und was angezeigt wird.
// Hier steht die Bedienung aus docs/spieldesign.md, Abschnitt 3 und 6.
//
// Das Display liest nur den View – es entscheidet nichts selbst.

#include <stdint.h>

#include "power.h"

namespace app {

enum class Screen : uint8_t {
  Main,    // Statusleiste, die Figur, Menüleiste
  Status,  // Status-Seiten
  Bald,    // Platzhalter für Funktionen, die noch nicht gebaut sind
  Essen,   // Untermenü: Mahlzeit oder Snack
  Ritual,  // tägliches Ritual (Muhli: Melken): A und C abwechselnd
  Spielhalle,  // Liste der Minispiele
  SpielLR,     // „Links oder Rechts?“ (Zustand in spiel_lr)
  SpielWP,     // „Was passt?“ (Zustand in spiel_wp)
  SpielHU,     // „Hüpfer“ (Zustand in spiel_hu)
  SpielMM,     // „Melodie-Memory“ (Zustand in spiel_mm)
  SpielOR,     // „Obstregen“ (Zustand in spiel_or)
  SpielRH,     // „Rechen-Hüpfer“ (Zustand in spiel_rh)
  SpielSD,     // „Schnell-Drücker“ (Zustand in spiel_sd)
  SpielFV,     // „Flatter-Vogel“ (Zustand in spiel_fv)
  // Eltern-Menü (A + C 3 s halten, Spieldesign Abschnitt 10)
  Eltern,      // Liste der Eltern-Funktionen
  ElternWerte,   // Herzen direkt setzen
  ElternInfo,    // Firmware, Akku, USB, Alter
  ElternWlan,    // „WLAN an“: Webseite läuft, zeigt Adresse (Schritt 30)
  ElternReset,   // „Neues Spiel? B 3 s halten“
  ElternZeit,    // Uhr stellen oder Schlafens-/Schulzeit einstellen (View::zeit)
  Schriftprobe,  // Lese-Schriften vergleichen (Spieldesign 7: das Kind sucht mit aus)
  Lesen,         // Lese-Bildschirm (View::lesen)
  Wunsch,        // Sprechblase geöffnet: Wunsch lesen, passendes Bild wählen (A/B/C)
  Spruch,        // kleiner Satz von der Figur ohne Aufgabe
  Buch,          // Buch-Menü: Kapitel lesen, nochmal lesen, Forscherbuch
  BuchListe,     // gelesene Kapitel zum Nochmal-Lesen (View::buchListe)
  Forscherbuch,  // Merksätze der gelesenen Kapitel (View::buchListe)
  LeseFrage,     // Verständnisfrage am Kapitelende (View::lesen)
  Merksatz,      // Frage richtig: Sterne + Merksatz fürs Forscherbuch
  Schatz,        // letztes Kapitel geschafft: Schatz gefunden
  Mehr,          // Menü „Mehr“: Laden, Hintergrund, Ton
  Laden,         // Leckereien, Stand (Muhli: Milchstand), Hintergründe (View::ladenItem)
};

// Einträge im Menü „Mehr“
enum class MehrItem : uint8_t { Laden, Hintergrund, Ton, Count };
constexpr uint8_t MEHR_COUNT = static_cast<uint8_t>(MehrItem::Count);

// Einträge im Buch-Menü
enum class BuchItem : uint8_t { Lesen, Nochmal, Forscherbuch, Count };
constexpr uint8_t BUCH_COUNT = static_cast<uint8_t>(BuchItem::Count);

// Einträge im Eltern-Menü (Reihenfolge = Anzeige)
enum class ElternItem : uint8_t {
  Zeitraffer, Uhrzeit, Schlafenszeit, Schulzeit, Schule, Lesestufe, Rechenstufe, Werte, Info,
  Wlan, Schriftproben, Lesetest, NeuesSpiel, Count
};
constexpr uint8_t ELTERN_COUNT = static_cast<uint8_t>(ElternItem::Count);

// Reihenfolge = Reihenfolge der Symbole in der Menüleiste
enum class MenuItem : uint8_t {
  Essen, Geschichte, Spielhalle, Putzen, Medizin, Licht, Status, Mehr, Count
};
constexpr uint8_t MENU_COUNT = static_cast<uint8_t>(MenuItem::Count);
constexpr uint8_t STATUS_PAGES = 3;

// Einstell-Bildschirm für Uhrzeit und Ruhezeiten
enum class ZeitArt : uint8_t { Uhr, Schlafenszeit, Schulzeit };
struct ZeitEditor {
  ZeitArt art;
  uint8_t feld;      // ausgewähltes Feld; das letzte Feld ist „OK“
  int16_t wert[5];   // Uhr: Std, Min, Tag, Monat, Jahr · Ruhezeit: von Std, von Min, bis Std, bis Min
};
constexpr uint8_t zeitFelder(ZeitArt a) { return a == ZeitArt::Uhr ? 5 : 4; }  // ohne OK

// Wo im Lesen sind wir? (Inhalte: src/inhalte.h)
constexpr uint16_t LESEN_TITEL = 0xFFFE;  // Titelbild des Kapitels
constexpr uint16_t LESEN_ENDE = 0xFFFF;   // „Ende“-Bildschirm nach der letzten Seite
struct LeseStand {
  uint8_t abenteuer;
  uint8_t kapitel;
  uint16_t seite;  // Index, LESEN_TITEL oder LESEN_ENDE
  uint8_t teil;    // Bildschirm innerhalb der Seite (lange Texte gehen über 2+)
  bool mitFrage;   // echtes Abenteuer: am Ende Verständnisfrage (Test-Kapitel: nicht)
  bool nochmal;    // schon gelesenes Kapitel: keine Sterne, nichts Neues freischalten
  uint8_t reihe[3];     // Frage: welches Bild (0–2) an Position A/B/C steht
  uint8_t frageFalsch;  // Frage: Bit = Position schon falsch probiert
};

constexpr uint8_t KEIN_WUNSCH = 255;

// Kurze Einmal-Animationen; danach zeigt die Figur wieder ihre Stimmung
enum class Anim : uint8_t {
  Stimmung, Essen, Snack, Kuscheln, Kopfschuetteln, Putzen, Medizin,
  Schluepfen,   // Heuballen platzt, Baby-Kälbchen springt heraus
  Entwicklung,  // Glitzer, die Figur wird zur nächsten Stufe
  Ritual,       // nach dem Ritual: die Figur freut sich, Ertrag (Muhli: Flasche) daneben
};

// Auswahl im Essen-Untermenü
// Mahlzeit und Snack gibt es immer, Möhre/Apfel/Kuchen nur, wenn im Laden gekauft (Vorrat)
enum class Essen : uint8_t { Mahlzeit, Snack, Moehre, Apfel, Kuchen, Lolly, Count };
bool essenDa(Essen e);  // im Essen-Menü wählbar?

struct View {
  Screen screen;
  uint8_t menu;         // ausgewähltes Symbol (MenuItem)
  uint8_t statusPage;
  uint8_t essenWahl;    // Essen-Untermenü (Essen)
  uint8_t putzHaeufchen;  // so viele Häufchen wischt die Putz-Animation weg
  Anim anim;
  uint32_t animStart;   // millis() beim Start der aktuellen Animation
  bool displayOn;
  bool ruf;             // Die Figur ruft (♪ in der Statusleiste)
  bool stumm;
  uint8_t zeitraffer;   // 1, 10 oder 60
  uint8_t elternItem;     // Auswahl im Eltern-Menü (ElternItem)
  uint8_t werteItem;    // Auswahl bei „Werte setzen“ (game::Wert)
  uint8_t resetProzent; // Fortschritt beim Halten von B für „Neues Spiel“
  ZeitEditor zeit;      // für Screen::ElternZeit
  bool ritualFaellig;   // Ritual fällig (Muhli: Euter voll, Milcheimer auf dem Hauptbildschirm)
  uint8_t ritualDruecke;  // Melk-Spiel: so oft schon „plitsch“
  uint8_t ritualLetzte;   // zuletzt gedrückte Hand (0 = A, 2 = C, 255 = noch keine)
  uint32_t plitschZeit; // millis() des letzten „Plitsch“ (Tropfen-Animation)
  bool neueBelohnung;      // Ritual hat gerade die Belohnung gebracht (Muhli: Kuhglocke) (Anim::Ritual)
  uint8_t spielItem;    // Auswahl in der Spielhalle (game::Spiel)
  const char* hinweis;  // kurzer Text über der Figur (z. B. „Müde!“), nullptr = keiner
  uint32_t hinweisBis;  // millis()
  uint8_t schrift;      // Schriftprobe: welche Schrift (display kennt die Liste)
  uint8_t probe;        // Schriftprobe: welche Beispielseite
  uint32_t schriftSeit; // millis() beim Umschalten → Nummer kurz groß zeigen
  LeseStand lesen;
  uint8_t wunsch;          // aktueller Wunsch (inhalte::wunsch), KEIN_WUNSCH = keiner
  uint8_t wunschPos[3];    // welches Bild (0–2) an Position A/B/C steht
  uint8_t wunschFalsch;    // Bit = Position schon falsch probiert
  uint8_t spruch;          // inhalte::satz
  const char* spruchText;  // statt inhalte::satz (z. B. „neues Abenteuer“), sonst nullptr
  uint32_t spruchBis;      // millis()
  uint8_t buchItem;        // Auswahl im Buch-Menü (BuchItem)
  uint8_t buchListe;       // gelesenes Kapitel (Nummer über alle Abenteuer, app::gelesen)
  uint32_t frageHinweisBis;  // „Lies nochmal nach!“ bis millis(), 0 = keiner
  uint8_t kapitelSterne;   // Merksatz-Bildschirm: so viele Sterne gab es (0 = nochmal gelesen)
  bool kapitelSchatz;      // nach dem Merksatz kommt der Schatz
  bool neuesKapitel;       // ein Kapitel wartet (Buch in der Statusleiste)
  Essen essenArt;          // was in der Ess-Animation gezeigt wird
  uint8_t mehrItem;        // Auswahl im Menü „Mehr“ (MehrItem)
  uint8_t ladenItem;       // Auswahl im Laden (game::Ware)
  const char* ladenText;   // Rückmeldung im Laden („Gekauft!“), nullptr = keine
  uint32_t ladenTextBis;   // millis()
};

// Gelesene Kapitel über alle Abenteuer (für „Nochmal lesen“ und das Forscherbuch)
uint8_t gelesenAnzahl();
void gelesen(uint8_t i, uint8_t& abenteuer, uint8_t& kapitel);

// Wake bestimmt den Start: Timer → Display bleibt aus (unsichtbares Nachsehen),
// Taste → Display an, Kaltstart → Display an + Begrüßung.
void begin(power::Wake wake);
void update();
bool schlafBereit();  // Display aus, kein Ton, keine Taste gedrückt
void webOeffnen();    // Eltern-Menü „WLAN an“ direkt öffnen (nach einem OTA-Update)
const View& view();
const char* menuName(uint8_t item);
const char* elternName(uint8_t item);

constexpr uint8_t SCHRIFT_ANZAHL = 4;  // Kandidaten für die Lese-Schrift
constexpr uint8_t PROBE_ANZAHL = 3;    // Beispielseiten

}  // namespace app
