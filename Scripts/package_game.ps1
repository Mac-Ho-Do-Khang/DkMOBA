<#
.SYNOPSIS
    Packages the DkMOBA game client for Windows 64-bit and compresses it into a zip archive.

.DESCRIPTION
    1. Runs UAT BuildCookRun to build, cook, stage, package, and archive the Win64 client.
    2. Compresses the UAT output directory into a single zip file using 7-Zip.

.PARAMETER Clean
    Forces a full, cache-free rebuild by passing -clean to UAT, which wipes the client's
    build products before compiling instead of reusing cached ones.

.OUTPUTS
    $GameZipFile  - compressed zip archive of the packaged game client.
#>

param(
    [switch]$Clean
)

Write-Host ""
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host "  PACKAGE GAME CLIENT  (Win64 / Development)"               -ForegroundColor Cyan
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host ""

# ----- Load variables -----
. .\config.ps1

# ----- Ensure output directory exists -----
Write-Host "[1/3] Preparing output directory: $GamePackageDir" -ForegroundColor Yellow
if (!(Test-Path $GamePackageDir)) {
    New-Item -ItemType Directory -Path $GamePackageDir | Out-Null
}

# ----- Build, cook, and package the game client via UAT -----
# Produces a staged, packaged Win64 client using pak + iostore + compressed content.
Write-Host "[2/3] Running UAT BuildCookRun for Win64 client..." -ForegroundColor Yellow

$UATArgs = @(
    'BuildCookRun',
    "-project=$ProjectFile",
    '-platform=Win64',
    '-clientconfig=Development',
    '-build', '-cook', '-stage', '-package', '-archive',
    "-archivedirectory=$GamePackageDir",
    '-pak', '-iostore', '-compressed', '-prereqs',
    '-nop4', '-utf8output'
)

# When requested, -clean makes UAT delete existing build products first so nothing is reused from cache.
if ($Clean) {
    Write-Host "[2/3] Clean build requested: forcing a full, cache-free rebuild." -ForegroundColor Yellow
    $UATArgs += '-clean'
}

& $UAT @UATArgs

if ($LASTEXITCODE -ne 0) {
    Write-Host "[2/3] FAILED: UAT build/cook/package step failed." -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host "[2/3] UAT build/cook/package complete." -ForegroundColor Green

# ----- Compress the packaged game using 7-Zip -----
# Removes any existing zip first, then creates a max-compression archive of the output.
Write-Host "[3/3] Compressing game package with 7-Zip -> $GameZipFile" -ForegroundColor Yellow
if (!(Test-Path $SevenZip)) {
    Write-Host "[3/3] FAILED: 7-Zip not found at: $SevenZip" -ForegroundColor Red
    exit 1
}
if (Test-Path $GameZipFile) {
    Remove-Item $GameZipFile -Force
}
& $SevenZip a -tzip $GameZipFile "$GamePackageDir\*" -mx=9 -mmt=on
if ($LASTEXITCODE -ne 0) {
    Write-Host "[3/3] FAILED: 7-Zip compression failed." -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host "[3/3] Compression complete." -ForegroundColor Green

Write-Host ""
Write-Host "------------------------------------------------------------" -ForegroundColor Cyan
Write-Host "  PACKAGE GAME CLIENT DONE" -ForegroundColor Cyan
Write-Host "  Output: $GameZipFile" -ForegroundColor Cyan
Write-Host "------------------------------------------------------------" -ForegroundColor Cyan
Write-Host ""
