#!/bin/sh
for lib in \
    /opt/sdl2/lib/libSDL2-2.0.so.0 \
    /opt/sdl2/lib/libSDL2_image-2.0.so.0 \
    /opt/sdl2/lib/libSDL2_ttf-2.0.so.0; do
    echo "== $lib"
    readelf -d "$lib" 2>/dev/null | grep NEEDED
done
