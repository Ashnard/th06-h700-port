#!/bin/sh
# Build a clean SDL2 stack for the H700 package: no X11, KMSDRM + Wayland,
# ALSA + PulseAudio, PNG/JPG only, and SDL2_ttf without HarfBuzz.
set -e
PREFIX=${PREFIX:-/opt/sdl2}
JOBS=${JOBS:-4}
cd /tmp/sdlbuild

for archive in SDL2-2.30.9.tar.gz SDL2_image-2.8.2.tar.gz SDL2_ttf-2.22.0.tar.gz; do
    [ -d "${archive%.tar.gz}" ] || tar xf "$archive"
done

cd SDL2-2.30.9
./configure --prefix="$PREFIX" \
    --disable-video-x11 \
    --enable-video-wayland \
    --enable-video-kmsdrm \
    --enable-video-opengl \
    --enable-video-opengles \
    --enable-alsa \
    --enable-pulseaudio
make -j"$JOBS"
make install

export PATH="$PREFIX/bin:$PATH"
export PKG_CONFIG_PATH="$PREFIX/lib/pkgconfig:$PKG_CONFIG_PATH"

cd ../SDL2_image-2.8.2
./configure --prefix="$PREFIX" \
    --disable-imageio \
    --disable-webp \
    --disable-tif \
    --disable-jxl \
    --disable-avif
make -j"$JOBS"
make install

cd ../SDL2_ttf-2.22.0
./configure --prefix="$PREFIX" \
    --disable-harfbuzz \
    --disable-freetype-builtin \
    --with-ft-prefix=/usr
make -j"$JOBS"
make install

echo "SDL stack installed to $PREFIX"
