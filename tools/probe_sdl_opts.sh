#!/bin/sh
set -e
cd /tmp/sdlbuild
for archive in SDL2-2.30.9.tar.gz SDL2_image-2.8.2.tar.gz SDL2_ttf-2.22.0.tar.gz; do
    [ -d "${archive%.tar.gz}" ] || tar xf "$archive"
done

cd SDL2_image-2.8.2
echo "== SDL2_image options =="
./configure --help | grep -Ei 'webp|tif|jxl|avif|png|jpe?g|imageio' || true

cd ../SDL2_ttf-2.22.0
echo "== SDL2_ttf options =="
./configure --help | grep -Ei 'harf|freetype|brotli' || true

cd ../SDL2-2.30.9
echo "== SDL2 video/audio options =="
./configure --help | grep -Ei 'video-(x11|wayland|kmsdrm|opengl|opengles|fbcon)|alsa|pulse' || true
