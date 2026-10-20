#!/bin/sh
for lib in \
    /usr/lib/aarch64-linux-gnu/libSDL2-2.0.so.0 \
    /usr/lib/aarch64-linux-gnu/libSDL2_image-2.0.so.0 \
    /usr/lib/aarch64-linux-gnu/libSDL2_ttf-2.0.so.0 \
    /usr/lib/aarch64-linux-gnu/libfreetype.so.6 \
    /usr/lib/aarch64-linux-gnu/libpng16.so.16 \
    /usr/lib/aarch64-linux-gnu/libjpeg.so.8; do
    echo "== $lib"
    readelf -d "$lib" 2>/dev/null | grep NEEDED
done
