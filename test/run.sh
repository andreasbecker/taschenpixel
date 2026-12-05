#!/bin/sh
# Spielregel-Tests am Mac (ohne Board): game_state.cpp und zeitplan.cpp haben keine
# Arduino-Abhängigkeit. Jede Datei test/*_test.cpp ist ein eigenes kleines Programm,
# das bei einem Fehler per assert abbricht.
#
#   sh test/run.sh          → alle Tests
#   sh test/run.sh kuh      → nur test/kuh_test.cpp
#   FIGUR=figuren/affi sh test/run.sh → mit einer anderen Figur
#
# (Nicht `pio test` – das sind keine Unity-Tests fürs Board.)
set -u
cd "$(dirname "$0")/.." || exit 1
CXX=${CXX:-clang++}
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT
fehler=0
for datei in test/${1:-*}_test.cpp; do
  name=$(basename "$datei" .cpp)
  if ! "$CXX" -std=c++17 -Wall -Isrc -I"${FIGUR:-figuren/muhli}" "$datei" src/game_state.cpp src/zeitplan.cpp -o "$OUT/$name"; then
    echo "FEHLER (kompiliert nicht): $name"; fehler=1; continue
  fi
  if "$OUT/$name" > "$OUT/$name.log" 2>&1; then
    echo "ok      $name"
  else
    echo "FEHLER  $name"; cat "$OUT/$name.log"; fehler=1
  fi
done
exit $fehler
