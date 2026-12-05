#!/usr/bin/env python3
"""web/index.html → src/web_seite.h (gzip-komprimiert, als C-Array).

Läuft vor jedem Build (tools/pio_content.py). Schreibt nur, wenn sich etwas geändert hat,
damit PlatformIO nicht unnötig neu kompiliert.
"""
import gzip
import pathlib
import sys

WURZEL = pathlib.Path(__file__).resolve().parent.parent
QUELLE = WURZEL / "web" / "index.html"
ZIEL = WURZEL / "src" / "web_seite.h"


def main() -> int:
    html = QUELLE.read_bytes()
    gz = gzip.compress(html, compresslevel=9, mtime=0)  # mtime=0: gleiche Eingabe → gleiche Bytes
    zeilen = [", ".join(f"0x{b:02x}" for b in gz[i:i + 16]) for i in range(0, len(gz), 16)]
    text = (
        "// ERZEUGT von tools/make_web.py aus web/index.html – nicht von Hand ändern.\n"
        "#pragma once\n#include <stddef.h>\n#include <stdint.h>\n#include <pgmspace.h>\n\n"
        "namespace web {\n"
        f"// {len(html)} Bytes HTML, gzip {len(gz)} Bytes\n"
        f"constexpr size_t SEITE_GZ_LEN = {len(gz)};\n"
        "const uint8_t SEITE_GZ[] PROGMEM = {\n  " + ",\n  ".join(zeilen) + "\n};\n"
        "}  // namespace web\n"
    )
    if not ZIEL.exists() or ZIEL.read_text() != text:
        ZIEL.write_text(text)
        print(f"web_seite.h: {len(html)} → {len(gz)} Bytes (gzip)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
