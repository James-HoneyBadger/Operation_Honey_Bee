#!/bin/sh
set -eu
cd "$(dirname "$0")"
CC=${CC:-i686-w64-mingw32-gcc}
mkdir -p ../build
CFLAGS="-Os -Wall -Wextra -Werror -fno-builtin -fno-stack-protector -nostdlib"
LDFLAGS="-Wl,--major-os-version,5,--minor-os-version,0,--major-subsystem-version,5,--minor-subsystem-version,0"
"$CC" $CFLAGS $LDFLAGS -shared -Wl,-e,_DllMain@12,--add-stdcall-alias,--out-implib,../build/libphxsync.a -o ../build/PHXSYNC.DLL src/phoenix_sync.c -lkernel32
"$CC" $CFLAGS $LDFLAGS -Wl,-e,_entry@0 -o ../build/PHXTEST.EXE tests/sync_test.c ../build/libphxsync.a -lkernel32
