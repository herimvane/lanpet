# Builds lanpet for Linux with Docker Desktop: one build per CPU architecture, the ones that are
# not this PC's emulated by QEMU. Each build runs docker/linux/Dockerfile (Debian 10: Qt 5.11,
# glibc 2.28, like UOS 20; the result also runs on Kylin V10, Deepin, newer Debian / Ubuntu) and
# writes to dist\linux\:
#   lanpet-<version>-linux-<arch>.tar.gz   unpack anywhere, ./run.sh
#   lanpet-<version>-linux-<arch>.deb      dpkg -i (or double-click on UOS / Kylin)
#   lanpet-<version>-linux-<arch>-report.txt, -ui.png   checks run inside the container
#
#   .\package-linux.ps1                                   amd64 and arm64
#   .\package-linux.ps1 -Platforms linux/arm64
#   .\package-linux.ps1 -Platforms linux/amd64,linux/arm64,linux/mips64le
#   .\package-linux.ps1 -AptMirror http://mirrors.aliyun.com/debian-archive/debian `
#       -AptSecurityMirror http://mirrors.aliyun.com/debian-archive/debian-security
#
# Needs Docker Desktop running. The first build of each architecture downloads Debian and Qt
# packages (a few hundred MB); later builds reuse the cache. Emulated builds take several minutes.
param(
    [string[]]$Platforms = @("linux/amd64", "linux/arm64"),
    [string]$AptMirror = "",
    [string]$AptSecurityMirror = ""
)
# (not "Stop": docker writes its progress to stderr, which Windows PowerShell would treat as errors)
$ErrorActionPreference = "Continue"
$root = $PSScriptRoot
$out = Join-Path $root "dist\linux"
New-Item -ItemType Directory -Force $out | Out-Null

# Docker Desktop running?
& docker version --format "{{.Server.Version}}" *> $null
if ($LASTEXITCODE) {
    Write-Error "Docker Desktop is not running. Start it and try again."
    exit 1
}

# QEMU for the architectures this PC cannot run itself. Registered every time: Docker Desktop
# loses it when it restarts, while "docker buildx inspect" may still list the platforms.
$need = @()
foreach ($p in $Platforms) {
    $arch = $p.Split("/")[1]
    if ($arch -ne "amd64" -and $arch -ne "386") { $need += $arch }
}
if ($need.Count) {
    Write-Host ("QEMU for: " + ($need -join ", "))
    & docker run --privileged --rm tonistiigi/binfmt --install ($need -join ",") *> $null
    if ($LASTEXITCODE) { Write-Error "Could not register QEMU (docker run tonistiigi/binfmt failed)."; exit 1 }
}

$failed = @()
foreach ($p in $Platforms) {
    $arch = $p.Split("/")[1]
    $dest = Join-Path $out $arch
    if (Test-Path $dest) { Remove-Item $dest -Recurse -Force }
    Write-Host ""
    Write-Host "== $p ==" -ForegroundColor Cyan
    $argv = @("buildx", "build", "--platform", $p, "--file", (Join-Path $root "docker\linux\Dockerfile"),
              "--target", "out", "--output", "type=local,dest=$dest", "--progress", "plain")
    if ($AptMirror) { $argv += @("--build-arg", "APT_MIRROR=$AptMirror") }
    if ($AptSecurityMirror) { $argv += @("--build-arg", "APT_SECURITY_MIRROR=$AptSecurityMirror") }
    $argv += $root
    $start = Get-Date
    & docker @argv 2>&1 | Where-Object { $_ -match "^#\d+ (DONE|ERROR|CACHED)|lanpet |built:|checks:|\[ok\]|\[FAIL\]|tarball:|deb:|ERROR|error:" } |
        ForEach-Object { Write-Host $_ }
    if ($LASTEXITCODE) {
        $failed += $p
        Write-Host "build for $p failed" -ForegroundColor Red
        continue
    }
    Get-ChildItem $dest -File | ForEach-Object { Move-Item $_.FullName $out -Force }
    Remove-Item $dest -Recurse -Force
    Write-Host ("done in {0:N0} s" -f ((Get-Date) - $start).TotalSeconds)
}

Write-Host ""
Get-ChildItem $out -File | Sort-Object Name | ForEach-Object { "{0,-50} {1,8:N1} MB" -f $_.Name, ($_.Length / 1MB) }
if ($failed.Count) {
    Write-Host ("Failed: " + ($failed -join ", ")) -ForegroundColor Red
    exit 1
}
$reports = Get-ChildItem $out -Filter "*-report.txt"
$bad = @($reports | Where-Object { Select-String -Path $_.FullName -Pattern "SOME CHECKS FAILED" -Quiet })
if ($bad.Count) {
    Write-Host ("Checks failed in: " + (($bad | ForEach-Object Name) -join ", ")) -ForegroundColor Red
    exit 2
}
# nothing private, nothing machine-specific, nothing that doesn't belong (tools\audit_package.py)
$version = (Select-String -Path (Join-Path $root "CMakeLists.txt") -Pattern 'project\(lanpet VERSION ([0-9.]+)').Matches[0].Groups[1].Value
$packages = @(Get-ChildItem $out -File | Where-Object { $_.Name -like "lanpet-$version-linux-*" -and ($_.Name -like "*.deb" -or $_.Name -like "*.tar.gz") } | ForEach-Object FullName)
& python (Join-Path $root "tools\audit_package.py") @packages
if ($LASTEXITCODE) {
    Write-Host "A package failed the release check above; fix it before publishing." -ForegroundColor Red
    exit 3
}
Write-Host "All builds and checks passed." -ForegroundColor Green
