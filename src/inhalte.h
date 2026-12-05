#pragma once
// Lese-Inhalte (Spieldesign Abschnitt 7): Abenteuer → Kapitel → Seiten.
// Die Daten selbst stehen in src/inhalte_daten.h – ERZEUGT von tools/make_content.py
// aus den Markdown-Dateien in content/ (läuft automatisch vor jedem `pio run`).

#include <stddef.h>
#include <stdint.h>

#include "figur.h"
#include "sprites.h"

namespace inhalte {

constexpr uint16_t ENDE = 0xFFFF;  // Seite hat keinen Nachfolger → Kapitel zu Ende

struct Wahl {
  const char* text;  // max. 16 Zeichen
  uint16_t ziel;     // Index der Zielseite im Kapitel
};

struct Seite {
  const char* text;              // kann {name} und {kind} enthalten
  const sprites::Sprite* bild;   // 24×24 oder nullptr
  uint16_t weiter;               // nächste Seite (Index) oder ENDE; bei Wahl unbenutzt
  uint8_t wahlAnzahl;            // 0 oder 2 (A, C)
  Wahl wahl[2];                  // [0] = A, [1] = C
};

struct Frage {
  const char* text;
  const sprites::Sprite* bilder[3];
  uint8_t richtig;  // Index des richtigen Bildes
};

struct Kapitel {
  const char* titel;
  const Seite* seiten;
  uint16_t anzahl;
  Frage frage;
  const char* merksatz;
};

struct Abenteuer {
  const char* titel;
  const Kapitel* kapitel;
  uint8_t anzahl;
  bool test;  // aus content/test/: nur über das Eltern-Menü erreichbar
  const char* schatz;  // „**Schatz am Ende:** …“ aus der Datei, z. B. „Forscherhut“
};

// Wünsche in Sprechblasen (Spieldesign 7.1). Die Gruppe sagt, was beim richtigen Bild passiert.
enum class Beduerfnis : uint8_t { Hunger, Laune, Snack, Muede, Schmutzig, Krank };

struct Wunsch {
  const char* text;
  Beduerfnis beduerfnis;
  const sprites::Sprite* bilder[3];
  uint8_t richtig;
};

// „Was passt?“ (Spieldesign 7.3): Wort oder Satz + richtiges Bild. Die falschen Bilder
// sucht das Spiel selbst aus (falsch[] = nullptr), außer sie sind fest vorgegeben.
struct Wort {
  const char* text;
  const sprites::Sprite* bild;
  const sprites::Sprite* falsch[2];
  uint8_t stufe;  // 1 = Wörter, 2 = kurze Sätze, …
};

uint8_t abenteuerAnzahl();
uint8_t echteAbenteuer();  // ohne Test-Abenteuer (die stehen im Array hinten)
const Abenteuer& abenteuer(uint8_t i);

uint8_t wunschAnzahl();
const Wunsch& wunsch(uint8_t i);
uint8_t satzAnzahl();
const char* satz(uint8_t i);
uint8_t wortAnzahl();
const Wort& wort(uint8_t i);
uint8_t wortMaxStufe();  // höchste Stufe in content/woerter.md (0 = keine Wörter)

// Name des Tierchens für {name} (Spieldesign 11), kommt aus der Figur (figuren/<id>/figur.h)
constexpr const char* NAME = figur::NAME;

// Name des Kindes für {kind}, aus include/persoenlich.h (KIND_NAME, Vorlage
// persoenlich.beispiel.h). Leer, wenn die Datei fehlt.
const char* kind();

// Kopiert text nach puffer und ersetzt {name} und {kind}. Ohne Kindernamen fällt {kind} weg,
// samt Komma/Leerzeichen davor („Ich mag dich, {kind}!“ → „Ich mag dich!“). Gibt puffer zurück.
const char* mitName(const char* text, char* puffer, size_t groesse);

// true, wenn der Text ohne Kindernamen keinen Sinn ergibt (beginnt mit {kind}, z. B.
// „{kind} geht zur Schule.“) – solche Texte lässt das Spiel dann aus.
bool brauchtKind(const char* text);

}  // namespace inhalte
