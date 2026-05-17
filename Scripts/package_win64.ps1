# Paths
$UAT = "D:\UnrealEngine\Engine\Build\BatchFiles\RunUAT.bat"
$Project = "D:\UE\DkMOBA\DkMOBA.uproject"
$ArchiveDir = "D:\UE\DkMOBA\Saved\Game"
$ZipOutput = "D:\UE\DkMOBA\Game.zip"
$SevenZip = "D:\7-Zip\7z.exe"

# Ensure output directory exists
if (!(Test-Path $ArchiveDir)) {
    New-Item -ItemType Directory -Path $ArchiveDir | Out-Null
}

# Run Unreal Build Cook Package
& $UAT `
    BuildCookRun `
    -project="$Project" `
    -platform=Win64 `
    -clientconfig=Development `
    -build -cook -stage -package -archive `
    -archivedirectory="$ArchiveDir" `
    -pak -iostore -compressed -prereqs `
    -nop4 -utf8output

if ($LASTEXITCODE -ne 0) {
    Write-Host "UAT failed. Exiting..." -ForegroundColor Red
    exit $LASTEXITCODE
}

# Remove old zip if exists
if (Test-Path $ZipOutput) {
    Remove-Item $ZipOutput -Force
}

# Compress using 7-Zip (recommended for UE builds)
if (!(Test-Path $SevenZip)) {
    Write-Host "7-Zip not found at: $SevenZip" -ForegroundColor Red
    exit 1
}

& $SevenZip a -tzip $ZipOutput "$ArchiveDir\*" -mx=9 -mmt=on

if ($LASTEXITCODE -ne 0) {
    Write-Host "7-Zip compression failed." -ForegroundColor Red
    exit $LASTEXITCODE
}

Write-Host "Build and compression complete!"
Write-Host "Output: $ZipOutput"