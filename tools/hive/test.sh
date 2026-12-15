set -eo pipefail
export LC_ALL=C
uname -srmo
echo "Bash $BASH_VERSION"
# Keep generated files away from the user's documents.
work="/home/hb-test-$$"
mkdir "$work"
cd "$work"
trap 'cd / && rm -f "$work/Honey Bee.txt" "$work/output.txt" "$work/expected.txt" && rmdir "$work"' EXIT
printf 'bee\nant\nbee\n' > 'Honey Bee.txt'
p=$(cygpath -u "C:\\HBCyg\\home\\hb-test-$$\\Honey Bee.txt")
test "$(cat "$p")" = "$(printf 'bee\nant\nbee')"
test "$(ls "$p")" = "$p"
cat "$p" | grep bee | sed s/bee/HB/ | sort > output.txt
printf 'HB\nHB\n' > expected.txt
diff expected.txt output.txt
test "$(wc -l < output.txt)" -eq 2
test "$(sort "$p" | head -1)" = ant
echo 'PASS cat ls grep sed sort diff wc + spaced path'
grep absent "$p" && exit 2 || test $? = 1
diff expected.txt "$p" >/dev/null && exit 3 || test $? = 1
echo 'PASS grep and diff negative cases'

mkdir "Bee Files"
trap 'cd / && rm -rf -- "$work"' EXIT
cd "Bee Files"
touch empty
test -f empty
test ! -s empty
printf 'abc' > 'original file'
cp 'original file' copy
mv copy moved
test ! -e copy
diff 'original file' moved
printf '%s  moved\n' ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad > sums
sha256sum -c sums
printf x >> moved
if sha256sum -c sums >/dev/null 2>&1; then exit 4; else test $? = 1; fi
echo 'PASS touch cp mv sha256sum + altered copy'
printf '2:bee\n1:ant\n3:bee\n' | cut -d: -f2 | tr a-z A-Z | sort | uniq > names
printf 'ANT\nBEE\n' > wanted
diff wanted names
test "$(tail -n 1 names)" = BEE
echo 'PASS cut tr sort uniq tail'
rm empty 'original file' moved sums names wanted
cd ..
rmdir "Bee Files"
test ! -e "Bee Files"
echo 'PASS rm rmdir'
