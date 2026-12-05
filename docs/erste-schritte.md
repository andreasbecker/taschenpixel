# Erste Schritte: Software aufspielen und loslegen

Diese Anleitung bringt die Software zum ersten Mal auf den ESP32-C3 SuperMini und zeigt, was
danach zu tun ist. Ein Board mit USB-C-Kabel reicht dafür; Display, Taster und Buzzer können
später dazukommen (siehe [`verdrahtung.md`](verdrahtung.md)).

## 1. Teile besorgen und aufbauen

- Teile: [`einkaufsliste.md`](einkaufsliste.md)
- Aufbau auf dem Steckbrett, Schritt für Schritt: [`verdrahtung.md`](verdrahtung.md)
- Oder mit der eigenen Platine und einem Gehäuse:
  [`../hardware/taschenpixel-platine/`](../hardware/taschenpixel-platine/) und
  [`../hardware/gehaeuse/`](../hardware/gehaeuse/)

## 2. Programme auf dem Rechner installieren (einmalig)

Gebraucht werden **Git** und **PlatformIO Core** (das Werkzeug, das die Firmware baut und aufs
Board spielt). Geht auf macOS, Linux und Windows.

1. **Git** installieren, falls noch nicht da: <https://git-scm.com/downloads>
   (auf dem Mac reicht `xcode-select --install`).
2. **PlatformIO Core** installieren, z. B. mit `pipx` oder `uv`:

   ```bash
   pipx install platformio
   ```

   ```bash
   uv tool install platformio
   ```

   Weitere Wege (auch als Erweiterung für VS Code): <https://platformio.org/install/cli>.
   Prüfen: `pio --version` zeigt eine Versionsnummer.
3. Das Projekt holen:

   ```bash
   git clone https://github.com/andreasbecker/taschenpixel.git
   ```

   ```bash
   cd taschenpixel
   ```

## 3. Eigene Einstellungen (optional)

Zwei kleine Dateien mit privaten Angaben. Sie stehen in `.gitignore`, landen also nie im Repo.
Ohne sie läuft alles, nur ohne WLAN und ohne Namen des Kindes.

```bash
cp include/wlan_geheim.beispiel.h include/wlan_geheim.h
```

```bash
cp include/persoenlich.beispiel.h include/persoenlich.h
```

- In `include/wlan_geheim.h`: WLAN-Name und -Passwort (dann stellt sich die Uhr von selbst) und
  ein Passwort für die Webseite im Heimnetz.
- In `include/persoenlich.h`: der Name des Kindes. Er taucht in Texten auf („Ich mag dich, Mia!“).

## 4. Figur wählen

| Figur | Befehl zum Aufspielen |
|---|---|
| **Muhli**, die Kuh (Standard) | `pio run -t upload` |
| **Affi**, der Affe | `pio run -e affi -t upload` |

Jede Figur hat ihren eigenen Spielstand. Wechselt man die Figur, fängt das Spiel neu an; der
Spielstand der anderen Figur bleibt auf dem Board erhalten.

## 5. Board anschließen und Firmware aufspielen

1. Board per USB-C an den Rechner stecken. Das Kabel muss Daten übertragen können (reine
   Ladekabel gehen nicht).
2. Prüfen, ob der Rechner das Board sieht:

   ```bash
   pio device list
   ```

   Es erscheint als `/dev/cu.usbmodem…` (macOS), `/dev/ttyACM0` (Linux) oder `COM…` (Windows),
   oft mit „USB JTAG/serial debug unit“.
3. Bauen und aufspielen (Muhli):

   ```bash
   pio run -t upload
   ```

   Beim ersten Mal lädt PlatformIO die Werkzeuge für den ESP32-C3 herunter, das dauert einige
   Minuten. Am Ende steht `SUCCESS`.
4. Optional die Ausgaben des Boards ansehen (beenden mit Strg+C):

   ```bash
   pio device monitor
   ```

   Nach einem Druck auf RESET erscheint z. B. `Muhli startet (…)`.

### Wenn das Aufspielen nicht klappt

| Meldung / Problem | Was hilft |
|---|---|
| Board taucht in `pio device list` nicht auf | Anderes USB-Kabel (Datenkabel!) oder anderen USB-Anschluss probieren. |
| Das Board schlief gerade (Display aus) | Im Tiefschlaf ist USB aus. Erst eine Taste drücken, dann innerhalb von 30 s `pio run -t upload` starten. |
| „No serial data received“ oder ein Bluetooth-Port wird benutzt (Mac) | Port direkt angeben: `pio run -t upload --upload-port /dev/cu.usbmodem…` (Namen aus `pio device list`). |
| Es klappt immer noch nicht | **BOOT-Taster-Trick:** BOOT (auf dem Board „B“ oder „BOOT“) gedrückt halten, kurz RESET („R“/„RST“) drücken, BOOT loslassen, Upload neu starten. Danach einmal RESET drücken. |

