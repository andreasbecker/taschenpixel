#pragma once
// Alle Melodien an einem Ort – hier könnt ihr eigene Melodien ergänzen.
// Eine Note ist {Frequenz in Hz, Dauer in ms}; Frequenz 0 = Pause.
// Piezo-Buzzer sind zwischen ca. 1000 und 4000 Hz am lautesten,
// deshalb liegen die Melodien in der 6. Oktave.

#include "sound.h"

namespace melodies {

// Notenfrequenzen (gerundet)
constexpr uint16_t C6 = 1047, D6 = 1175, E6 = 1319, F6 = 1397, G6 = 1568, A6 = 1760,
                   B6 = 1976, C7 = 2093;
constexpr uint16_t PAUSE = 0;

// Notenlängen bei ca. 120 Schlägen pro Minute
constexpr uint16_t VIERTEL = 300, HALBE = 600, ACHTEL = 150;

// „Alle meine Entchen“ (Volkslied, gemeinfrei) – erste Zeilen
inline constexpr sound::Note ENTCHEN_NOTES[] = {
    {C6, VIERTEL}, {D6, VIERTEL}, {E6, VIERTEL}, {F6, VIERTEL}, {G6, HALBE}, {G6, HALBE},
    {A6, VIERTEL}, {A6, VIERTEL}, {A6, VIERTEL}, {A6, VIERTEL}, {G6, HALBE}, {PAUSE, HALBE},
    {A6, VIERTEL}, {A6, VIERTEL}, {A6, VIERTEL}, {A6, VIERTEL}, {G6, HALBE}, {PAUSE, HALBE},
    {F6, VIERTEL}, {F6, VIERTEL}, {F6, VIERTEL}, {F6, VIERTEL}, {E6, HALBE}, {E6, HALBE},
    {D6, VIERTEL}, {D6, VIERTEL}, {D6, VIERTEL}, {D6, VIERTEL}, {C6, HALBE},
};

// Kurzer fröhlicher Jingle (aufsteigend)
inline constexpr sound::Note JUBEL_NOTES[] = {
    {C6, ACHTEL}, {E6, ACHTEL}, {G6, ACHTEL}, {C7, VIERTEL},
};

// Kurzer trauriger Jingle (absteigend)
inline constexpr sound::Note TRAURIG_NOTES[] = {
    {G6, VIERTEL}, {F6, VIERTEL}, {E6, VIERTEL}, {C6, HALBE},
};

// Kurzer Bestätigungs-Piep für Tastendrücke. Beim Piezo im Prototyp klang 2500 Hz / 60 ms
// deutlich leiser als die Melodien – C7 liegt näher an deren Bereich, und etwas
// länger wird vom Ohr als lauter wahrgenommen.
constexpr uint16_t PIEP_FREQ = C7;
constexpr uint16_t PIEP_MS = 100;

// „Mampf mampf“ beim Essen
inline constexpr sound::Note ESSEN_NOTES[] = {
    {E6, ACHTEL}, {PAUSE, ACHTEL}, {E6, ACHTEL}, {PAUSE, ACHTEL}, {G6, ACHTEL}, {C7, VIERTEL},
};

// Gute Nacht (Licht aus), leise absteigend
inline constexpr sound::Note SCHLAF_NOTES[] = {
    {G6, VIERTEL}, {E6, VIERTEL}, {D6, VIERTEL}, {C6, HALBE},
};

// Kopfschütteln / geht gerade nicht
inline constexpr sound::Note NEIN_NOTES[] = {
    {E6, ACHTEL}, {PAUSE, 60}, {C6, VIERTEL},
};

// Ruf: die Figur braucht etwas
inline constexpr sound::Note RUF_NOTES[] = {
    {G6, ACHTEL}, {PAUSE, 80}, {G6, ACHTEL}, {PAUSE, 80}, {C7, VIERTEL},
};

// Putzen: schnelles „Wisch“ nach oben
inline constexpr sound::Note PUTZEN_NOTES[] = {
    {C6, 50}, {D6, 50}, {E6, 50}, {F6, 50}, {G6, 50}, {A6, 50}, {B6, 50}, {C7, ACHTEL},
};

// Schlüpfen: „Muh!“ (tief, lang) und dann ein kleiner Jubel
inline constexpr sound::Note SCHLUEPFEN_NOTES[] = {
    {G6, ACHTEL}, {E6, ACHTEL}, {C6, HALBE}, {PAUSE, 250},
    {C6, ACHTEL}, {E6, ACHTEL}, {G6, ACHTEL}, {C7, HALBE},
};

// Entwicklung: Glitzer-Arpeggio, zweimal hoch
inline constexpr sound::Note ENTWICKLUNG_NOTES[] = {
    {C6, 90}, {E6, 90}, {G6, 90}, {C7, 90}, {PAUSE, 120},
    {D6, 90}, {F6, 90}, {A6, 90}, {C7, 90}, {PAUSE, 120},
    {G6, ACHTEL}, {C7, HALBE},
};

// Kuhglocke: „bim-bam“ (wenn der Eimer da ist und bei jedem Ruf, sobald die Figur sie hat)
inline constexpr sound::Note GLOCKE_NOTES[] = {
    {C7, 90}, {PAUSE, 50}, {A6, 90}, {PAUSE, 50}, {C7, 90}, {PAUSE, 50}, {A6, 160},
};

// „Plitsch“ beim Melken (ein kurzer Ton, abwechselnd hoch/tief je Hand)
constexpr uint16_t PLITSCH_A = E6, PLITSCH_C = G6;
constexpr uint16_t PLITSCH_MS = 60;

// Neuer Rekord in einem Minispiel
inline constexpr sound::Note FANFARE_NOTES[] = {
    {G6, ACHTEL}, {G6, ACHTEL}, {G6, ACHTEL}, {C7, HALBE}, {PAUSE, ACHTEL},
    {A6, ACHTEL}, {B6, ACHTEL}, {C7, HALBE},
};

// Spiel vorbei, aber nicht so gut gelaufen: freundlich, nicht traurig
inline constexpr sound::Note NAJA_NOTES[] = {
    {E6, ACHTEL}, {G6, ACHTEL}, {E6, VIERTEL},
};

// Treffer / daneben in einer Spielrunde (kurz)
// Melodie-Memory: Ton je Taste A, B, C (Dreiklang, alle im lauten Bereich des Piezos)
constexpr uint16_t MEMORY_FREQ[3] = {C6, E6, G6};
constexpr uint16_t TREFFER_FREQ = C7, TREFFER_MS = 150;

#define MELODY(notes) sound::Melody{notes, sizeof(notes) / sizeof(notes[0])}
inline constexpr sound::Melody ENTCHEN = MELODY(ENTCHEN_NOTES);
inline constexpr sound::Melody JUBEL = MELODY(JUBEL_NOTES);
inline constexpr sound::Melody TRAURIG = MELODY(TRAURIG_NOTES);
inline constexpr sound::Melody ESSEN = MELODY(ESSEN_NOTES);
inline constexpr sound::Melody SCHLAF = MELODY(SCHLAF_NOTES);
inline constexpr sound::Melody NEIN = MELODY(NEIN_NOTES);
inline constexpr sound::Melody RUF = MELODY(RUF_NOTES);
inline constexpr sound::Melody PUTZEN = MELODY(PUTZEN_NOTES);
inline constexpr sound::Melody SCHLUEPFEN = MELODY(SCHLUEPFEN_NOTES);
inline constexpr sound::Melody ENTWICKLUNG = MELODY(ENTWICKLUNG_NOTES);
inline constexpr sound::Melody GLOCKE = MELODY(GLOCKE_NOTES);
inline constexpr sound::Melody FANFARE = MELODY(FANFARE_NOTES);
inline constexpr sound::Melody NAJA = MELODY(NAJA_NOTES);
#undef MELODY

}  // namespace melodies
