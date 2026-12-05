#pragma once
// Sound: spielt Töne und Melodien auf dem passiven Buzzer, ohne das Programm
// anzuhalten (nicht-blockierend). Melodien stehen in melodies.h.
//
// Benutzung:
//   sound::begin();                        // einmal in setup()
//   sound::update();                       // in jedem loop()-Durchlauf
//   sound::play(melodies::ENTCHEN);        // Melodie starten
//   sound::beep(2000, 40);                 // kurzer Klick/Piep

#include <stdint.h>

namespace sound {

struct Note {
  uint16_t freq;  // Hz, 0 = Pause
  uint16_t ms;    // Dauer
};

struct Melody {
  const Note* notes;
  uint8_t count;
};

void begin();
void update();
void play(const Melody& melody);  // ersetzt eine laufende Melodie
void beep(uint16_t freq, uint16_t ms);
void stop();
bool isPlaying();
void setMuted(bool muted);
bool isMuted();

}  // namespace sound