## 6. Der erste Start

1. Auf dem Display erscheint das **Ei** (bei Muhli ein Heuballen, bei Affi eine Kokosnuss) und
   wackelt. Nach etwa **5 Minuten** schlüpft die Figur, aber nur, wenn das Display gerade an ist –
   das Kind soll es sehen. Ist das Display aus: eine Taste drücken.
2. **Bedienung:** A = weiter, B = ok, C = zurück. B lang = kuscheln, C lang = Ton an/aus.
3. Nach 30 s ohne Tastendruck geht das Display aus und das Board schläft. Ein Tastendruck weckt
   es wieder. Die Zeit läuft im Schlaf weiter.

## 7. Uhr und Ruhezeiten einstellen

Das **Eltern-Menü** öffnet sich, wenn man **A und C zusammen 3 Sekunden** hält (von überall).

- **Uhrzeit:** Mit WLAN-Zugang in `wlan_geheim.h` stellt sich die Uhr nach dem Aufspielen von
  selbst. Sonst hier von Hand stellen. Ohne gestellte Uhr gibt es keine Ruhezeiten.
- **Schlafenszeit** (Standard 19:30–7:00) und **Schulzeit** (Mo–Fr): In diesen Zeiten schläft die
  Figur bzw. ist in der Schule, ruft nicht und die Werte sinken nicht.
- **Schule:** an oder Ferien.
- **Lesestufe** und **Rechenstufe** passend zum Kind wählen.
- **Info** zeigt Firmware-Version, Akkuspannung und WLAN-Zustand.

## 8. Webseite und Updates über WLAN (optional)

Mit WLAN-Zugang in `wlan_geheim.h`:

1. Im Eltern-Menü **„WLAN an“** wählen.
2. Im Browser `http://muhli.local` öffnen (bei Affi `http://affi.local`), Benutzer `eltern`,
   Passwort wie in `wlan_geheim.h`. Die Seite zeigt das Display live, die Werte und die Rekorde.
3. Neue Firmware geht dann auch ohne Kabel: unten auf der Seite „Firmware-Update“ mit der Datei
   `.pio/build/supermini/firmware.bin` (bei Affi `.pio/build/affi/firmware.bin`).

## 9. Später: neue Version aufspielen

```bash
git pull
```

Dann wie in Schritt 5 aufspielen (vorher eine Taste drücken, damit das Board wach ist). Der
Spielstand bleibt erhalten.

## Mit Claude Code bauen und anpassen

Das Projekt ist zusammen mit [Claude Code](https://claude.com/claude-code) entstanden, einem
KI-Assistenten, der im Projektordner Dateien lesen, Befehle ausführen und Code schreiben kann.
Die Datei [`CLAUDE.md`](../CLAUDE.md) beschreibt Hardware, Pinbelegung, Code-Aufbau und
Spielregeln; Claude Code liest sie beim Start automatisch. Man muss also nichts erklären und
kann einfach auf Deutsch sagen, was man möchte.

1. Claude Code installieren (Anleitung auf der Seite oben) und anmelden.
2. Im Ordner `taschenpixel` starten:

   ```bash
   claude
   ```

3. Loslegen, zum Beispiel:
   - „Richte PlatformIO ein und spiel Muhli auf mein Board.“
   - „Das Board wird beim Upload nicht gefunden. Hilf mir.“
   - „Ich habe ein 0,96-Zoll-Display mit SSD1306. Was muss ich ändern?“
   - „Erklär mir Schritt für Schritt, wie ich den Akku anschließe.“
   - „Füg in `content/woerter.md` fünf neue Wörter für Stufe 1 hinzu.“
   - „Leg eine neue Figur an: Hoppel, ein Hase.“

Gut zu wissen:

- Claude Code fragt, bevor es Befehle ausführt oder Dateien ändert; man kann jeden Schritt
  ansehen und ablehnen.
- Für Hardware-Schritte gibt es nach den Regeln in `CLAUDE.md` immer eine Verdrahtungstabelle,
  eine Skizze, eine Checkliste vor dem Einstecken und Hinweise, woran man sieht, dass es klappt.
- Eigene Notizen zum eigenen Gerät (z. B. Messwerte) gehören in `CLAUDE.local.md`. Die Datei
  steht in `.gitignore` und wird von Claude Code ebenfalls gelesen.
