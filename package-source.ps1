# Packs the source for building on UOS / Linux (see docs\UOS-build.md):
#   dist\lanpet-source.tar.gz
# Only what build-linux.sh needs, plus docs and tests; no build folders, no release packages.
$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
$dist = Join-Path $root "dist"
New-Item -ItemType Directory -Force $dist | Out-Null
$out = Join-Path $dist "lanpet-source.tar.gz"
if (Test-Path $out) { Remove-Item $out -Force }

$items = "CHANGELOG.md", "CMakeLists.txt", "README.md", "build-linux.sh", "lanpet.qrc",
         "assets", "docs", "licenses", "sprites", "src", "tests", "third_party", "tools"
foreach ($i in $items) {
    if (-not (Test-Path (Join-Path $root $i))) { Write-Error "missing: $i"; exit 1 }
}
Push-Location $root
try {
    # Windows 10+ ships bsdtar as tar.exe
    # (design sheets, check images and local build/test leftovers stay out)
    & (Join-Path $env:SystemRoot "System32/tar.exe") -czf $out --exclude "__pycache__" --exclude "*.pyc" --exclude "sprites/*/reference*" `
        --exclude "sprites/*/check*" --exclude "sprites/*/preview*" --exclude "*.log" --exclude ".*" @items
    if ($LASTEXITCODE) { exit $LASTEXITCODE }
} finally {
    Pop-Location
}
Write-Host ("Source: {0}  ({1:N1} MB)" -f $out, ((Get-Item $out).Length / 1MB))
# nothing private, nothing machine-specific, nothing that doesn't belong (tools\audit_package.py)
& python (Join-Path $root "tools\audit_package.py") $out
if ($LASTEXITCODE) {
    Write-Error "the source package failed the release check above; fix it before handing it out"
    exit 3
}
