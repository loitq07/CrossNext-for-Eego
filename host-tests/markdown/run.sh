#!/bin/sh
# Builds and runs the Markdown -> HTML tests for the plugin README viewer.
# No device and no PlatformIO: src/util/MarkdownToHtml.cpp is freestanding C++17.
#
#   host-tests/markdown/run.sh
set -e
cd "$(dirname "$0")"
BUILD_DIR="${TMPDIR:-/tmp}/$(basename "${CXX:-c++}")-markdown-tests-$(cd ../.. && pwd | cksum | cut -d" " -f1)"
mkdir -p "$BUILD_DIR"

"${CXX:-c++}" -std=c++17 -O2 -Wall -Wextra -Werror \
  ../../src/util/MarkdownToHtml.cpp \
  test_markdown.cpp -o "$BUILD_DIR/test_markdown"
"$BUILD_DIR/test_markdown"
