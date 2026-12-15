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
