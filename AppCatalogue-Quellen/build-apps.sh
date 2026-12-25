#!/bin/sh
# Builds the "MP4 Player", "Bluetooth" and "YouTube" apps for the Flipper One (aarch64 AppImages)
# for the App store of the Flipper Emulator's File Manager.
#
# Needs: aarch64-linux-gnu-gcc, mksquashfs (squashfs-tools), the SDL2 headers (libsdl2-dev,
# or SDL2_INCLUDE=<dir with SDL2/SDL.h>; the apps load SDL2 of the device at run time),
# and for the MP4 Player
# a minimal FFmpeg built with build-ffmpeg.sh (decoders only, LGPL):
#   ./build-ffmpeg.sh <ffmpeg-source n7.1.1> ff-a64 aarch64
#   ./build-apps.sh <ff-a64> <appimage-runtime-aarch64> <out-dir>
# The AppImage runtime is the standard type 2 runtime (github.com/AppImage/type2-runtime).
#
# The YouTube app also needs (set as environment variables):
#   YT_PYLIB  a folder with the Python packages yt_dlp and yt_dlp_ejs, unpacked from
#             pip download --no-deps --pre yt-dlp==2026.12.22.232701.dev0 yt-dlp-ejs==0.9.0
#   YT_QJS    QuickJS-ng v0.18.0 for aarch64 (github.com/quickjs-ng/quickjs), built static:
#             cmake -DCMAKE_C_COMPILER=aarch64-linux-gnu-gcc -DCMAKE_SYSTEM_NAME=Linux
#                   -DCMAKE_SYSTEM_PROCESSOR=aarch64 -DBUILD_SHARED_LIBS=OFF
#                   -DCMAKE_EXE_LINKER_FLAGS=-static ; cmake --build . --target qjs_exe
set -eu
HERE=$(cd "$(dirname "$0")" && pwd)
FF=$(cd "$1" && pwd); RUNTIME=$2; OUT=$3
mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd)
CC=${CC:-aarch64-linux-gnu-gcc}
CFLAGS="-O2 -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -I$HERE/common -I${SDL2_INCLUDE:-/usr/include}"
export SOURCE_DATE_EPOCH=${SOURCE_DATE_EPOCH:-1766275200}
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT

apprun() { # name binary
cat <<EOF
#!/bin/sh
# $1: started by flipctl on the Flipper's screen.
set -eu
APPDIR=\${APPDIR:-\$(cd "\$(dirname "\$0")" && pwd)}
export APPDIR
# Outside the panel: hand the bundle to flipctl like a real Flipper app.
if [ -z "\${FLIPCTL_HOSTED:-}" ]; then
    exec flipctl open "\${APPIMAGE:-\$0}"
fi
LOG="\${TMPDIR:-/tmp}/$2.log"
{ [ -f "\$LOG" ] && [ "\$(wc -c < "\$LOG")" -gt 100000 ] && : > "\$LOG"; } 2>/dev/null || true
if { : >> "\$LOG"; } 2>/dev/null; then
    exec "\$APPDIR/usr/bin/$2" 2>> "\$LOG"
fi
exec "\$APPDIR/usr/bin/$2"
EOF
}

pack() { # id name version comment
    id=$1; name=$2; ver=$3; comment=$4
    A=$W/$id.AppDir
    printf '[Desktop Entry]\nType=Application\nName=%s\nComment=%s\nExec=AppRun\nIcon=%s\nCategories=Utility;\n' "$name" "$comment" "$id" > "$A/$id.desktop"
    cp "$HERE/icons/$id.png" "$A/$id.png"
    ln -sf "$id.png" "$A/.DirIcon"
    apprun "$name" "$id" > "$A/AppRun"; chmod 0755 "$A/AppRun"
    find "$A" -exec touch -h -d "@$SOURCE_DATE_EPOCH" {} +
    rm -f "$W/$id.sqfs"
    mksquashfs "$A" "$W/$id.sqfs" -comp zstd -root-owned -noappend -quiet >/dev/null
    f="$OUT/$(echo "$name" | tr ' ' '-')-$ver-aarch64.AppImage"
    cat "$RUNTIME" "$W/$id.sqfs" > "$f"; chmod 0755 "$f"
    echo "built $f $(stat -c %s "$f") bytes"
}

