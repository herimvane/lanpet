# Simulates two computers on one machine: instance A (orange) and instance B (blue), each
# with its own pet. They find each other over the LAN with no configuration; once paired,
# the pets visit each other.
param(
    [switch]$Fast,
    [string]$BuildDir = "build"
)

$exe = Join-Path $PSScriptRoot "$BuildDir\lanpet.exe"
if (-not (Test-Path $exe)) { Write-Error "Run build.ps1 first."; exit 1 }

$extra = @()
if ($Fast) { $extra += "--demo" }

Start-Process $exe -ArgumentList (@("--profile", "demoA", "--name", "A", "--port", "28501",
    "--color", "#f4a259") + $extra)
Start-Process $exe -ArgumentList (@("--profile", "demoB", "--name", "B", "--port", "28502",
    "--color", "#a7adb5") + $extra)
