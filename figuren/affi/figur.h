#pragma once
// Figur „Affi“ (kleiner Affe). Aufbau wie figuren/muhli/figur.h – dort stehen die
// Erklärungen zu jedem Eintrag. Bauen: pio run -e affi
// Keine Arduino-Abhängigkeit (wird auch von den Tests am Mac eingebunden).

namespace figur {

constexpr const char* ID = "affi";  // Spielstand-Namespace und Hostname (affi.local)
constexpr const char* NAME = "Affi";

constexpr const char* STUFEN[] = {"Kokosnuss", "Baby-Äffchen", "Äffchen", "Jungaffe", "Affe"};
constexpr const char* VARIANTEN[] = {"Affe", "Sportaffe", "Kuschelaffe", "Vielfraß-Affe",
                                     "Forscheraffe"};

constexpr const char* LAUT = "Uh-uh!";
constexpr const char* NOCH_IM_EI = "noch in der Kokosnuss";

// Tägliches Ritual: Bananen pflücken (A und C abwechselnd), Belohnung nach 7 Tagen: Mütze
constexpr const char* RITUAL = "Bananen pflücken";
constexpr const char* RITUAL_AUFRUF = "Pflücken!";
constexpr const char* PRODUKT_STATUS = "Bananen: %u";
constexpr const char* PRODUKT_PLUS = "+1 Banane";
constexpr const char* BELOHNUNG = "Mütze";
constexpr const char* BELOHNUNG_NEU = "Mütze!";
constexpr const char* BELOHNUNG_BEI = "Mütze bei %u";

constexpr const char* LADEN = "Dschungelmarkt";
constexpr const char* STAND = "Bananen";
constexpr const char* STAND_PREIS = "1 Stk. = %u";
constexpr const char* STAND_ANZAHL = "Du hast %u Bananen";
constexpr const char* STAND_DANKE = "Danke für die Bananen!";
constexpr const char* STAND_LEER = "Keine Bananen da";

// Webseite
constexpr const char* STUFEN_KURZ[] = {"Kokosnuss", "Baby", "Äffchen", "Jungaffe", "Affe"};
constexpr const char* VARIANTE_ARTIKEL = "ein";
constexpr const char* RITUAL_SERIE = "Bananen-Serie";
constexpr const char* PRODUKT_MEHRZAHL = "Bananen";
constexpr const char* BELOHNUNG_GEWONNEN = "Mütze gewonnen";
constexpr const char* BELOHNUNG_BIS = "bis zur Mütze";

// Rechtecke im 32×32-Bild (passend zu figur_sprites.h): Körper (Hüpfer), Kopf (Obstregen)
constexpr int KOERPER_X = 9, KOERPER_B = 14, KOERPER_Y = 12, KOERPER_H = 17;
constexpr int FANG_X = 6, FANG_B = 20, FANG_Y = 4, FANG_H = 14;

}  // namespace figur