# --- MP4 Player
A=$W/mp4-player.AppDir; mkdir -p "$A/usr/bin" "$A/usr/share/mp4-player" "$A/usr/share/doc/mp4-player"
$CC $CFLAGS -I"$FF/include" "$HERE/mp4-player/mp4player.c" -o "$A/usr/bin/mp4-player" \
    "$FF/lib/libavformat.a" "$FF/lib/libavcodec.a" "$FF/lib/libswscale.a" "$FF/lib/libswresample.a" "$FF/lib/libavutil.a" \
    -lm -lpthread -ldl -s
cp "$HERE/mp4-player/share/sample.mp4" "$A/usr/share/mp4-player/"
cp "$HERE/mp4-player/NOTICE.txt" "$HERE/mp4-player/COPYING.LGPLv2.1" "$A/usr/share/doc/mp4-player/"
cat > "$A/app.toml" <<'EOF'
# MP4 Player (Flipper Emulator): plays videos from your Files with sound.
name = "MP4 Player"
icon = "mp4-player.png"
wayland = "./AppRun"
EOF
pack mp4-player "MP4 Player" 1.2 "Plays videos with sound on the Flipper One"

# --- Bluetooth
A=$W/bluetooth.AppDir; mkdir -p "$A/usr/bin"
$CC $CFLAGS "$HERE/bluetooth/bluetooth.c" -o "$A/usr/bin/bluetooth" -lm -lpthread -ldl -s
cat > "$A/app.toml" <<'EOF'
# Bluetooth (Flipper Emulator): find, pair and connect Bluetooth devices.
name = "Bluetooth"
icon = "bluetooth.png"
wayland = "./AppRun"
EOF
pack bluetooth "Bluetooth" 1.1 "Pairs and connects Bluetooth devices"

# --- YouTube
if [ -n "${YT_PYLIB:-}" ] && [ -n "${YT_QJS:-}" ]; then
A=$W/youtube.AppDir; mkdir -p "$A/usr/bin" "$A/usr/share/youtube" "$A/usr/lib/youtube/python" "$A/usr/share/doc/youtube"
$CC $CFLAGS -I"$FF/include" "$HERE/youtube/youtube.c" -o "$A/usr/bin/youtube" \
    "$FF/lib/libavformat.a" "$FF/lib/libavcodec.a" "$FF/lib/libswscale.a" "$FF/lib/libswresample.a" "$FF/lib/libavutil.a" \
    -lm -lpthread -ldl -s
cp "$YT_QJS" "$A/usr/bin/qjs"; chmod 0755 "$A/usr/bin/qjs"; ${STRIP:-aarch64-linux-gnu-strip} "$A/usr/bin/qjs"
cp "$HERE/youtube/yt-helper.py" "$A/usr/share/youtube/"
cp -r "$YT_PYLIB/." "$A/usr/lib/youtube/python/"
find "$A/usr/lib/youtube/python" -name __pycache__ -prune -exec rm -rf {} +
# compiled once for Python 3.13 (Debian 13 of the Flipper): starts faster, nothing is written at run time
python3 -m compileall -q --invalidation-mode unchecked-hash "$A/usr/lib/youtube/python" "$A/usr/share/youtube" || true
cp "$HERE/youtube/NOTICE.txt" "$HERE/youtube/LICENSE.quickjs-ng" "$HERE/mp4-player/COPYING.LGPLv2.1" "$A/usr/share/doc/youtube/"
cat > "$A/app.toml" <<'EOF'
# YouTube (Flipper Emulator): browse, search and watch YouTube videos on the panel.
name = "YouTube"
icon = "youtube.png"
wayland = "./AppRun"
EOF
pack youtube "YouTube" 1.1 "Watch YouTube videos on the Flipper One"
fi
