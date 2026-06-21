# Package the Game for Windows 64-bit using Unreal Automation Tool (UAT) and compress the output into a zip file.

# ----- Load variables  -----
. .\vars.ps1

# ----- Ensure output directory exists -----
if (!(Test-Path $ArchivedGameDir)) {
    New-Item -ItemType Directory -Path $ArchivedGameDir | Out-Null
}

# ----- Run Unreal Build Cook Package -----
& $UAT `
    BuildCookRun `
    -project="$Project" `
    -platform=Win64 `
    -clientconfig=Development `
    -build -cook -stage -package -archive `
    -archivedirectory="$ArchivedGameDir" `
    -pak -iostore -compressed -prereqs `
    -nop4 -utf8output

if ($LASTEXITCODE -ne 0) {
    Write-Host "Failed to build, cook, or package the game." -ForegroundColor Red
    exit $LASTEXITCODE
}

# ----- Remove old zip if exists -----
if (Test-Path $ZippedGameFile) {
    Remove-Item $ZippedGameFile -Force
}

# ----- Compress the packaged game using 7-Zip -----
if (!(Test-Path $SevenZip)) {
    Write-Host "7-Zip not found at: $SevenZip" -ForegroundColor Red
    exit 1
}
& $SevenZip a -tzip $ZippedGameFile "$ArchivedGameDir\*" -mx=9 -mmt=on
if ($LASTEXITCODE -ne 0) {
    Write-Host "7-Zip compression failed." -ForegroundColor Red
    exit $LASTEXITCODE
}

# ----- Final logging -----
Write-Host "Build and compression complete!"
Write-Host "Output: $ZippedGameFile"