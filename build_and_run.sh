#!/usr/bin/env bash
set -e
# Determine target directory. If first argument is a file, use its dirname.
TARGET="${1:-$(pwd)}"
if [ -f "$TARGET" ]; then
	TARGET="$(dirname "$TARGET")"
fi
cd "$TARGET"
cmake -S . -B build -G Ninja -DSDL2_DIR="C:/msys64/mingw64/lib/cmake/SDL2"
ninja -C build
./build/LinkedListGUI.exe
