<#
.SYNOPSIS
    Packages the DkMOBA dedicated server for Linux and archives it locally.

.DESCRIPTION
    1. Verifies (and optionally installs) the Linux cross-compilation SDK via UAT Turnkey.
    2. Runs UAT BuildCookRun to build, cook, stage, package, and archive the Linux server target.

.PARAMETER Clean
    Forces a full, cache-free rebuild by passing -clean to UAT, which wipes the server's
    build products before compiling instead of reusing cached ones.

.OUTPUTS
    $ServerPackageDir  - directory containing the archived Linux dedicated server.
#>

param(
    [switch]$Clean
)

Write-Host ""
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host "  PACKAGE DEDICATED SERVER  (Linux / Development)"          -ForegroundColor Cyan
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host ""

# ----- Load variables -----
. .\config.ps1

# ----- Ensure output directory exists -----
Write-Host "[1/3] Preparing output directory: $ServerPackageDir" -ForegroundColor Yellow
if (!(Test-Path $ServerPackageDir)) {
    New-Item -ItemType Directory -Path $ServerPackageDir | Out-Null
}

# ----- Verify Linux cross-compilation SDK via Turnkey -----
# Turnkey checks whether the required Linux SDK is installed and downloads it if not.
Write-Host "[2/3] Verifying Linux SDK via UAT Turnkey..." -ForegroundColor Yellow
& $UAT `
    Turnkey -command=VerifySdk -platform=Linux -UpdateIfNeeded `
    -project="$ProjectFile"

if ($LASTEXITCODE -ne 0) {
    Write-Host "[2/3] FAILED: Linux SDK verification failed." -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host "[2/3] Linux SDK verified." -ForegroundColor Green

# ----- Build, cook, and package the dedicated server via UAT -----
# Targets the DkMOBAServer target (server-only, no client), cross-compiled for Linux.
# -nocompile* flags skip re-compiling UAT/editor tooling since they are already up to date.
Write-Host "[3/3] Running UAT BuildCookRun for Linux dedicated server..." -ForegroundColor Yellow

$UATArgs = @(
    'BuildCookRun',
    "-project=$ProjectFile", '-target=DkMOBAServer', "-unrealexe=$UnrealEditorCmd",
    '-platform=Linux', '-server', '-noclient', '-serverconfig=Development',
    '-build', '-cook', '-stage', '-package', '-archive',
    "-archivedirectory=$ServerPackageDir",
    '-pak', '-iostore', '-compressed', '-prereqs',
    '-nop4', '-utf8output',
    '-nocompile', '-nocompileuat', '-nocompileeditor', '-skipbuildeditor'
)

# When requested, -clean makes UAT delete the server's existing build products first so nothing is reused from cache.
if ($Clean) {
    Write-Host "[3/3] Clean build requested: forcing a full, cache-free rebuild." -ForegroundColor Yellow
    $UATArgs += '-clean'
}

& $UAT @UATArgs

if ($LASTEXITCODE -ne 0) {
    Write-Host "[3/3] FAILED: UAT build/cook/package step failed." -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host "[3/3] UAT build/cook/package complete." -ForegroundColor Green

Write-Host ""
Write-Host "------------------------------------------------------------" -ForegroundColor Cyan
Write-Host "  PACKAGE DEDICATED SERVER DONE" -ForegroundColor Cyan
Write-Host "  Output: $ServerPackageDir" -ForegroundColor Cyan
Write-Host "------------------------------------------------------------" -ForegroundColor Cyan
Write-Host ""
