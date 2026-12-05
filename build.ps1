# Builds lanpet on Windows with the Qt + MinGW installed under $QtRoot,
# then copies the runtime DLLs next to the exe so it runs on its own.
param(
    [string]$QtRoot = "E:\Qt",
    [string]$QtVersion = "5.15.2",
    [string]$BuildDir = "build"
)
$ErrorActionPreference = "Stop"

$qt    = Join-Path $QtRoot "$QtVersion\mingw81_64"
$mingw = Join-Path $QtRoot "Tools\mingw810_64\bin"
$tools = Join-Path $QtRoot "venv\Scripts"    # cmake + ninja from pip
$env:PATH = "$mingw;$qt\bin;$tools;$env:PATH"

$src   = $PSScriptRoot
$build = Join-Path $src $BuildDir

cmake -S $src -B $build -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qt"
if ($LASTEXITCODE) { exit $LASTEXITCODE }
cmake --build $build
if ($LASTEXITCODE) { exit $LASTEXITCODE }

# Deploy (windeployqt is not part of the base Qt package)
foreach ($dll in "Qt5Core", "Qt5Gui", "Qt5Widgets", "Qt5Network") {
    Copy-Item (Join-Path $qt "bin\$dll.dll") $build -Force
}
foreach ($dll in "libgcc_s_seh-1", "libstdc++-6", "libwinpthread-1") {
    Copy-Item (Join-Path $mingw "$dll.dll") $build -Force
}
foreach ($plugin in "platforms\qwindows", "styles\qwindowsvistastyle") {
    $dest = Join-Path $build (Split-Path $plugin -Parent)
    New-Item -ItemType Directory -Force $dest | Out-Null
    Copy-Item (Join-Path $qt "plugins\$plugin.dll") $dest -Force
}
foreach ($plugin in "imageformats\qjpeg") { # PNG is built in; JPEG in case art comes as .jpg later
    $dest = Join-Path $build (Split-Path $plugin -Parent)
    New-Item -ItemType Directory -Force $dest | Out-Null
    Copy-Item (Join-Path $qt "plugins\$plugin.dll") $dest -Force -ErrorAction SilentlyContinue
}
$sprites = Join-Path $src "sprites"
if (Test-Path $sprites) {
    # one folder per pet pack: its strips and pet.json (not the character reference sheet)
    $destSprites = Join-Path $build "sprites"
    if (Test-Path $destSprites) { Remove-Item $destSprites -Recurse -Force }  # drop removed packs / old flat layout
    New-Item -ItemType Directory -Force $destSprites | Out-Null
    Get-ChildItem $sprites -Directory | ForEach-Object {
        $destPack = Join-Path $destSprites $_.Name
        New-Item -ItemType Directory -Force $destPack | Out-Null
        Get-ChildItem $_.FullName -File |
            Where-Object { ($_.Extension -eq ".png" -or $_.Extension -eq ".json") -and $_.Name -notlike "reference*" -and $_.Name -notlike "check*" } |
            Copy-Item -Destination $destPack
    }
}
# (the window garden was removed in 1.1: clear out its plant art from older builds)
$destGarden = Join-Path $build "garden"
if (Test-Path $destGarden) { Remove-Item $destGarden -Recurse -Force }
Write-Host "Built: $(Join-Path $build 'lanpet.exe')"
