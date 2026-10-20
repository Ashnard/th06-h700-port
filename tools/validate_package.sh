#!/bin/sh
set -e
cd /work/dist/th06/th06
export LD_LIBRARY_PATH="$PWD/libs.aarch64"
echo "=== ldd ==="
ldd ./th06.aarch64
echo "=== script syntax ==="
bash -n "../Touhou 6.sh" && echo "launch script syntax ok"
echo "=== smoke ==="
rm -f '東方紅魔郷.cfg' log.txt
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy timeout 15 ./th06.aarch64 || true
echo "=== log ==="
tail -20 log.txt 2>/dev/null || true
