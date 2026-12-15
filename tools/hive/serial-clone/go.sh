set -eo pipefail
export GIT_PAGER=cat LC_ALL=C
cd /home
mkdir -p hbtemplates
export GIT_TEMPLATE_DIR=/home/hbtemplates
git --version
export GIT_SSH=/cygdrive/d/bridge.exe
echo "GitHub via COM1 and Dell HTTPS relay"
git clone -b main github.com:HoneyBadgerUniverseLLC/Time_Warp_2000.git Time_Warp_2000
cd Time_Warp_2000
git fsck --full
git rev-parse HEAD
test "$(git rev-parse HEAD)" = d48211449da5fad36f29e34ceb41e7206950a07e
git ls-files | wc -l
git status --short
git log -1 --oneline
