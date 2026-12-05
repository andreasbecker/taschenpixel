# PlatformIO-Vorab-Skript (platformio.ini: extra_scripts = pre:tools/pio_content.py):
# erzeugt src/inhalte_daten.h aus content/ und src/web_seite.h aus web/ vor jedem Build. Bei Fehlern bricht der Build ab.
import subprocess
import sys

Import("env")  # noqa: F821  (von PlatformIO bereitgestellt)

skript = env.subst("$PROJECT_DIR/tools/make_content.py")  # noqa: F821
# Figur aus den build_flags (-Ifiguren/<id>), damit die Inhalte deren Bilder kennen
flags = env.GetProjectOption("build_flags", "")  # noqa: F821
if isinstance(flags, str):
    flags = flags.split()
figur = next((f[2:] for f in flags if f.startswith("-Ifiguren/")), "figuren/muhli")
print(f"Figur: {figur}")
ergebnis = subprocess.run([sys.executable, skript, "--figur", figur])
if ergebnis.returncode != 0:
    sys.stderr.write("Lese-Inhalte fehlerhaft – Build abgebrochen (siehe oben).\n")
    env.Exit(1)  # noqa: F821

# Webseite (web/index.html) → src/web_seite.h
web = env.subst("$PROJECT_DIR/tools/make_web.py")  # noqa: F821
if subprocess.run([sys.executable, web]).returncode != 0:
    sys.stderr.write("Webseite konnte nicht eingebaut werden – Build abgebrochen.\n")
    env.Exit(1)  # noqa: F821
