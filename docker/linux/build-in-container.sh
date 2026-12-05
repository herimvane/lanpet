#!/usr/bin/env bash
# Runs inside docker/linux/Dockerfile: build lanpet for this container's CPU, check it, and put
# a tarball and a .deb into the folder given as $1 (default /out). See package-linux.ps1.
set -euo pipefail
OUT=${1:-/out}
cd "$(dirname "$0")/../.."
SRC=$(pwd)
VERSION=$(sed -n 's/^project(lanpet VERSION \([0-9.]*\).*/\1/p' CMakeLists.txt)
ARCH=$(dpkg --print-architecture)   # amd64, arm64, mips64el ...
NAME="lanpet-$VERSION-linux-$ARCH"
mkdir -p "$OUT"
REPORT="$OUT/$NAME-report.txt"
: > "$REPORT"
say() { echo "$*" | tee -a "$REPORT"; }

say "lanpet $VERSION for $ARCH  ($(uname -m), $(. /etc/os-release; echo "$PRETTY_NAME"))"
say "Qt $(dpkg -s qtbase5-dev | awk '/^Version:/ {print $2}'), glibc $(ldd --version | head -n1 | awk '{print $NF}'), g++ $(g++ -dumpfullversion)"

# ---------------------------------------------------------------- build
cmake -S . -B /build -G Ninja -DCMAKE_BUILD_TYPE=Release > /tmp/configure.log 2>&1 || { cat /tmp/configure.log; exit 1; }
cmake --build /build > /tmp/build.log 2>&1 || { tail -n 60 /tmp/build.log; exit 1; }
WARN=$(grep -c "warning:" /tmp/build.log || true)
say "built: $(file -b /build/lanpet | cut -d, -f1-2)   compiler warnings: $WARN"
grep "warning:" /tmp/build.log | head -n 20 | tee -a "$REPORT" || true

# ---------------------------------------------------------------- the program folder
APP=/tmp/app
rm -rf "$APP" && mkdir -p "$APP/sprites"
cp /build/lanpet "$APP/"
strip "$APP/lanpet"
for pack in sprites/*/; do                 # pet packs, without the reference sheets
    name=$(basename "$pack")
    mkdir -p "$APP/sprites/$name"
    cp "$pack"*.png "$pack"*.json "$APP/sprites/$name/"
    rm -f "$APP/sprites/$name"/reference*.png "$APP/sprites/$name"/check*.png
done
cp -r licenses "$APP/licenses"
cp CHANGELOG.md "$APP/CHANGELOG.md"
cat > "$APP/run.sh" <<'EOF'
#!/usr/bin/env bash
# Start lanpet. In a Wayland session it goes through XWayland (the pet places its own windows).
cd "$(dirname "$(readlink -f "$0")")"
if [ "${XDG_SESSION_TYPE:-}" = "wayland" ]; then
    export QT_QPA_PLATFORM=xcb
fi
exec ./lanpet "$@"
EOF
# (files copied in from Windows all look executable): data 644, folders and programs 755
find "$APP" -type d -exec chmod 755 {} +
find "$APP" -type f -exec chmod 644 {} +
chmod 755 "$APP/run.sh" "$APP/lanpet"

# ---------------------------------------------------------------- checks (no display: offscreen)
export QT_QPA_PLATFORM=offscreen
CHECK_FAIL=0
check() { # name, command...
    local name=$1; shift
    if "$@" >> /tmp/check.log 2>&1; then say "  [ok]   $name"; else say "  [FAIL] $name"; CHECK_FAIL=1; fi
}
say "checks:"
check "version $VERSION" sh -c "'$APP/lanpet' --version | grep -q 'lanpet $VERSION'"
for pack in "$APP"/sprites/*/; do
    check "pet pack $(basename "$pack")" "$APP/lanpet" --check-pet "$pack"
