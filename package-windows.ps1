# Builds lanpet and packs a self-contained Windows release:
#   dist\lanpet-<version>-windows-x64\       (folder)
#   dist\lanpet-<version>-windows-x64.zip    (the same, zipped)
# Only the files needed at run time are included (no CMake/Ninja intermediates).
param([switch]$SkipBuild, [string]$BuildDir = "build")
$ErrorActionPreference = "Stop"

$root  = $PSScriptRoot
$build = Join-Path $root $BuildDir

if (-not $SkipBuild) {
    if (Get-Process lanpet -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$build*" }) {
        Write-Error "lanpet from the build folder is running; quit it first (tray icon -> exit)."
        exit 1
    }
    & (Join-Path $root "build.ps1") -BuildDir $BuildDir
    if ($LASTEXITCODE) { exit $LASTEXITCODE }
}

$version = (Select-String -Path (Join-Path $root "CMakeLists.txt") -Pattern 'project\(lanpet VERSION ([0-9.]+)').Matches[0].Groups[1].Value
$name = "lanpet-$version-windows-x64"
$dist = Join-Path $root "dist"
$out  = Join-Path $dist $name
if (Test-Path $out) { Remove-Item $out -Recurse -Force }
New-Item -ItemType Directory -Force $out | Out-Null

# program, Qt and MinGW runtime, Qt plugins
$files = "lanpet.exe", "Qt5Core.dll", "Qt5Gui.dll", "Qt5Widgets.dll", "Qt5Network.dll",
         "libgcc_s_seh-1.dll", "libstdc++-6.dll", "libwinpthread-1.dll"
foreach ($f in $files) { Copy-Item (Join-Path $build $f) $out }
foreach ($d in "platforms", "styles", "imageformats") {
    Copy-Item (Join-Path $build $d) (Join-Path $out $d) -Recurse
}

# pet packs (build.ps1 already left out the reference sheets)
Copy-Item (Join-Path $build "sprites") (Join-Path $out "sprites") -Recurse

# user guide and a starter for the first computer (file names come from the docs folder
# copy below, so this script itself stays ASCII for Windows PowerShell 5.1)
$guideName   = [string]::Concat([char]0x4F7F, [char]0x7528, [char]0x8BF4, [char]0x660E, ".txt")          # user guide
$starterName = [string]::Concat([char]0x542F, [char]0x52A8, [char]0x5E76, [char]0x53EC, [char]0x5524,
                                [char]0x5BA0, [char]0x7269, ".bat")                                       # start + summon pet
Copy-Item (Join-Path $root "docs\windows-readme.txt") (Join-Path $out $guideName)
Copy-Item (Join-Path $root "licenses") (Join-Path $out "licenses") -Recurse  # Qt (LGPL), GCC runtime, Monocypher, Geist
Copy-Item (Join-Path $root "CHANGELOG.md") (Join-Path $out "CHANGELOG.txt")
Copy-Item (Join-Path $root "docs\ai-pet-brief.md") (Join-Path $out "ai-pet-brief.md")  # make a new pet with an AI: send this one file
Set-Content -Path (Join-Path $out $starterName) -Encoding Ascii -Value @(
    "@echo off",
    "rem Start lanpet (every computer has its own pet).",
    "cd /d %~dp0",
    "start """" lanpet.exe"
)

$zip = "$out.zip"
if (Test-Path $zip) { Remove-Item $zip -Force }
Compress-Archive -Path $out -DestinationPath $zip -CompressionLevel Optimal

$size = (Get-ChildItem $out -Recurse -File | Measure-Object Length -Sum).Sum
Write-Host ("Folder: {0}  ({1:N1} MB, {2} files)" -f $out, ($size / 1MB), (Get-ChildItem $out -Recurse -File).Count)
Write-Host ("Zip:    {0}  ({1:N1} MB)" -f $zip, ((Get-Item $zip).Length / 1MB))

# nothing private, nothing machine-specific, nothing that doesn't belong (tools\audit_package.py)
& python (Join-Path $root "tools\audit_package.py") $zip
if ($LASTEXITCODE) {
    Write-Error "the package failed the release check above; fix it before publishing"
    exit 3
}
