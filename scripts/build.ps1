# Build a keyboard from this repository against a local QMK checkout.
#
# The repository keeps its own keyboard definitions under keyboards/. QMK can
# only compile a keyboard that lives inside its own tree, so this script
# copies the requested keyboard into the QMK checkout, builds it, copies the
# firmware to dist/ and removes the temporary copy again.
#
# Usage:
#   .\scripts\build.ps1
#   .\scripts\build.ps1 -Keyboard charybdis46_lscroll -Keymap vial
#   .\scripts\build.ps1 -QmkHome C:\Code\vial-qmk -MsysRoot C:\qmk_msys
#
# Requirements: a QMK/vial-qmk checkout and an MSYS2 toolchain (QMK MSYS).

[CmdletBinding()]
param(
    [string]$Keyboard = 'charybdis46_lscroll',
    [string]$Keymap   = 'vial',
    [string]$QmkHome  = 'C:\Code\vial-qmk',
    [string]$MsysRoot = 'C:\qmk_msys',
    [switch]$KeepCopy
)

$ErrorActionPreference = 'Stop'

$RepoRoot = Split-Path -Parent $PSScriptRoot
$MsysBash = Join-Path $MsysRoot 'usr\bin\bash.exe'
$SizeExe  = Join-Path $MsysRoot 'mingw64\bin\arm-none-eabi-size.exe'

if (-not (Test-Path $MsysBash)) { throw "MSYS2 bash not found: $MsysBash" }
if (-not (Test-Path $QmkHome)) { throw "QMK checkout not found: $QmkHome" }

$source = Join-Path $RepoRoot "keyboards\$Keyboard"
if (-not (Test-Path $source)) { throw "keyboard not found in this repository: $source" }

$target = Join-Path $QmkHome "keyboards\$Keyboard"
$dist   = Join-Path $RepoRoot 'dist'

# qmk has to run inside the MINGW64 environment.
$env:MSYSTEM = 'MINGW64'
$env:PATH = (Join-Path $MsysRoot 'mingw64\bin') + ';' +
            (Join-Path $MsysRoot 'usr\bin')     + ';' + $env:PATH

function ConvertTo-MsysPath([string]$Path) {
    '/' + $Path.Substring(0, 1).ToLower() + ($Path.Substring(2) -replace '\\', '/')
}

$qmkMsys = ConvertTo-MsysPath $QmkHome

if (Test-Path $target) {
    throw "refusing to overwrite an existing keyboard in the QMK tree: $target"
}

Write-Host "keyboard : $Keyboard"
Write-Host "keymap   : $Keymap"
Write-Host "qmk home : $QmkHome"
Write-Host ''

try {
    Write-Host 'copying keyboard into the QMK tree'
    Copy-Item $source $target -Recurse -Force

    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    & $MsysBash -lc "cd '$qmkMsys' && qmk compile -kb $Keyboard -km $Keymap 2>&1 | tail -6"
    $code = $LASTEXITCODE
    $sw.Stop()

    if ($code -ne 0) { throw "compile failed (exit $code)" }

    $name = ($Keyboard -replace '/', '_') + '_' + $Keymap
    $elf  = Join-Path $QmkHome ".build\$name.elf"
    $uf2  = Join-Path $QmkHome ".build\$name.uf2"

    if (Test-Path $elf) {
        Write-Host ''
        & $SizeExe $elf
    }

    if (-not (Test-Path $uf2)) { throw "compile reported success but $uf2 is missing" }

    New-Item -ItemType Directory -Force -Path $dist | Out-Null
    $out = Join-Path $dist (Split-Path $uf2 -Leaf)
    Copy-Item $uf2 $out -Force

    $hash = (Get-FileHash $out -Algorithm SHA256).Hash
    Write-Host ''
    Write-Host ("OK  {0}s  ->  {1}  ({2:N1} KB)" -f [int]$sw.Elapsed.TotalSeconds, $out, ((Get-Item $out).Length / 1KB))
    Write-Host "sha256: $hash"
} finally {
    if ($KeepCopy) {
        Write-Host "keeping the copy in the QMK tree: $target"
    } elseif (Test-Path $target) {
        Write-Host 'removing the temporary copy'
        Remove-Item $target -Recurse -Force
    }
}
