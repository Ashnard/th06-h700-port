#!/bin/sh
# Assemble the H700 PortMaster package under /work/dist/th06.
set -e
ROOT=${ROOT:-/work}
SRC="$ROOT/h700-port"
DIST="$ROOT/dist/th06"
LIBS="$DIST/th06/libs.aarch64"
LIC="$DIST/th06/licenses"

mkdir -p "$DIST/th06" "$LIBS" "$LIC"

# Remove runtime/test leftovers from previous packaging runs.
rm -f "$DIST/th06/"*.cfg "$DIST/th06/log.txt" "$DIST/th06/launch.log" "$LIC/README.md"

install -m 755 "$SRC/th06" "$DIST/th06/th06.aarch64"
strip --strip-unneeded "$DIST/th06/th06.aarch64" 2>/dev/null || true
install -m 644 "$SRC/NotoSansJP-Regular.ttf" "$DIST/th06/NotoSansJP-Regular.ttf"
install -m 644 "$SRC/BUILDING.md" "$DIST/th06/BUILDING.md"
install -m 644 "$SRC/NotoSansJP-LICENSE.txt" "$LIC/NotoSansJP-OFL.txt"
install -m 644 "$SRC/LICENSE" "$LIC/GPL-3.0.txt"

for lib in \
    /opt/sdl2/lib/libSDL2-2.0.so.0 \
    /opt/sdl2/lib/libSDL2_image-2.0.so.0 \
    /opt/sdl2/lib/libSDL2_ttf-2.0.so.0 \
    /usr/lib/aarch64-linux-gnu/libfreetype.so.6 \
    /usr/lib/aarch64-linux-gnu/libpng16.so.16 \
    /usr/lib/aarch64-linux-gnu/libz.so.1 \
    /usr/lib/aarch64-linux-gnu/libbrotlidec.so.1 \
    /usr/lib/aarch64-linux-gnu/libbrotlicommon.so.1; do
    install -m 644 "$(readlink -f "$lib")" "$LIBS/$(basename "$lib")"
done

# Strip debug symbols from the bundled SDL stack.
for f in "$LIBS"/*.so*; do
    strip --strip-unneeded "$f" 2>/dev/null || true
done

# Licence texts that ship with the sources / packages.
for pair in \
    "/tmp/sdlbuild/SDL2-2.30.9/LICENSE.txt:SDL2.txt" \
    "/tmp/sdlbuild/SDL2_image-2.8.2/LICENSE.txt:SDL2_image.txt" \
    "/tmp/sdlbuild/SDL2_ttf-2.22.0/LICENSE.txt:SDL2_ttf.txt" \
    "/usr/share/doc/libfreetype6/copyright:FreeType.txt" \
    "/usr/share/doc/libpng16-16/copyright:libpng.txt" \
    "/usr/share/doc/zlib1g/copyright:zlib.txt" \
    "/usr/share/doc/libbrotli1/copyright:Brotli.txt"; do
    src=${pair%:*}
    dst=${pair##*:}
    [ -f "$src" ] && install -m 644 "$src" "$LIC/$dst"
done

commit=${PORT_COMMIT:-$(git -C "$SRC" rev-parse --short HEAD 2>/dev/null || echo unknown)}
cat > "$LIC/SOURCE.txt" <<EOF
th06 portable branch: https://github.com/GensokyoClub/th06/tree/portable
Base commit: 9719f2f9c45b42de81e892289096135dc153699a
H700 port branch: h700-port ($commit)
Build: see BUILDING.md in this directory.
The game data, music, MS Gothic and gm.dls are not distributed; supply your own.
EOF

echo "package assembled in $DIST"
find "$DIST" -maxdepth 3 -type f -printf '%p\n' | sort
