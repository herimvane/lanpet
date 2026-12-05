#!/usr/bin/env bash
# 在 Linux（统信 UOS / Deepin / Debian / Ubuntu）上编译 lanpet。
#
# 用法：
#   bash build-linux.sh                 检查环境和依赖 -> 编译 -> 自检 -> 打包
#   bash build-linux.sh --install-deps  先用 apt 安装缺少的依赖（会要求输入 sudo 密码）
#
# 所有输出都会同时写进 build-linux/report.txt，出问题时把这个文件发回来即可。

set -u
cd "$(dirname "$0")"

BUILD=build-linux
REPORT="$BUILD/report.txt"
INSTALL_DEPS=0
[ "${1:-}" = "--install-deps" ] && INSTALL_DEPS=1

mkdir -p "$BUILD"
: > "$REPORT"
say()     { echo "$*" | tee -a "$REPORT"; }
section() { say ""; say "== $* =="; }
fail()    { say ""; say "!! $*"; say "!! 请把 $(pwd)/$REPORT 发回来"; exit 1; }

say "lanpet Linux 构建  $(date '+%F %T')"

# ---------------------------------------------------------------------------
section "环境"
say "CPU 架构: $(uname -m)    内核: $(uname -r)"
if [ -f /etc/os-version ]; then          # UOS / Deepin 专有
    say "--- /etc/os-version"
    tee -a "$REPORT" < /etc/os-version
fi
[ -f /etc/os-release ] && say "发行版: $(. /etc/os-release; echo "$PRETTY_NAME")"
say "会话: XDG_SESSION_TYPE=${XDG_SESSION_TYPE:-?}  XDG_CURRENT_DESKTOP=${XDG_CURRENT_DESKTOP:-?}"
if command -v dbus-send >/dev/null 2>&1; then
    WM=$(dbus-send --session --print-reply --dest=com.deepin.wm /com/deepin/wm \
         org.freedesktop.DBus.Properties.Get string:com.deepin.wm string:compositingEnabled 2>/dev/null \
         | grep -o 'boolean [a-z]*' | awk '{print $2}')
    case "$WM" in
        true)  say "深度窗口特效: 开启（透明窗口正常）" ;;
        false) say "深度窗口特效: 关闭（普通模式，桌宠会用轮廓裁剪代替半透明）" ;;
        *)     say "深度窗口特效: 未检测到（不是深度桌面也没关系）" ;;
    esac
fi
say "内存: $(free -h 2>/dev/null | awk '/^Mem/ {print $2 " 总计, " $7 " 可用"}')"

# ---------------------------------------------------------------------------
section "依赖"
# Only what is needed: a C/C++ compiler, make, CMake and Qt 5 development files. (Not
# build-essential: on UOS it pins exact g++ versions and often cannot be installed.)
PKGS="g++ make cmake qtbase5-dev qtbase5-dev-tools"
MISSING=""
for p in $PKGS; do
    if dpkg -s "$p" >/dev/null 2>&1; then
        say "  [有] $p $(dpkg -s "$p" 2>/dev/null | awk '/^Version:/ {print $2}')"
    elif [ "$p" = "g++" ] && command -v g++ >/dev/null 2>&1; then
        say "  [有] g++ $(g++ -dumpfullversion -dumpversion 2>/dev/null)（不是 apt 的 g++ 包，也可以用）"
    else
        say "  [缺] $p"
        MISSING="$MISSING $p"
    fi
done

