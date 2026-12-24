#!/bin/sh
# Build private lab media from separately obtained input archives. Do not redistribute the ISO.
set -eu
if [ "$#" -ne 3 ]; then echo "Usage: $0 INPUT_ARCHIVE_DIR SP6_BUILD_DIR OUTPUT_ISO" >&2; exit 2; fi
root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
inputs=$(CDPATH= cd -- "$1" && pwd); drivers=$(CDPATH= cd -- "$2" && pwd)
case "$3" in /*) out=$3;; *) out=$PWD/$3;; esac
[ ! -e "$out" ] || { echo 'Output already exists' >&2; exit 1; }
cc=${CC:-i686-w64-mingw32-gcc}
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT HUP INT TERM
mkdir -p "$work/media/GNU" "$work/src" "$work/code"
(cd "$inputs"; sha256sum -c <<'SUMS'
90f8d2fa8b5567c6899830ddef2c03f3c27960b11aca222fa17aa7ac613c2890  duktape-2.7.0.tar.xz
1c4b4068d67061f2a2231ad2b5422e77acea1487ea9890f6320af614f4373dce  lua-5.5.1.tar.gz
05bf3b9686a64a413eeb6efb03b591f8a6f2d9c5496898f367e9cef79e4b2c02  python.msi
e4aa15ddeb1791112ff90316386dcaa80ae2a2f6ebd8bff0bc55b7a26141239b  perl.msi
b8c694072723a417194022a2ba265750eec61e15d1725e39449df1763e224b45  UnxUtils.zip
SUMS
)
cp -R "$root/sources/." "$work/code/"; mkdir -p "$work/code/build"
tar -xf "$inputs/duktape-2.7.0.tar.xz" -C "$work/code/build"
(cd "$work/code"; CC="$cc" sh tools/build-phxweb.sh)
cp "$work/code/build/phxweb-media/PHXJS.DLL" "$work/code/build/phxweb-media/JSTEST.EXE" "$work/code/build/phxweb-media/DUKTAPE-LICENSE.TXT" "$work/media/"
tar -xf "$inputs/lua-5.5.1.tar.gz" -C "$work/src"
src="$work/src/lua-5.5.1/src"
pe='-Wl,--major-os-version,5,--minor-os-version,0,--major-subsystem-version,5,--minor-subsystem-version,0'
"$cc" -Os -static-libgcc -D_WIN32_WINNT=0x0500 -DWINVER=0x0500 $pe -o "$work/media/LUA.EXE" $(find "$src" -maxdepth 1 -name '*.c' ! -name luac.c | sort) -lm
cp "$src/../doc/readme.html" "$work/media/LUALIC.HTM"
7z x -y -o"$work/src/unx" "$inputs/UnxUtils.zip" >/dev/null
for n in cat cut diff find grep head ls mkdir mv rm sed sort tail tee tr uniq wc xargs gzip tar; do cp "$work/src/unx/usr/local/wbin/$n.exe" "$work/media/GNU/"; done
cp "$work/src/unx/"*.html "$work/media/GNU/"
cp "$inputs/python.msi" "$work/media/PYTHON.MSI"; cp "$inputs/perl.msi" "$work/media/PERL.MSI"
"$cc" -Os -static-libgcc -D_WIN32_WINNT=0x0500 -DWINVER=0x0500 $pe -o "$work/media/PHXHWTEST.EXE" "$root/sources/tests/sp7/hardware_probe.c" -lpsapi
cp "$drivers/KRNLTEST.EXE" "$drivers/PHXKRNL.SYS" "$work/media/"
cp "$root/guest/"* "$work/media/"
(cd "$work/media"; find . -type f -print0 | sort -z | xargs -0 sha256sum) > "$out.inputs.sha256"
xorriso -as mkisofs -J -R -V BRASSYN_SP7 -o "$out" "$work/media"
sha256sum "$out" > "$out.sha256"
echo "Built local research ISO: $out"