done
check "render the dialogs (--render-ui)" "$APP/lanpet" --render-ui "$OUT/$NAME-ui.png"
check "render the icon" "$APP/lanpet" --render-icon /tmp/lanpet.png
# --diagnose: without a display the screen/tray items fail; the crypto test vectors must pass
"$APP/lanpet" --diagnose > /tmp/diagnose.txt 2>&1 || true
CRYPTO_OK=$(grep '\[OK\]' /tmp/diagnose.txt | grep -c '\(X25519\|BLAKE2b\|解密\|密文\|随机数\|签名\)' || true)
CRYPTO_FAIL=$(grep '\[FAIL\]' /tmp/diagnose.txt | grep -c '\(X25519\|BLAKE2b\|解密\|密文\|随机数\|签名\)' || true)
# 8 items: X25519 x2, BLAKE2b, decrypt, tampered, random, signature x2
if [ "$CRYPTO_FAIL" -eq 0 ] && [ "$CRYPTO_OK" -ge 8 ]; then say "  [ok]   crypto test vectors ($CRYPTO_OK)"; else say "  [FAIL] crypto test vectors"; CHECK_FAIL=1; fi
{ echo "--- lanpet --diagnose (offscreen; display and tray items cannot pass here)"; cat /tmp/diagnose.txt; } >> "$REPORT"
{ echo "--- shared libraries"; ldd "$APP/lanpet"; } >> "$REPORT"

# ---------------------------------------------------------------- tarball (unpack anywhere, ./run.sh)
rm -rf "/tmp/$NAME" && cp -r "$APP" "/tmp/$NAME"
tar -czf "$OUT/$NAME.tar.gz" -C /tmp "$NAME"
say "tarball: $NAME.tar.gz ($(du -h "$OUT/$NAME.tar.gz" | cut -f1))"

# ---------------------------------------------------------------- .deb (dpkg -i, or double-click on UOS / Kylin)
DEB=/tmp/deb
rm -rf "$DEB" && mkdir -p "$DEB/DEBIAN" "$DEB/opt" "$DEB/usr/bin" "$DEB/usr/share/applications" \
    "$DEB/usr/share/icons/hicolor/128x128/apps"
cp -r "$APP" "$DEB/opt/lanpet"
cat > "$DEB/usr/bin/lanpet" <<'EOF'
#!/bin/sh
exec /opt/lanpet/run.sh "$@"
EOF
chmod 755 "$DEB/usr/bin/lanpet"
[ -f /tmp/lanpet.png ] && cp /tmp/lanpet.png "$DEB/usr/share/icons/hicolor/128x128/apps/lanpet.png"
cat > "$DEB/usr/share/applications/lanpet.desktop" <<'EOF'
[Desktop Entry]
Type=Application
Name=lanpet
Name[zh_CN]=局域网桌宠
Comment=A desktop pet that visits the computers of your group
Comment[zh_CN]=会去组里别的电脑串门的桌面宠物
Exec=lanpet
Icon=lanpet
Terminal=false
Categories=Utility;
StartupNotify=false
EOF
SIZE=$(du -sk "$DEB/opt" | cut -f1)
cat > "$DEB/DEBIAN/control" <<EOF
Package: lanpet
Version: $VERSION
Architecture: $ARCH
Maintainer: lanpet
Installed-Size: $SIZE
Depends: libc6 (>= 2.28), libstdc++6 (>= 8), libqt5core5a (>= 5.11), libqt5gui5 (>= 5.11), libqt5widgets5 (>= 5.11), libqt5network5 (>= 5.11), libx11-6
Section: utils
Priority: optional
Homepage: https://lanpet.pages.dev
Description: LAN desktop pet
 Every computer has its own pet; it visits the other computers of its group,
 carries notes and files, and splits into clones to broadcast and ask everyone.
EOF
find "$DEB" -type d -exec chmod 755 {} +
dpkg-deb --root-owner-group --build "$DEB" "$OUT/${NAME}.deb" > /dev/null 2>&1 \
    || dpkg-deb --build "$DEB" "$OUT/${NAME}.deb" > /dev/null
say "deb: ${NAME}.deb ($(du -h "$OUT/${NAME}.deb" | cut -f1))"
say "deb depends: $(dpkg-deb -f "$OUT/${NAME}.deb" Depends)"

if [ "$CHECK_FAIL" -ne 0 ]; then
    say "SOME CHECKS FAILED, see $NAME-report.txt"
    cat /tmp/check.log >> "$REPORT"
fi