# Why apt refuses: versions available vs installed for the compiler packages, and the
# solver's own explanation. Goes into the report so it can be sent back.
explain_apt() {
    section "apt 诊断"
    say "--- 软件源"
    grep -hv '^\s*#' /etc/apt/sources.list /etc/apt/sources.list.d/*.list /etc/apt/sources.list.d/*.sources 2>/dev/null | grep -v '^\s*$' | tee -a "$REPORT"
    say "--- 版本（已装 / 可装）"
    GCCV=$(gcc -dumpversion 2>/dev/null | cut -d. -f1)
    apt-cache policy g++ gcc cpp "g++-$GCCV" "gcc-$GCCV" "cpp-$GCCV" "libstdc++-$GCCV-dev" "libgcc-$GCCV-dev" \
        libc6-dev make cmake qtbase5-dev 2>&1 | tee -a "$REPORT"
    say "--- 模拟安装"
    apt-get install -s $MISSING 2>&1 | tail -n 25 | tee -a "$REPORT"
    say "--- held 的包"
    apt-mark showhold 2>&1 | tee -a "$REPORT"
}

if [ -n "$MISSING" ]; then
    if [ $INSTALL_DEPS -eq 1 ]; then
        say "正在安装:$MISSING"
        sudo apt-get update 2>&1 | tail -n 3 | tee -a "$REPORT"
        sudo apt-get install -y $MISSING 2>&1 | tail -n 15 | tee -a "$REPORT"
        if [ "${PIPESTATUS[0]}" -ne 0 ]; then
            explain_apt
            say ""
            say "依赖装不上（多半是系统里已装的 gcc 版本和软件源里的 g++ 对不上）。"
            say "请把 $(pwd)/$REPORT 发回来，里面的\"apt 诊断\"一节写了原因。"
            exit 1
        fi
    else
        say ""
        say "缺少依赖。请运行下面这条命令安装（需要 sudo 密码），或者直接运行 bash build-linux.sh --install-deps："
        say "  sudo apt-get update && sudo apt-get install -y$MISSING"
        say "如果提示\"有未满足的依赖关系\"，运行 bash build-linux.sh --install-deps，它会把原因写进报告。"
        exit 1
    fi
fi

for c in cmake g++ gcc; do
    command -v "$c" >/dev/null 2>&1 || fail "找不到 $c"
done
CMAKE_VER=$(cmake --version | head -n 1 | awk '{print $3}')
say "cmake $CMAKE_VER    g++ $(g++ -dumpfullversion -dumpversion)"
if [ "$(printf '%s\n' 3.13 "$CMAKE_VER" | sort -V | head -n 1)" != "3.13" ]; then
    fail "cmake 版本太老（需要 3.13 以上）"
fi
QMAKE=$(command -v qmake || command -v qmake-qt5 || true)
if [ -n "$QMAKE" ]; then
    QT_VER=$("$QMAKE" -query QT_VERSION 2>/dev/null)
    say "Qt $QT_VER  ($QMAKE)"
    if [ "$(printf '%s\n' 5.11 "$QT_VER" | sort -V | head -n 1)" != "5.11" ]; then
        say "  注意：Qt 低于 5.11，可能编译不过，请把报告发回来"
    fi
fi

# ---------------------------------------------------------------------------
section "编译"
GEN=""
command -v ninja >/dev/null 2>&1 && GEN="-G Ninja"
cmake -S . -B "$BUILD" $GEN -DCMAKE_BUILD_TYPE=Release > "$BUILD/configure.log" 2>&1
if [ $? -ne 0 ]; then
    tail -n 40 "$BUILD/configure.log" | tee -a "$REPORT"
    fail "cmake 配置失败"
fi
JOBS=$(nproc 2>/dev/null || echo 2)
say "并行任务数: $JOBS"
cmake --build "$BUILD" -- -j"$JOBS" > "$BUILD/build.log" 2>&1
STATUS=$?
grep -E "warning:|error:" "$BUILD/build.log" | head -n 40 | tee -a "$REPORT"
if [ $STATUS -ne 0 ]; then
    tail -n 40 "$BUILD/build.log" | tee -a "$REPORT"
    fail "编译失败"
fi
say "编译成功: $BUILD/lanpet  ($(du -h "$BUILD/lanpet" | cut -f1))"

rm -rf "$BUILD/sprites"
mkdir -p "$BUILD/sprites"
for pack in sprites/*/; do                     # 每个宠物包一个文件夹：序列帧 + pet.json
    name=$(basename "$pack")
    mkdir -p "$BUILD/sprites/$name"
    cp "$pack"*.png "$pack"*.json "$BUILD/sprites/$name/" 2>/dev/null
    rm -f "$BUILD/sprites/$name"/reference*.png "$BUILD/sprites/$name"/check*.png
done
say "已复制宠物包: $(ls "$BUILD/sprites" | wc -l) 个"

# ---------------------------------------------------------------------------
section "自检"
# 桌宠需要自己摆放窗口，Wayland 不允许，所以在 Wayland 会话里改走 XWayland。
RUN_ENV=""
[ "${XDG_SESSION_TYPE:-}" = "wayland" ] && RUN_ENV="QT_QPA_PLATFORM=xcb"
env $RUN_ENV "$BUILD/lanpet" --diagnose 2>&1 | tee -a "$REPORT"
DIAG=${PIPESTATUS[0]}
if [ "$DIAG" -eq 126 ] || [ "$DIAG" -eq 127 ]; then
    say "程序无法运行。UOS 专业版默认只允许运行签过名的程序："
    say "  控制中心 -> 通用 -> 开发者模式 -> 进入开发者模式，然后重新运行本脚本"
fi

# ---------------------------------------------------------------------------
section "打包"
DIST="dist/lanpet-linux-$(uname -m)"
rm -rf "$DIST"
mkdir -p "$DIST"
cp "$BUILD/lanpet" "$DIST/"
cp -r "$BUILD/sprites" "$DIST/"
cp -r licenses "$DIST/licenses"   # third-party notices: Qt (LGPL), Monocypher, Geist font
cat > "$DIST/run.sh" <<'EOF'
#!/usr/bin/env bash
# 启动 lanpet。在 Wayland 会话里改走 XWayland（桌宠需要自己摆放窗口）。
cd "$(dirname "$0")"
if [ "${XDG_SESSION_TYPE:-}" = "wayland" ]; then
    export QT_QPA_PLATFORM=xcb
fi
exec ./lanpet "$@"
EOF
chmod +x "$DIST/run.sh" "$DIST/lanpet"
tar -czf "$DIST.tar.gz" -C dist "$(basename "$DIST")"
say "已打包: $DIST.tar.gz"
say "（这个包依赖系统自带的 Qt5，只能在同类系统上直接运行）"

section "完成"
say "启动桌宠:   $DIST/run.sh"
say "完整报告:   $(pwd)/$REPORT"
if [ "${DIAG:-1}" -ne 0 ]; then
    say "自检有未通过的项目，请把报告发回来。"
fi
