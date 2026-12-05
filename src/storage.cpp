#include "storage.h"

#include <Arduino.h>
#include <Preferences.h>
#include <string.h>

#include "figur.h"
#include "game_state.h"

namespace storage {
namespace {

constexpr const char* NAMESPACE = figur::ID;  // je Figur ein eigener Spielstand
constexpr const char* KEY_VERSION = "version";
constexpr const char* KEY_STATE = "state";
constexpr const char* KEY_PLAN_VERSION = "planver";
constexpr const char* KEY_PLAN = "plan";

game::State lastSaved{};
bool haveLastSaved = false;

}  // namespace

bool load() {
  Preferences prefs;
  // Nicht read-only öffnen: Sonst meldet NVS beim allerersten Start einen Fehler,
  // weil der Bereich noch nicht existiert. Gelesen wird trotzdem nur.
  if (!prefs.begin(NAMESPACE, /*readOnly=*/false)) return false;

  if (!prefs.isKey(KEY_STATE)) {  // noch nie gespeichert
    prefs.end();
    return false;
  }

  game::State s{};
  const uint8_t version = prefs.getUChar(KEY_VERSION, 0);
  const size_t len = prefs.getBytesLength(KEY_STATE);
  bool ok = version == game::STATE_VERSION && len == sizeof(s) &&
            prefs.getBytes(KEY_STATE, &s, sizeof(s)) == sizeof(s);
  bool uebernommen = false;

  // Spielstand der Vorgänger-Version übernehmen: alte Felder vorne, neue mit Startwerten
  if (!ok && version == game::STATE_VORHER_VERSION && len == game::STATE_VORHER_GROESSE) {
    uint8_t alt[game::STATE_VORHER_GROESSE];
    if (prefs.getBytes(KEY_STATE, alt, sizeof(alt)) == sizeof(alt)) {
      game::reset();
      s = game::state();  // Startwerte für die neuen Felder
      memcpy(&s, alt, game::STATE_VORHER_DATEN);
      ok = uebernommen = true;
      Serial.printf("Spielstand von Version %u übernommen\n", version);
    }
  }
  prefs.end();

  if (!ok) {
    Serial.printf("Spielstand passt nicht (Version %u, %u Bytes) – neues Spiel\n", version,
                  static_cast<unsigned>(len));
    return false;
  }
  game::restore(s);
  lastSaved = s;
  haveLastSaved = !uebernommen;  // übernommen → beim nächsten save() im neuen Format schreiben
  return true;
}

void save() {
  const game::State& s = game::state();
  if (haveLastSaved && memcmp(&s, &lastSaved, sizeof(s)) == 0) return;

  Preferences prefs;
  if (!prefs.begin(NAMESPACE, /*readOnly=*/false)) {
    Serial.println("Speichern fehlgeschlagen (NVS)");
    return;
  }
  prefs.putUChar(KEY_VERSION, game::STATE_VERSION);
  prefs.putBytes(KEY_STATE, &s, sizeof(s));
  prefs.end();
  lastSaved = s;
  haveLastSaved = true;
}

bool ladeZeitplan(zeitplan::Plan& plan) {
  Preferences prefs;
  if (!prefs.begin(NAMESPACE, false)) return false;
  bool ok = false;
  if (prefs.isKey(KEY_PLAN) && prefs.getUChar(KEY_PLAN_VERSION, 0) == zeitplan::PLAN_VERSION &&
      prefs.getBytesLength(KEY_PLAN) == sizeof(plan)) {
    zeitplan::Plan p{};
    ok = prefs.getBytes(KEY_PLAN, &p, sizeof(p)) == sizeof(p);
    if (ok) plan = p;
  }
  prefs.end();
  return ok;
}

void speichereZeitplan(const zeitplan::Plan& plan) {
  Preferences prefs;
  if (!prefs.begin(NAMESPACE, false)) return;
  prefs.putUChar(KEY_PLAN_VERSION, zeitplan::PLAN_VERSION);
  prefs.putBytes(KEY_PLAN, &plan, sizeof(plan));
  prefs.end();
}

void clear() {
  Preferences prefs;
  if (prefs.begin(NAMESPACE, false)) {
    prefs.clear();
    prefs.end();
  }
  haveLastSaved = false;
}

}  // namespace storage
