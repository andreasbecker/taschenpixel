#pragma once
// Spielzustand von der Figur: Werte (Herzen), Alter, Schlaf, Häufchen, krank.
// Reine Spiellogik – kein Display, keine Tasten, kein Sound.
// Regeln und Zahlen: docs/spieldesign.md, Zahlenwerte in balance.h.
//
// Noch nicht umgesetzt (kommt später): Jungkuh/Kuh-Varianten, Laden.

#include <stddef.h>
#include <stdint.h>

#include "zeitplan.h"

namespace game {

// Entwicklungsstufen (Spieldesign 5)
enum class Stufe : uint8_t { Ei, Baby, Kind, Jung, Erwachsen, Count };  // Namen je Figur: figur::STUFEN
const char* stufeName(Stufe st);

// Die erwachsene Kuh wird je nach Pflegepunkten eine dieser Varianten (keine ist eine Strafe)
enum class Variante : uint8_t { Keine, Sport, Kuschel, Vielfrass, Forscher, Count };
const char* variantenName(Variante v);

// Alles, was gespeichert werden muss, steckt in dieser Struktur.
struct State {
  uint8_t hunger;       // Herzen 0–4 (4 = satt)
  uint8_t laune;        // Herzen 0–4
  uint8_t energie;      // Herzen 0–4
  uint8_t sauberkeit;   // Herzen 0–4
  bool schlaeft;        // Licht aus
  uint32_t alterSekunden;

  // Interne Zähler (Minuten seit dem letzten Herz-Wechsel)
  uint16_t hungerMin;
  uint16_t launeMin;
  uint16_t energieMin;
  uint16_t sekundenRest;     // noch nicht verrechnete Sekunden (< 60)
  uint32_t letztesKuscheln;  // Alter in Minuten beim letzten wirksamen Kuscheln
  uint32_t letzterRuf;       // Alter in Minuten beim letzten Ruf

  // Pflege (Schritt 9)
  uint8_t haeufchen;           // liegen gerade herum (0–HAEUFCHEN_MAX)
  uint16_t haeufchenInMin;     // Countdown bis zum nächsten Häufchen, 0 = keins unterwegs
  uint16_t haeufchenLiegenMin; // so lange liegen schon ≥ KRANK_AB_HAEUFCHEN Häufchen
  uint8_t snacks;              // Snacks „im Bauch“ (baut sich langsam ab)
  uint16_t snackMin;
  uint8_t gewicht;             // kg
  uint16_t gewichtMin;
  bool krank;
  uint8_t medizinNoetig;       // so viele Gaben fehlen noch bis gesund
  bool rufOffen;               // Ruf wurde noch nicht beantwortet
  bool rufStrafeVerbraucht;    // unbeantwortete Rufe haben schon 1 Herz Laune gekostet

  // Entwicklung (Schritt 11)
  uint8_t stufe;               // Stufe
  bool neueStufe;              // Stufe gewechselt, Animation noch nicht gezeigt
  // Pflegepunkte: entscheiden später (V2), welche Variante die Figur wird
  uint16_t pflegepunkte;       // gute Pflege insgesamt
  uint16_t punkteKuscheln;     // → „Kuschelkuh“
  uint16_t punkteSnacks;       // → „Vielfraß-Kuh“
  uint16_t punkteSpiele;       // → „Sportkuh“ (kommt mit den Minispielen)
  uint16_t punkteLesen;        // → „Forscherkuh“ (kommt mit dem Lesen)

  // Tägliches Ritual (Schritt 12, Muhli: Melken). Tage = zeitplan::tagNummer, 0 = noch nie.
  uint16_t produkte;           // gesammelter Ertrag (Muhli: Hafermilch-Flaschen)
  uint16_t ritualTag;          // zuletzt erledigt
  uint16_t vergessenTag;       // an diesem Tag gab es schon „vergessen“ (Laune −1)
  uint16_t gebimmeltTag;       // an diesem Tag hat die Figur schon gerufen (Ritual fällig)
  uint8_t ritualSerie;         // Tage hintereinander erledigt
  bool belohnung;              // nach 7 Tagen Serie (Muhli: Kuhglocke), bimmelt bei jedem Ruf

  // Minispiele und Sterne (Schritt 13)
  uint16_t sterne;             // Währung (Laden kommt in V2)
  uint16_t rekord[8];          // Highscore je Spiel (Index = Spiel), Platz für spätere Spiele

