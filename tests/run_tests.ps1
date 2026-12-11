# Runs the test of this module from a clean checkout (native build, about 30 s;
# `daomai run` of the same file works too but takes many minutes).
# Usage: powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_tests.ps1 [-Daomai path\to\daomai.exe] [-Sha256 dir] [-Yescrypt dir]
# -Sha256 / -Yescrypt: folders of tigr-sha256 (v0.3.0+) and tigr-yescrypt (v0.2.0+), installed or cloned.
param([string]$Daomai = 'daomai', [string]$Sha256 = '', [string]$Yescrypt = '')
$root = Split-Path $PSScriptRoot -Parent
Set-Location $root
$parent = Split-Path $root -Parent
if ($Sha256 -eq '') { $Sha256 = Join-Path $parent 'tigr-sha256' }
if ($Yescrypt -eq '') { $Yescrypt = Join-Path $parent 'tigr-yescrypt' }
$exe = Join-Path ([IO.Path]::GetTempPath()) 'tigr-crypt-test.exe'
& $Daomai build tests/test_crypt.tg --path . --path $Sha256 --path $Yescrypt -o $exe
if ($LASTEXITCODE -ne 0) { Write-Host 'BUILD FAILED'; exit 1 }
& $exe
$code = $LASTEXITCODE
Remove-Item $exe -ErrorAction SilentlyContinue
if ($code -ne 0) { Write-Host 'FAILED'; exit 1 }
Write-Host 'ALL TEST FILES PASSED'