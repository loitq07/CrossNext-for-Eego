#!/bin/sh
set -e
cd "$(dirname "$0")"
BUILD_DIR="${TMPDIR:-/tmp}/$(basename "${CXX:-c++}")-hiddenbooks-tests-$(cd ../.. && pwd | cksum | cut -d" " -f1)"
mkdir -p "$BUILD_DIR"
SRC=../../src/apps_local/library
HAL=../../lib/hal
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -O2 -I"$SRC" -I"$HAL" \
  test_hiddenbooks.cpp "$SRC/HiddenBooks.cpp" -o "$BUILD_DIR/test_hiddenbooks"
"$BUILD_DIR/test_hiddenbooks"
