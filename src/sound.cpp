#include "sound.h"

#include <Arduino.h>

#include "pins.h"

namespace sound {
namespace {

// Jeder Ton klingt nur 90 % seiner Dauer, danach kurze Stille –
// so sind gleiche Töne hintereinander als einzelne Töne hörbar.
constexpr uint8_t TONE_PERCENT = 90;

Note single;                   // Speicher für beep()
const Note* notes = nullptr;
uint8_t count = 0;
uint8_t index = 0;
uint32_t noteStartedAt = 0;
bool toneOn = false;
bool muted = false;

void silence() {
  ledcWriteTone(pins::BUZZER, 0);
  toneOn = false;
}

void startNote() {
  const Note& n = notes[index];
  noteStartedAt = millis();
  if (n.freq == 0 || muted) {
    silence();
  } else {
    ledcWriteTone(pins::BUZZER, n.freq);  // Rechteck mit 50 % Tastgrad
    toneOn = true;
  }
}

}  // namespace

void begin() {
  ledcAttach(pins::BUZZER, 2000, 10);  // Pin, Startfrequenz, 10 Bit Auflösung
  silence();
}

void update() {
  if (notes == nullptr) return;
  const uint32_t elapsed = millis() - noteStartedAt;
  const Note& n = notes[index];

  if (toneOn && elapsed >= static_cast<uint32_t>(n.ms) * TONE_PERCENT / 100) silence();

  if (elapsed >= n.ms) {
    index++;
    if (index >= count) {
      stop();
    } else {
      startNote();
    }
  }
}

void play(const Melody& melody) {
  if (melody.count == 0) return;
  notes = melody.notes;
  count = melody.count;
  index = 0;
  startNote();
}

void beep(uint16_t freq, uint16_t ms) {
  single = {freq, ms};
  play({&single, 1});
}

void stop() {
  silence();
  notes = nullptr;
  count = 0;
  index = 0;
}

bool isPlaying() { return notes != nullptr; }

void setMuted(bool m) {
  muted = m;
  if (muted) silence();
}

bool isMuted() { return muted; }

}  // namespace sound
