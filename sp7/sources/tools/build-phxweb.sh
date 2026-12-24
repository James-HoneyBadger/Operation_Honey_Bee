#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
CC=${CC:-i686-w64-mingw32-gcc}
SRC=${DUKTAPE_SRC:-build/duktape-2.7.0/src}
mkdir -p build/phxweb-media
LIMITS=$(mktemp -d build/duktape-limits.XXXXXX)
# configure-phxjs requires a fresh output directory, so use a child.
python3 tools/configure-phxjs.py "$SRC" "$LIMITS/src"
CONFIG="$LIMITS/src"
PE="-Wl,--major-os-version,5,--minor-os-version,0,--major-subsystem-version,5,--minor-subsystem-version,0"
"$CC" -static-libgcc -Os -D_WIN32_WINNT=0x0500 -DWINVER=0x0500 -I"$CONFIG" -include runtime/web/phxjs_limits_config.h $PE -shared -Wl,--out-implib,build/libphxjs.a,--add-stdcall-alias -o build/phxweb-media/PHXJS.DLL runtime/web/phxjs.c runtime/web/phxjs_eval.c "$CONFIG/duktape.c" -lm
"$CC" -static-libgcc -Os -D_WIN32_WINNT=0x0500 $PE -o build/phxweb-media/JSTEST.EXE tests/web/js_test.c build/libphxjs.a
cp tests/web/html5.html build/phxweb-media/HTML5.HTM
cp "$SRC/../LICENSE.txt" build/phxweb-media/DUKTAPE-LICENSE.TXT
xorriso -as mkisofs -J -R -V PHXWEB -o build/phoenix-phxweb.iso build/phxweb-media
