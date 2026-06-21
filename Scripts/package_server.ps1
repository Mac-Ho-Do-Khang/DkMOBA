# ----- Load variables  -----
. .\vars.ps1

# ----- Ensure output directory exists -----
if (!(Test-Path $ArchivedServerDir)) {
    New-Item -ItemType Directory -Path $ArchivedServerDir | Out-Null
}

# ----- Run Unreal Build Cook Package -----
& $UAT `
    Turnkey -command=VerifySdk -platform=Linux -UpdateIfNeeded `
    -project="$Project"

if ($LASTEXITCODE -ne 0) {
    Write-Host "Failed to verify SDK." -ForegroundColor Red
    exit $LASTEXITCODE
}

& $UAT `
    BuildCookRun `
    -project="$Project" -target=DkMOBAServer -unrealexe="$UnrealExe" `
    -platform=Linux -server -noclient -serverconfig=Development `
    -build -cook -stage -package -archive `
    -archivedirectory="$ArchivedServerDir" `
    -pak -iostore -compressed -prereqs `
    -nop4 -utf8output `
    -nocompile -nocompileuat -nocompileeditor -skipbuildeditor

if ($LASTEXITCODE -ne 0) {
    Write-Host "Failed to build, cook, or package the server." -ForegroundColor Red
    exit $LASTEXITCODE
}