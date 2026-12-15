set -eop pipefail
set -E
trap 'echo "Failed line $LINENO"' ERR
export GIT_PAGER=cat LC_ALL=C
work=/home/beeplus-$$
mkdir "$work"
cd "$work"
export HOME=$PWD
mkdir templates
export GIT_TEMPLATE_DIR=$PWD/templates
git --version
git init --template="$PWD/templates" project
cd project
git config user.name 'Honey Bee QA'
git config user.email 'qa@example.invalid'
echo 'Windows 2000' > 'Honey Bee.txt'
git add 'Honey Bee.txt'
git commit -q -m 'First commit on Windows 2000'
git log -1 --oneline
git bundle create ../bee.bundle --all 2>bundle.log
git bundle verify ../bee.bundle >verify.log
cd ..
git clone -q project copy
git clone -q bee.bundle restored
test "$(cd project && git rev-parse HEAD)" = "$(cd restored && git rev-parse HEAD)"
diff 'project/Honey Bee.txt' 'copy/Honey Bee.txt'
diff 'project/Honey Bee.txt' 'restored/Honey Bee.txt'
(cd restored && git fsck --full >fsck.log)
echo 'PASS Git local clone and bundle round trip'
tar cf bee.tar 'project/Honey Bee.txt'
gzip -c bee.tar | gzip -dc | diff bee.tar -
bzip2 -c bee.tar | bzip2 -dc | diff bee.tar -
tar xf bee.tar -O | diff 'project/Honey Bee.txt' -
unzip -tq /cygdrive/d/check.zip
echo 'PASS archives'
find project -name '*.txt' -print0 | xargs -0 cat | awk '{print $2}' | grep -x 2000
less 'project/Honey Bee.txt' | diff 'project/Honey Bee.txt' -
echo 'PASS find xargs awk less'
cd /
rm -rf -- "$work"
