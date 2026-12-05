#pragma once
// Zentrale Zahlenwerte des Spiels (siehe docs/spieldesign.md).
// Alles, was man zum Abstimmen des Spiels ändern möchte, steht hier –
// nicht verstreut im Code.

#include <stdint.h>

namespace balance {

// ---------------------------------------------------------------- Bedienung
constexpr uint32_t LONG_PRESS_MS = 1000;        // „lang drücken“ (Spieldesign: 1 s)
constexpr uint32_t DISPLAY_TIMEOUT_MS = 30000;  // Display aus nach 30 s ohne Taste
// Beim Lesen gibt es kein Zeitlimit (Spieldesign 7) – das Display bleibt länger an
constexpr uint32_t LESEN_DISPLAY_TIMEOUT_MS = 5UL * 60 * 1000;

// ---------------------------------------------------------------- Schlaf / Speichern
// Nach dem Ausgehen des Displays geht das Gerät in den Deep Sleep. Alle
// WECKINTERVALL_S Sekunden (15 min) wacht es kurz (unsichtbar) auf, verrechnet die Zeit
// und ruft, falls die Figur etwas braucht.
constexpr uint32_t WECKINTERVALL_S = 15 * 60;
constexpr uint32_t SPEICHERN_ALLE_MS = 5UL * 60 * 1000;  // zusätzlich, solange wach

// ---------------------------------------------------------------- Akku
constexpr float AKKU_TEILER = 2.055f;            // 2 × 220 kΩ halbieren; 2,055 = kalibriert 2026-11-17 (3786 → 3890 mV)
constexpr uint16_t AKKU_KEIN_AKKU_MV = 2500;     // darunter: kein Akku (nur USB) → kein Symbol
constexpr uint16_t AKKU_LEER_MV = 3400;          // darunter: die Figur schläft bis zum Laden
constexpr uint32_t AKKU_MESSEN_ALLE_MS = 10000;

// ---------------------------------------------------------------- WLAN / Uhrzeit (Schritt 29)
// WLAN ist nur kurz an: Uhr holen, dann sofort wieder aus (Akku + Sendespitzen ~0,3 A).
constexpr uint32_t WLAN_ABGLEICH_ALLE_S = 24UL * 3600;  // Uhr einmal am Tag nachstellen
constexpr uint32_t WLAN_WIEDERHOLEN_S = 3600;           // nach einem Fehlschlag frühestens in 1 h
constexpr uint32_t WLAN_TIMEOUT_MS = 15000;             // so lange höchstens versuchen
constexpr uint16_t WLAN_MIN_MV = 3700;                  // auf Akku nur ab dieser Spannung
// Eltern-Menü „WLAN an“ (Schritt 30): Webseite läuft, bis C gedrückt wird oder so lange
// weder eine Taste noch ein Seitenaufruf kam (dann WLAN aus, Display aus, Schlaf).
constexpr uint32_t WEB_AUS_NACH_MS = 10UL * 60 * 1000;
// OTA-Update (Schritt 31)
constexpr uint16_t OTA_MIN_MV = 3800;          // auf Akku nur ab dieser Spannung
constexpr uint32_t OTA_PRUEF_MS = 20000;       // neue Firmware gilt nach 20 s Laufzeit als gut

// ---------------------------------------------------------------- Ruhezeiten (Spieldesign 8)
// Startwerte, im Eltern-Menü änderbar (Minuten seit Mitternacht). Während der Ruhezeiten
// ruft die Figur nicht und die Werte sinken nicht.
constexpr uint16_t SCHLAF_VON = 19 * 60 + 30;  // 19:30 schläft die Figur automatisch ein
constexpr uint16_t SCHLAF_BIS = 7 * 60;        // 7:00 wacht sie auf
constexpr uint16_t SCHULE_VON = 7 * 60 + 45;   // Mo–Fr „im Kindergarten“
constexpr uint16_t SCHULE_BIS = 13 * 60;
constexpr uint8_t SCHULTAGE = 0b0111110;       // Bit = tm_wday (0 = Sonntag): Mo–Fr
constexpr uint8_t RUHEZEIT_SCHRITT_MIN = 5;    // Einstellen im Eltern-Menü in 5-min-Schritten

// ---------------------------------------------------------------- Melken (Spieldesign 4a)
// Ab Stufe Kälbchen ist morgens das Euter voll. Melken geht vom Aufwachen (Ende der
// Schlafenszeit) bis 10:00, an Schultagen zusätzlich nach der Schule bis 15:00.
constexpr uint16_t RITUAL_BIS = 10 * 60;
constexpr uint16_t RITUAL_NACH_SCHULE_BIS = 15 * 60;
constexpr uint8_t RITUAL_DRUECKE = 12;       // so oft A/C abwechselnd, bis der Eimer voll ist
constexpr uint8_t RITUAL_LAUNE = 1;          // Freude über das Melken
constexpr uint8_t RITUAL_VERGESSEN_LAUNE = 1;  // „bis zum Abend etwas grummelig“, einmalig
constexpr uint8_t RITUAL_SERIE_BELOHNUNG = 7;  // 7 Tage hintereinander → Kuhglocke

// ---------------------------------------------------------------- Wünsche (Spieldesign 7.1)
constexpr uint8_t WUNSCH_JEDER_N_TE_RUF = 2;   // „etwa jeder zweite Ruf“ als Sprechblase (Zufall)
constexpr uint8_t SPRUCH_CHANCE_1_ZU = 3;      // beim Wecken per Taste: 1 zu 3 ein kleiner Satz
constexpr uint32_t SPRUCH_MS = 6000;           // so lange steht der Satz (oder bis Taste)

// ---------------------------------------------------------------- Minispiele (Spieldesign 6a)
// Jedes Spiel: Laune +, Energie −, Sterne. Mindestens 1 Stern, auch wenn es schlecht lief.
// Das Baby-Kälbchen darf schon spielen (2026-11-14).
constexpr uint8_t SPIEL_LAUNE = 1;
constexpr uint8_t SPIEL_ENERGIE = 1;        // Herzen Energie …
constexpr uint8_t SPIELE_PRO_ENERGIE = 2;   // … kostet jedes 2. Spiel
constexpr uint8_t SPIEL_GEWICHT = 1;        // kg weniger („Spielen → schlanker“), nicht unter Start
constexpr uint8_t SPIEL_MIN_STERNE = 1;
constexpr uint16_t STERNE_MAX = 9999;       // passt in die Statusleiste

// „Links oder Rechts?“
constexpr uint8_t LR_RUNDEN = 5;
constexpr uint8_t LR_JUBEL_AB = 3;          // ab so vielen Treffern großer Jubel
constexpr uint8_t LR_STERNE_PRO_TREFFER = 1;
constexpr uint32_t LR_ZEIGEN_MS = 1400;     // so lange schaut die Figur zur Seite

// „Hüpfer“ (Spieldesign 6a, Nr. 3): B = springen, 3 Leben, Punkte = Meter
constexpr uint8_t HU_LEBEN = 3;
constexpr float HU_TEMPO_START = 55.0f;     // Pixel pro Sekunde
constexpr float HU_TEMPO_MAX = 100.0f;
constexpr float HU_TEMPO_PLUS = 3.0f;       // so viel schneller …
constexpr uint32_t HU_TEMPO_ALLE_MS = 5000; // … alle 5 s
constexpr float HU_SPRUNG_HOEHE = 28.0f;    // Pixel
constexpr float HU_SPRUNG_DAUER = 0.75f;    // Sekunden in der Luft
constexpr float HU_PIXEL_PRO_METER = 8.0f;
constexpr uint16_t HU_METER_PRO_STERN = 25;
constexpr uint32_t HU_START_MS = 1200;      // „Los!“
constexpr uint32_t HU_SCHUTZ_MS = 1500;     // nach einem Treffer kurz unverwundbar (blinkt)
constexpr float HU_ABSTAND_MIN_S = 1.0f;    // Abstand zwischen Hindernissen in Sekunden Laufzeit
constexpr float HU_ABSTAND_MAX_S = 2.0f;

// „Melodie-Memory“ (Spieldesign 6a, Nr. 4): A/B/C = drei Töne, jede Runde einer mehr
constexpr uint8_t MM_MAX = 32;              // längste Folge
constexpr uint16_t MM_TON_MS = 450;         // Ton beim Vorspielen, wird je Runde kürzer …
constexpr uint16_t MM_TON_MIN_MS = 220;     // … aber nicht kürzer als das
constexpr uint16_t MM_TON_KUERZER_MS = 15;  // pro Ton in der Folge
constexpr uint16_t MM_PAUSE_MS = 150;       // Pause zwischen zwei Tönen
constexpr uint16_t MM_DRUECK_MS = 250;      // Ton/Leuchten beim Drücken
constexpr uint32_t MM_START_MS = 1000;      // „Hör gut zu!“ vor dem ersten Ton
constexpr uint32_t MM_RICHTIG_MS = 1000;    // „Richtig!“ nach einer geschafften Runde,
                                            // danach MM_START_MS „Hör gut zu!“
constexpr uint32_t MM_FALSCH_MS = 1800;     // richtigen Knopf zeigen, dann Ende
constexpr uint8_t MM_STERNE_PRO_RUNDE = 1;
constexpr uint8_t MM_JUBEL_AB = 5;

// „Obstregen“ (Spieldesign 6a, Nr. 2): A/C halten = laufen, Obst fangen, Steinen ausweichen
constexpr uint32_t OR_DAUER_MS = 45000;
constexpr uint32_t OR_START_MS = 1200;      // „A ◀ ▶ C“ vor dem Start
constexpr float OR_LAUF_TEMPO = 75.0f;      // Die Figur, Pixel pro Sekunde
constexpr float OR_FALL_START = 28.0f;      // Fallgeschwindigkeit am Anfang …
constexpr float OR_FALL_ENDE = 55.0f;       // … und nach OR_DAUER_MS
constexpr uint32_t OR_ABSTAND_START_MS = 1000;  // neues Teil alle … ms am Anfang
constexpr uint32_t OR_ABSTAND_ENDE_MS = 500;    // … und am Ende
constexpr uint8_t OR_STEIN_PROZENT = 20;    // so viele der fallenden Teile sind Steine
constexpr uint32_t OR_BENOMMEN_MS = 1000;   // Stein getroffen: so lange kann die Figur nicht laufen
constexpr uint8_t OR_OBST_PRO_STERN = 3;
constexpr uint8_t OR_JUBEL_AB = 15;

// Laden (Spieldesign 9). Reihenfolge wie game::Ware:
// Möhre, Apfel, Kuchen, Lolly, Milchstand (Sterne pro Flasche), Wiese, Weltraum, Unterwasser
constexpr uint16_t LADEN_PREISE[] = {3, 3, 6, 8, 3, 15, 25, 25};
constexpr uint8_t LECKEREI_MAX = 9;    // so viele je Sorte im Vorrat
constexpr uint8_t OBST_LAUNE = 1;      // Möhre, Apfel (dazu Hunger +1)
constexpr uint8_t KUCHEN_LAUNE = 2;    // Kuchen zählt sonst wie ein Snack (+1 kg, Bauchweh-Gefahr)
constexpr uint8_t LOLLY_ENERGIE = 1;   // Lolly: Energie-Herzen, sonst wie ein Snack (+1 kg, Laune +1) …
constexpr uint8_t LOLLY_SNACKS = 2;    // … zählt aber wie 2 Snacks → 2 Lollies kurz hintereinander = krank

// „Rechen-Hüpfer“ (Spieldesign 6a, Nr. 6): Aufgabe oben, A/B/C = drei Antworten
constexpr uint8_t RH_AUFGABEN = 8;
constexpr uint8_t RH_STERNE_PRO_RICHTIG = 1;
constexpr uint8_t RH_JUBEL_AB = 6;
constexpr uint32_t RH_RICHTIG_MS = 1000;    // richtige Zahl hüpft
constexpr uint32_t RH_FALSCH_MS = 2200;     // richtige Zahl eingerahmt zeigen

// „Schnell-Drücker“ (Spieldesign 6a, Nr. 7): „Warte … JETZT!“ → schnell B
constexpr uint8_t SD_RUNDEN = 5;
constexpr uint32_t SD_WARTEN_MIN_MS = 1500;  // so lange mindestens „Warte …“
constexpr uint32_t SD_WARTEN_MAX_MS = 4500;
constexpr uint32_t SD_ZU_LANGSAM_MS = 2000;  // danach gilt die Runde als verpasst
constexpr uint32_t SD_ZEIGEN_MS = 1800;      // Ergebnis der Runde zeigen
constexpr uint16_t SD_STERNE_MS[] = {350, 500, 1000};  // schneller als … → 3, 2, 1 Sterne
constexpr uint8_t SD_JUBEL_AB = 8;           // Sterne der Runde für großen Jubel

// „Flatter-Vogel“ (Spieldesign 6a, Nr. 8): B = flattern, durch Röhren-Lücken fliegen
constexpr uint8_t FV_LEBEN = 3;
constexpr float FV_SCHWERKRAFT = 170.0f;    // Pixel/s² nach unten
constexpr float FV_FLATTERN = 70.0f;        // ein Flügelschlag: so schnell nach oben (Pixel/s)
constexpr float FV_TEMPO_START = 30.0f;     // Röhren, Pixel pro Sekunde
constexpr float FV_TEMPO_MAX = 50.0f;
constexpr float FV_TEMPO_PLUS = 2.0f;       // so viel schneller …
constexpr uint32_t FV_TEMPO_ALLE_MS = 5000; // … alle 5 s
constexpr uint8_t FV_LUECKE_START = 32;     // Lücke in Pixeln am Anfang …
constexpr uint8_t FV_LUECKE_MIN = 22;       // … wird pro Röhre 1 px kleiner bis hierhin
constexpr uint8_t FV_ABSTAND = 64;          // Pixel zwischen zwei Röhren
constexpr uint8_t FV_ROEHRE_B = 12;
constexpr uint32_t FV_SCHUTZ_MS = 1500;     // nach einem Treffer: blinkt, fliegt durch
constexpr uint8_t FV_ROEHREN_PRO_STERN = 2;
constexpr uint8_t FV_JUBEL_AB = 10;

// Lese-Abenteuer (Spieldesign 7.2)
constexpr uint8_t LESEN_MAX_WARTEND = 2;        // höchstens so viele ungelesene Kapitel
constexpr uint8_t LESEN_STERNE_RICHTIG = 2;     // Frage gleich richtig
constexpr uint8_t LESEN_STERNE_NACHGELESEN = 1; // erst falsch, nachgelesen, dann richtig
constexpr uint32_t LESEN_FALSCH_MS = 2500;      // „Lies nochmal nach!“ so lange zeigen

// „Was passt?“ (Spieldesign 7.3) – Wörter/Sätze in content/woerter.md
constexpr uint8_t WP_AUFGABEN = 8;          // Aufgaben pro Runde
constexpr uint8_t WP_STERNE_PRO_RICHTIG = 1;
constexpr uint8_t WP_AUFSTIEG_AB = 7;       // so viele richtig = gute Runde
constexpr uint8_t WP_AUFSTIEG_RUNDEN = 3;   // nach so vielen guten Runden: nächste Stufe
constexpr uint8_t WP_JUBEL_AB = 6;          // ab so vielen richtig großer Jubel
constexpr uint32_t WP_RICHTIG_MS = 900;     // „Richtig!“ kurz zeigen
constexpr uint32_t WP_FALSCH_MS = 2200;     // bei Fehler: richtiges Bild etwas länger zeigen

// ---------------------------------------------------------------- Eltern-Menü
constexpr uint32_t ELTERN_MENU_HALTEN_MS = 3000;    // A + C so lange halten (Spieldesign 10)
constexpr uint32_t NEUES_SPIEL_HALTEN_MS = 3000;  // Sicherheitsabfrage: B so lange halten

// Zeitraffer zum Testen, im Eltern-Menü umschaltbar: 1 = echt, 60 = 1 min pro s.
// Gilt auch im Deep Sleep; nach einem Kaltstart (Strom weg, RESET) wieder ×1.
constexpr uint8_t ZEITRAFFER_STUFEN[] = {1, 10, 60};
constexpr uint8_t ZEITRAFFER_ANZAHL = sizeof(ZEITRAFFER_STUFEN);

// ---------------------------------------------------------------- Entwicklung (Spieldesign 5)
// Gemessen am Alter (Spielzeit seit „Neues Spiel“, läuft auch im Schlaf und in Ruhezeiten).
constexpr uint32_t EI_SEK = 5 * 60;       // so lange wackelt der Heuballen
constexpr uint32_t BABY_BIS_SEK = 24UL * 3600;   // danach wird das Baby-Kälbchen zum Kälbchen
constexpr uint32_t KIND_BIS_SEK = 3UL * 24 * 3600;  // Kälbchen 2 Tage, dann Jungkuh
constexpr uint32_t JUNG_BIS_SEK = 7UL * 24 * 3600;    // Jungkuh 4 Tage, dann Kuh (Variante)

// Baby-Kälbchen „braucht oft Essen, schläft viel“: Hunger und Energie sinken schneller
constexpr uint16_t HUNGER_MIN_PRO_HERZ_BABY = 80;
constexpr uint16_t ENERGIE_MIN_PRO_HERZ_BABY = 100;

// ---------------------------------------------------------------- Werte
constexpr uint8_t HERZEN_MAX = 4;

// Startwerte für ein neues Spiel
constexpr uint8_t START_HUNGER = 3;
constexpr uint8_t START_LAUNE = 3;
constexpr uint8_t START_ENERGIE = 4;
constexpr uint8_t START_SAUBERKEIT = 4;

// Abnahme: Minuten Wachzeit pro verlorenem Herz
constexpr uint16_t HUNGER_MIN_PRO_HERZ = 120;          // „~2 h Wachzeit“
constexpr uint16_t LAUNE_MIN_PRO_HERZ = 180;           // „~3 h“
constexpr uint16_t LAUNE_MIN_PRO_HERZ_UNWOHL = 90;     // schneller bei Hunger 0, Häufchen, krank
constexpr uint16_t ENERGIE_MIN_PRO_HERZ = 150;         // Wachzeit macht müde

// Zunahme beim Schlafen (Licht aus): Minuten pro gewonnenem Herz Energie
constexpr uint16_t ENERGIE_MIN_PRO_HERZ_SCHLAF = 15;  // Nickerchen: 1 h = voll

// Aktionen
constexpr uint8_t MAHLZEIT_HUNGER = 1;      // Herzen
constexpr uint8_t KUSCHELN_LAUNE = 1;       // Herzen
constexpr uint16_t KUSCHELN_PAUSE_MIN = 10; // so lange bringt erneutes Kuscheln keine Laune

// Snack (australische Gummibärchen): kein Hunger, aber Laune – und zu viele machen krank
constexpr uint8_t SNACK_LAUNE = 1;          // Herzen
constexpr uint8_t SNACKS_KRANK = 4;         // so viele Snacks kurz hintereinander → krank
constexpr uint16_t SNACK_ABBAU_MIN = 60;    // alle 60 min Wachzeit zählt 1 Snack weniger

// Gewicht (nur lustige Anzeige, keine Strafe)
constexpr uint8_t START_GEWICHT = 30;       // kg
constexpr uint8_t GEWICHT_MAX = 99;
constexpr uint8_t SNACK_GEWICHT = 1;        // kg pro Snack
constexpr uint16_t GEWICHT_ABBAU_MIN = 12 * 60;  // langsam zurück zum Startgewicht

// Häufchen: kommen 1–2 h (Wachzeit) nach einer Mahlzeit, jedes kostet Sauberkeit
constexpr uint16_t HAEUFCHEN_NACH_MIN_FRUEHESTENS = 60;
constexpr uint16_t HAEUFCHEN_NACH_MIN_SPAETESTENS = 120;
constexpr uint8_t HAEUFCHEN_MAX = 4;        // mehr passen nicht auf den Bildschirm
constexpr uint8_t HAEUFCHEN_SAUBERKEIT = 1; // Herzen pro Häufchen

// Krank (Thermometer): ≥ 2 Häufchen länger als 2 h liegen gelassen oder zu viele Snacks
constexpr uint8_t KRANK_AB_HAEUFCHEN = 2;
constexpr uint16_t KRANK_NACH_MIN = 120;
constexpr uint8_t MEDIZIN_GABEN_HAEUFCHEN = 2;  // „1–2 Gaben“: Häufchen-Krankheit braucht 2
constexpr uint8_t MEDIZIN_GABEN_SNACKS = 1;     // Bauchweh von Snacks braucht 1

// Ruf: Tierchen meldet sich, wenn ein Wert auf 0 ist
constexpr uint16_t RUF_ABSTAND_MIN = 15;    // höchstens 1 Ruf pro 15 min
// Unbeantworteter Ruf kostet Laune – insgesamt höchstens 1 Herz, bis das Kind wieder reagiert
constexpr uint16_t RUF_UNBEANTWORTET_MIN = 15;
constexpr uint8_t RUF_UNBEANTWORTET_LAUNE = 1;

// ---------------------------------------------------------------- Animation
constexpr uint32_t ANIM_ESSEN_MS = 1800;
constexpr uint32_t ANIM_KUSCHELN_MS = 1800;
constexpr uint32_t ANIM_KOPFSCHUETTELN_MS = 900;
constexpr uint32_t ANIM_PUTZEN_MS = 1600;
constexpr uint32_t ANIM_MEDIZIN_MS = 1500;
constexpr uint32_t ANIM_SCHLUEPFEN_MS = 3500;   // Heuballen platzt, „Muh!“
constexpr uint32_t ANIM_ENTWICKLUNG_MS = 3000;  // Glitzer, neue Stufe
constexpr uint32_t ANIM_RITUAL_MS = 2500;        // Die Figur freut sich mit der Flasche

}  // namespace balance
