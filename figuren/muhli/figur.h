#pragma once
// Figur „Muhli“ (kleine Kuh) – die Standardfigur.
//
// Alles, was an der Figur hängt und kein Bild ist, steht hier: Name, Kennung, Namen der
// Entwicklungsstufen und Varianten. Welche Figur gebaut wird, entscheidet der Include-Pfad
// in platformio.ini (-Ifiguren/<id>); jede Figur hat einen eigenen Ordner mit dieser Datei.
// Keine Arduino-Abhängigkeit (wird auch von den Tests am Mac eingebunden).

namespace figur {

// Kennung: Speicherbereich des Spielstands (Preferences-Namespace, max. 15 Zeichen) und
// Hostname im WLAN (<ID>.local). Nie ändern, sonst ist der Spielstand auf dem Gerät weg.
constexpr const char* ID = "muhli";

// Name der Figur, wie er auf dem Display und auf der Webseite steht ({name} in content/).
constexpr const char* NAME = "Muhli";

// Entwicklungsstufen in der Reihenfolge von game::Stufe (Ei, Baby, Kind, Jung, Erwachsen).
constexpr const char* STUFEN[] = {"Heuballen", "Baby-Kälbchen", "Kälbchen", "Jungkuh", "Kuh"};

// Erwachsene Varianten in der Reihenfolge von game::Variante (Keine, Sport, Kuschel,
// Vielfrass, Forscher). „Keine“ = erwachsen, aber noch ohne Variante.
constexpr const char* VARIANTEN[] = {"Kuh", "Sportkuh", "Kuschelkuh", "Vielfraß-Kuh",
                                     "Forscherkuh"};

// Was die Figur ruft, wenn sie gemolken wird bzw. sich freut (über dem Kopf).
constexpr const char* LAUT = "Muh!";

// Stimmung vor dem Schlüpfen, wie die Webseite sie zeigt.
constexpr const char* NOCH_IM_EI = "noch im Heuballen";

// Tägliches Ritual (Muhli: morgens und nach der Schule melken, A und C abwechselnd).
// Ertrag = ein Produkt, das im Laden gegen Sterne getauscht wird; nach 7 Tagen Serie gibt es
// eine Belohnung, die die Figur trägt. %u = Zahl.
constexpr const char* RITUAL = "Melken";              // Status-Seite
constexpr const char* RITUAL_AUFRUF = "Melken!";      // Titel beim Ritual
constexpr const char* PRODUKT_STATUS = "Hafermilch: %u";
constexpr const char* PRODUKT_PLUS = "+1 Milch";      // nach dem Ritual
constexpr const char* BELOHNUNG = "Kuhglocke";
constexpr const char* BELOHNUNG_NEU = "Kuhglocke!";
constexpr const char* BELOHNUNG_BEI = "Kuhglocke bei %u";

// Laden: Name und der Stand, an dem das Produkt verkauft wird
constexpr const char* LADEN = "Hofladen";
constexpr const char* STAND = "Milch";                // Zeile in der Ladenliste
constexpr const char* STAND_PREIS = "1 Fl. = %u";     // Sterne je Produkt
constexpr const char* STAND_ANZAHL = "Du hast %u Flaschen";
constexpr const char* STAND_DANKE = "Danke für die Milch!";
constexpr const char* STAND_LEER = "Keine Milch da";

// Webseite (/api/zustand → figur): kurze Stufen-Namen für den Stufen-Pfad, Artikel vor der
// Variante („Muhli ist eine Sportkuh“), Texte zur Ritual-Serie und zum gesammelten Ertrag.
constexpr const char* STUFEN_KURZ[] = {"Heuballen", "Baby", "Kälbchen", "Jungkuh", "Kuh"};
constexpr const char* VARIANTE_ARTIKEL = "eine";
constexpr const char* RITUAL_SERIE = "Melk-Serie";
constexpr const char* PRODUKT_MEHRZAHL = "Flaschen Hafermilch";  // „6 Flaschen Hafermilch“
constexpr const char* BELOHNUNG_GEWONNEN = "Kuhglocke gewonnen";
constexpr const char* BELOHNUNG_BIS = "bis zur Kuhglocke";        // „4 von 7 Tagen bis zur …“

// Rechtecke im 32×32-Bild (x, Breite, y, Höhe), passend zu den Bildern in figur_sprites.h:
// Hüpfer – Treffer nur am Körper (nicht Hörner/Ohren); Obstregen – gefangen wird mit dem Kopf.
constexpr int KOERPER_X = 9, KOERPER_B = 14, KOERPER_Y = 14, KOERPER_H = 15;
constexpr int FANG_X = 6, FANG_B = 20, FANG_Y = 4, FANG_H = 14;

}  // namespace figur
