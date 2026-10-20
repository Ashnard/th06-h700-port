#!/bin/sh
set -e
cd "$(dirname "$0")/.."
gcc tools/test_font.c -o /tmp/test_font $(sdl2-config --cflags --libs) -lSDL2_ttf
/tmp/test_font
