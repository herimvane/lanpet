#!/bin/sh
# Install a lanpet .deb on a clean system and run it (see package-linux.ps1 -InstallTest).
#   $1 the .deb   $2 apt sources line(s) for this system (empty: keep the image's)
set -e
DEB=$1
if [ -n "${2:-}" ]; then
    printf '%b\n' "$2" > /etc/apt/sources.list
    rm -f /etc/apt/sources.list.d/*
fi
printf 'Acquire::Retries "5";\n' > /etc/apt/apt.conf.d/80retries
. /etc/os-release
echo "== $PRETTY_NAME ($(dpkg --print-architecture))"
apt-get -o Acquire::Check-Valid-Until=false update > /tmp/update.log 2>&1 || { tail -n 20 /tmp/update.log; exit 1; }
DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends "$DEB" > /tmp/install.log 2>&1 \
    || { tail -n 30 /tmp/install.log; exit 1; }
echo "installed: $(dpkg -s lanpet | awk '/^Version:/ {print $2}'), Qt $(dpkg -s libqt5core5a | awk '/^Version:/ {print $2}')"
export QT_QPA_PLATFORM=offscreen
echo "lanpet --version: $(lanpet --version)"
/opt/lanpet/lanpet --check-pet /opt/lanpet/sprites/xiaoju > /dev/null && echo "pet pack: ok"
/opt/lanpet/lanpet --diagnose > /tmp/diag.txt 2>&1 || true
echo "diagnose: $(grep -c '\[OK\]' /tmp/diag.txt) ok, failed: $(grep '\[FAIL\]' /tmp/diag.txt | sed 's/^ *//' | tr '\n' ';')"
grep -q '签名（固定测试值）' /tmp/diag.txt && grep '签名（固定测试值）' /tmp/diag.txt | grep -q OK && echo "signature test value: ok"
[ -f /usr/share/applications/lanpet.desktop ] && [ -f /usr/share/icons/hicolor/128x128/apps/lanpet.png ] && echo "menu entry and icon: ok"
