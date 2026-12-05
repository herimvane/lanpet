# 在 Windows 上用 Docker 构建 Linux 版（UOS、麒麟等，多种 CPU）

不用 Linux 电脑，在 Windows 上用 Docker Desktop 一次构建出 x86（amd64）、ARM（arm64）等架构的 Linux 版。别的 CPU 由 QEMU 模拟运行，所以比本机构建慢，但结果和在那种 CPU 的真机上编译的一样。

## 构建出来能在哪里用

在 **Debian 10（buster）** 容器里编译：Qt 5.11.3、glibc 2.28，和统信 UOS 20 一样。按"系统里最老的 Qt 和 glibc"编译的程序，在更新的系统上也能运行，所以同一个包适用于：

| 系统 | 基础 | Qt | glibc |
|---|---|---|---|
| 统信 UOS 20 / Deepin 20 | Debian 10 | 5.11 | 2.28 |
| 银河麒麟 V10、优麒麟 | Ubuntu 20.04 | 5.12 | 2.31 |
| Debian 11/12、Ubuntu 20.04 及以后 | — | 5.15 | 2.31+ |

程序用系统自带的 Qt 5（不打包 Qt），所以 Qt 低于 5.11、glibc 低于 2.28 的老系统不行。CPU 架构要对上：x86 电脑用 amd64，飞腾、鲲鹏、麒麟 990 等 ARM 电脑用 arm64，龙芯 3A4000 以前的 MIPS 电脑用 mips64el。龙芯 LoongArch（3A5000 以后）Debian 10 不支持，暂时没有。

## 准备

1. 安装并打开 [Docker Desktop](https://www.docker.com/products/docker-desktop/)（用 WSL 2 后端）。
2. 第一次构建时脚本会自动为别的 CPU 注册 QEMU 模拟器（`docker run --privileged --rm tonistiigi/binfmt --install arm64,...`）。Docker Desktop 重启后注册会丢，脚本每次都会检查，丢了就重新注册。

## 构建

```powershell
.\package-linux.ps1                                                  # amd64 和 arm64
.\package-linux.ps1 -Platforms linux/arm64                           # 只要 arm64
.\package-linux.ps1 -Platforms linux/amd64,linux/arm64,linux/mips64le
```

第一次每种架构要下载 Debian 和 Qt 的软件包（几百 MB），之后用缓存。amd64 几分钟；arm64、mips64el 是模拟运行，要十几到几十分钟。

国内从 archive.debian.org 下载又慢又容易断，建议换成国内的 Debian 存档镜像（阿里云、华为云 `repo.huaweicloud.com`、腾讯云 `mirrors.cloud.tencent.com` 都有，路径一样；清华源没有存档）。两个地址分别是 Debian 10 主仓库和安全更新：

```powershell
.\package-linux.ps1 -AptMirror http://mirrors.aliyun.com/debian-archive/debian -AptSecurityMirror http://mirrors.aliyun.com/debian-archive/debian-security
```

## 结果

都在 `dist\linux\`，每种架构这几个文件：

| 文件 | 用途 |
|---|---|
| `lanpet-<版本>-linux-<架构>.deb` | 安装包：`sudo dpkg -i 文件.deb`（缺依赖时再 `sudo apt-get -f install`），UOS、麒麟上也可以双击安装。装到 `/opt/lanpet`，开始菜单里叫"局域网桌宠"，命令行 `lanpet` |
| `lanpet-<版本>-linux-<架构>.tar.gz` | 免安装：解压后运行 `./run.sh`（系统要有 Qt 5 运行库） |
| `...-report.txt` | 容器里的检查结果：编译警告、版本、四个宠物包、界面渲染、加密和签名测试向量、依赖的库 |
| `...-ui*.png` | 在这种 CPU 上渲染的全部弹窗、菜单、通知、图标（用的是 Qt 5.11，和 UOS 一样，可以直接看界面在 UOS 上会不会乱） |

容器里没有屏幕，所以检查用 `QT_QPA_PLATFORM=offscreen`：显示、托盘、网络端口几项要到真机上用 `lanpet --diagnose` 看。加密和签名的测试向量在每种 CPU 上都必须一样，不一样说明这种 CPU 上的电脑和别的电脑互不认识，报告里会写 FAIL，脚本以非零退出。

## 装上试一试（可选）

在干净的系统里装 .deb、运行自检，确认依赖写对了、在更新的 Qt 上也能跑。下面用 Debian 10 代表 UOS 20（Qt 5.11），Ubuntu 20.04 代表银河麒麟 V10（Qt 5.12）：

```powershell
docker run --rm -v "${PWD}\dist\linux:/d" -v "${PWD}\docker\linux:/s" debian:buster sh /s/install-test.sh /d/lanpet-<版本>-linux-amd64.deb "deb http://mirrors.aliyun.com/debian-archive/debian buster main\ndeb http://mirrors.aliyun.com/debian-archive/debian-security buster/updates main"
docker run --rm -v "${PWD}\dist\linux:/d" -v "${PWD}\docker\linux:/s" ubuntu:20.04 sh /s/install-test.sh /d/lanpet-<版本>-linux-amd64.deb "deb http://mirrors.aliyun.com/ubuntu focal main universe\ndeb http://mirrors.aliyun.com/ubuntu focal-updates main universe"
```

0.13.3 的结果：两个系统都能自动装好依赖并运行；自检只有"系统托盘"一项不过（容器里没有桌面），签名测试值一致。arm64 的包加 `--platform linux/arm64` 同样能测（模拟运行，慢一些）。

## 文件

- `docker/linux/Dockerfile`：Debian 10 + 编译工具 + Qt 5 开发包；`--target out` 只把结果导出来。
- `docker/linux/build-in-container.sh`：容器里编译、检查、打 tar.gz 和 .deb。
- `package-linux.ps1`：在 Windows 上依次构建每种架构，结果放到 `dist\linux\`。
- `docker/linux/install-test.sh`：在干净的系统里装 .deb 并自检（见上一节）。
- 仓库根目录的 `.dockerignore`：构建目录、发布包、宣传素材不进 Docker。

在 Linux 真机上直接编译（不用 Docker）仍然可以用 `build-linux.sh`，见 [UOS-build.md](UOS-build.md)。