  // „Was passt?“ (Schritt 17)
  uint8_t lesestufe;           // 1 = Wörter, 2 = kurze Sätze
  uint8_t guteRunden;          // Runden mit ≥ WP_AUFSTIEG_AB richtig auf dieser Stufe

  // Lese-Abenteuer (Schritt 18)
  uint8_t abenteuerNr;         // aktuelles Abenteuer (Index, nur echte Abenteuer)
  uint8_t kapitelGelesen;      // im aktuellen Abenteuer fertig gelesene Kapitel (mit Frage)
  uint8_t kapitelFrei;         // im aktuellen Abenteuer freigeschaltete Kapitel
  uint8_t schaetze;            // Bit n = Schatz von Abenteuer n gefunden (0 = Forscherhut)
  uint16_t freiTag;            // Tag der letzten Freischaltung (zeitplan::tagNummer)
  uint16_t wahlGemacht;        // Bit k = in Kapitel k+1 wurde entschieden
  uint16_t wahlC;              // Bit k = dabei C gewählt (sonst A)

  // Laden (Schritt 22)
  uint8_t vorrat[3];           // gekaufte Leckereien (Index = Leckerei)
  uint8_t hintergruende;       // Bit n = Hintergrund n gekauft (Bit 0 „keiner“ immer da)
  uint8_t hintergrund;         // aktueller Hintergrund (Hintergrund)

  // Entwicklung V2 (Schritt 23)
  uint8_t variante;            // Variante der Kuh (Variante), Keine bis zur Stufe Kuh

  // Rechen-Hüpfer (Schritt 24)
  uint8_t rechenstufe;         // 1 = Plus bis 10, 2 = Plus bis 20, 3 = Plus und Minus bis 20

