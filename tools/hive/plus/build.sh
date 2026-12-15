#!/bin/bash
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
cd "$1"
sha256sum -c "$here/packages.sha256"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/media" "$tmp/media/bin"
while read -r hash file; do
    tar -xf "$file" -C "$tmp" --no-same-owner
done < "$here/packages.sha256"
cd "$tmp/media"
cp ../usr/bin/{git,tar,gzip,bzip2,unzip,find,xargs,gawk,less}.exe bin/
cp ../usr/bin/cyg{bz2-1,crypto-0.9.8,z}.dll bin/
cp ../usr/bin/gawk.exe bin/awk.exe
cp ../usr/lib/git-core/git-upload-pack.exe bin/
(cd bin && sha256sum * > ../sums)
cp "$here"/{add.sh,plus.sh} .
for file in install.cmd go.cmd; do
    sed 's/\r*$//;s/$/\r/' "$here/$file" > "$file"
done
python3 -m zipfile -c check.zip "$here/../hello.c"
xorriso -as mkisofs -quiet -J -R -o "$2" .
