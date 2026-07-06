#!/usr/bin/env bash
# build_and_test.sh — compile and run the SimpleTest suite for one assignment.
#
# Usage:  tools/build_and_test.sh <assignment-dir> [output-name]
# Example: tools/build_and_test.sh assignments/a3-recursion
#
# Compiles every .cpp in the assignment dir together with the SimpleTest
# harness against the vendored Stanford headers, then runs the resulting
# executable (which calls runSimpleTests from main). Static linking works
# around the MSYS2 binutils 2.43 ld bug that segfaults on dynamic libstdc++.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ASSIGN="${1:?usage: build_and_test.sh <assignment-dir>}"
NAME="${2:-run}"

ASSIGN_DIR="$ROOT/$ASSIGN"
if [[ ! -d "$ASSIGN_DIR" ]]; then
  echo "No such assignment dir: $ASSIGN_DIR" >&2
  exit 1
fi

VENDOR="$ROOT/lib/vendor-stanford"
SIMPLETEST="$ROOT/lib/simpletest"

mapfile -t SRCS < <(find "$ASSIGN_DIR" -maxdepth 1 -name '*.cpp' | sort)

OUT="$ASSIGN_DIR/$NAME.exe"
echo ">> Building $ASSIGN -> $NAME.exe"
g++ -std=c++20 -O2 -Wall \
    -static -static-libgcc -static-libstdc++ \
    -I "$VENDOR" -I "$SIMPLETEST" -I "$ASSIGN_DIR" \
    "${SRCS[@]}" "$SIMPLETEST/SimpleTest.cpp" \
    -o "$OUT"

echo ">> Running $NAME.exe"
( cd "$ASSIGN_DIR" && "./$NAME.exe" )