  // Lolly und Energie (Schritt 28)
  uint8_t lollies;             // Lollies im Vorrat (vorrat[] hat nur 3 Plätze)
  uint8_t spieleOhneEnergie;   // Spiele seit dem letzten Energie-Abzug (SPIELE_PRO_ENERGIE)
};

// Minispiele in der Spielhalle (Reihenfolge = Liste). Index in State::rekord.
enum class Spiel : uint8_t {
  LinksRechts, WasPasst, Huepfer, MelodieMemory, Obstregen, RechenHuepfer, SchnellDruecker,
  FlatterVogel, Count  // höchstens 8 (State::rekord[8])
};
static_assert(static_cast<uint8_t>(Spiel::Count) <= 8, "State::rekord hat nur 8 Plätze");
const char* spielName(Spiel sp);

// Neue Felder immer HINTEN anhängen: Dann kann storage einen Spielstand der
// Vorgänger-Version übernehmen (die alten Bytes vorne, neue Felder mit Startwerten).
// Zum Hochzählen: STATE_VORHER_* = Werte der bisherigen Version eintragen.

// Bei jeder Änderung an State hochzählen – alte Spielstände werden dann verworfen.
constexpr uint8_t STATE_VERSION = 11;
constexpr uint8_t STATE_VORHER_VERSION = 10;    // Spielstand vor dem Lolly
constexpr size_t STATE_VORHER_GROESSE = 108;     // sizeof(State) in Version 10
constexpr size_t STATE_VORHER_DATEN = offsetof(State, lollies);  // = 105
static_assert(offsetof(State, lollies) == 105, "Version-10-Felder haben sich verschoben");

enum class Mood : uint8_t {
  Ei,  // noch nicht geschlüpft (Muhli: Heuballen)
  Froehlich,  // alle Werte ≥ 2
  Normal,     // irgendein Wert auf 1
  Hungrig,    // Hunger auf 0
  Traurig,    // Laune auf 0
  Muede,      // Energie auf 0
  Schmutzig,  // Sauberkeit auf 0
  Krank,      // Thermometer
  Schlaeft,
  Kindergarten,  // Schulzeit: die Figur ist nicht da, man sieht das Schulhaus
};

void reset();                 // neues Spiel
void restore(const State& s); // gespeicherten Stand übernehmen
const State& state();

// Lässt Zeit vergehen. Gibt zurück, wie viele volle Minuten verrechnet wurden.
// ruhe = Ruhezeit, die in dieser Zeit gilt: Dann sinken keine Werte (im Schlaf lädt
// nur die Energie) und die Figur ruft nicht. Die Übergänge (einschlafen/aufwachen)
// steuert der Aufrufer (app), weil er die Uhr kennt.
uint32_t advance(uint32_t seconds, zeitplan::Ruhe ruhe = zeitplan::Ruhe::Keine);
zeitplan::Ruhe ruhe();  // die zuletzt bei advance() übergebene Ruhezeit

void einschlafen();  // Schlafenszeit beginnt (wie Licht aus)
void aufwachen();    // Schlafenszeit vorbei / Schule beginnt
// Die Figur hat außerhalb der Ruhezeiten im Schlaf die volle Energie erreicht (seit dem letzten
// Aufruf). Nicht gespeichert; app weckt sie dann (nur mit gestellter Uhr).
bool ausgeschlafen();

enum class Result : uint8_t {
  Ok,
  Satt,          // Mahlzeit, aber Hunger schon voll
  Schlaeft,      // geht im Schlaf nicht
  KeineWirkung,  // Kuscheln zu kurz hintereinander, Putzen ohne Dreck, Medizin ohne krank
  Geheilt,       // Medizin hat gewirkt, die Figur ist wieder gesund
  Krank,         // Snack war einer zu viel → jetzt krank
  Belohnung,     // Ritual: 7-Tage-Serie geschafft, Belohnung (Muhli: Kuhglocke) gewonnen
  Muede,         // Spielen: Energie 0 → „Müde!“
  ZuTeuer,       // Laden: nicht genug Sterne
  Voll,          // Laden: Vorrat voll (LECKEREI_MAX)
};
Result mahlzeit();
Result snack();
Result kuscheln();
Result putzen();
Result medizin();
void lichtUmschalten();

// Tägliches Ritual, Muhli: Melken (heute = zeitplan::tagNummer des heutigen Datums)
bool ritualMoeglich();                 // ab Stufe Kind, wach, keine Ruhezeit
bool ritualErledigt(uint16_t heute);
Result ritual(uint16_t heute);         // Ok, Belohnung (neu gewonnen) oder KeineWirkung
void ritualVergessen(uint16_t heute);  // Zeit vorbei, nicht erledigt: einmal Laune −1
bool bimmelnFaellig(uint16_t heute);   // Ritual fällig, heute noch nicht gebimmelt
void bimmelnMerken(uint16_t heute);

// Wünsche (Lesen, Spieldesign 7.1)
void freude();        // Laune +1 (Wunsch „laune“ erfüllt)
void wunschBonus();   // richtiges Bild gewählt: +1 Bonus-Stern, zählt fürs Lesen

// Minispiele
Result spielenMoeglich();  // Ok, Schlaeft, Muede (Energie 0) oder KeineWirkung (Heuballen)
struct SpielErgebnis {
  uint16_t sterne;  // neu verdient
  bool rekord;      // neuer Highscore
};
// Spiel ist vorbei: Sterne (punkte × sternePro, mind. SPIEL_MIN_STERNE), Laune +,
// Energie −, etwas schlanker, Highscore.
// teiler: z. B. Hüpfer 1 Stern pro 25 m → sternePro 1, teiler 25.
SpielErgebnis spielBeenden(Spiel spiel, uint16_t punkte, uint8_t sternePro, uint16_t teiler = 1);
// Für Spiele, bei denen weniger besser ist (Schnell-Drücker): Rekord = kleinste Zeit in ms.
// bestzeitMs 0 = keine gültige Zeit (kein Rekord). Sterne werden direkt übergeben.
SpielErgebnis spielBeendenBestzeit(Spiel spiel, uint16_t sterne, uint16_t bestzeitMs);

// „Was passt?“: Lesestufe (1 … maxStufe). Nach einer Runde: zählt gute Runden und steigt
// nach WP_AUFSTIEG_RUNDEN guten Runden auf (nur bis maxStufe). Gibt true bei Aufstieg zurück.
uint8_t lesestufe();
void lesestufeSetzen(uint8_t stufe);   // Eltern-Menü; gute Runden zählen neu
bool wasPasstRunde(uint8_t richtige, uint8_t maxStufe);

// Lese-Abenteuer (Spieldesign 7.2). kapitelAnzahl = Kapitel des aktuellen Abenteuers.
// Einmal pro Tag (heute = tagNummer) ein neues Kapitel, höchstens LESEN_MAX_WARTEND ungelesen.
// Gibt true zurück, wenn gerade eins freigeschaltet wurde.
bool kapitelFreischalten(uint16_t heute, uint8_t kapitelAnzahl);
uint8_t kapitelWartend();  // freigeschaltet, aber noch nicht gelesen
struct KapitelErgebnis {
  uint8_t sterne;  // LESEN_STERNE_RICHTIG oder LESEN_STERNE_NACHGELESEN
  bool schatz;     // das war das letzte Kapitel: Schatz gefunden, nächstes Abenteuer
};
// Frage richtig beantwortet. ersterVersuch = ohne Fehler. Zählt das Kapitel als gelesen.
KapitelErgebnis kapitelGeschafft(bool ersterVersuch, uint8_t kapitelAnzahl);
void wahlMerken(uint8_t kapitel, bool c);  // Entscheidung in Kapitel (Index) speichern
bool forscherhut();

// Laden (Spieldesign 9). Leckereien kommen in den Vorrat, gegessen wird im Essen-Menü.
enum class Leckerei : uint8_t { Moehre, Apfel, Kuchen, Lolly, Count };
enum class Hintergrund : uint8_t { Keiner, Wiese, Weltraum, Unterwasser, Count };
// Die Leckereien stehen vorne, in derselben Reihenfolge wie Leckerei.
enum class Ware : uint8_t {
  Moehre, Apfel, Kuchen, Lolly, Stand, Wiese, Weltraum, Unterwasser, Count
};
uint16_t preis(Ware w);    // Sterne (Stand: so viele gibt es pro Ertrag, Muhli: pro Flasche)
// Ok, ZuTeuer, Voll; Milchstand: Ok oder KeineWirkung (keine Flasche).
// Ein Hintergrund, den es schon gibt, wird nur ausgewählt (kostet nichts).
Result kaufen(Ware w);
bool hintergrundGekauft(Hintergrund h);
void hintergrundWechseln();  // nächster gekaufter Hintergrund (inkl. „keiner“)
uint8_t vorrat(Leckerei l);  // so viele liegen im Vorrat
// Ok, Krank (Kuchen/Lolly war einer zu viel), Schlaeft, KeineWirkung (keine im Vorrat / Heuballen)
// Lolly: Energie +1, zählt aber wie zwei Snacks (zwei kurz hintereinander → Bauchweh).
Result leckereiEssen(Leckerei l);

// Rechen-Hüpfer: Rechenstufe (Eltern-Menü) und Aufgaben. zufall(n) liefert 0 … n−1.
// 1 Plus bis 10 · 2 Plus bis 20 · 3 Plus/Minus bis 20 · 4 Plus/Minus bis 100 (meist mit
// Zehnerübergang) · 5 Einmaleins · 6 Gemischt bis 100 (Plus, Minus, Mal)
constexpr uint8_t RECHENSTUFEN = 6;
uint8_t rechenstufe();
void rechenstufeSetzen(uint8_t stufe);  // 1 … RECHENSTUFEN
const char* rechenstufeName(uint8_t stufe);  // kurz, passt in eine Zeile
enum class Rechenart : uint8_t { Plus, Minus, Mal };
struct Aufgabe {
  uint8_t a, b;
  Rechenart art;
  uint8_t antworten[3];  // drei verschiedene Zahlen, eine davon richtig
  uint8_t richtig;       // Index in antworten
};
uint8_t ergebnis(const Aufgabe& g);
Aufgabe aufgabeStellen(uint8_t stufe, uint32_t (*zufall)(uint32_t n));

// Entwicklung
Variante variante();
Variante varianteBerechnen();  // aus den Pflegepunkten (wird beim Wechsel zur Kuh festgelegt)
Stufe stufe();
bool schluepfBereit();   // Heuballen hat lange genug gewackelt
void schluepfen();       // Heuballen → Baby-Kälbchen (app ruft das, wenn das Display an ist)
void entwicklungGezeigt();  // Animation zur neuen Stufe wurde gezeigt (neueStufe = false)

// Eltern-Menü „Werte setzen“ (zum Testen). Stufe: 0 Heuballen, 1 Baby, 2 Kälbchen.
enum class Wert : uint8_t { Hunger, Laune, Energie, Sauberkeit, Stufe, Count };
uint8_t wert(Wert w);
void wertSetzen(Wert w, uint8_t herzen);  // 0–wertMax(w), Zähler für diesen Wert neu
uint8_t wertMax(Wert w);

Mood mood();
bool brauchtHilfe();  // hungrig, traurig, müde, schmutzig oder krank → Grund für einen Ruf
bool rufFaellig();    // braucht Hilfe und der letzte Ruf ist lange genug her
void rufMerken();     // Ruf ist erklungen
void rufBeantwortet();  // das Kind hat reagiert (Taste gedrückt)
uint32_t alterTage();

}  // namespace game
