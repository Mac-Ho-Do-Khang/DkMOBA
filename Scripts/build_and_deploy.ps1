<#
.SYNOPSIS
    Full end-to-end build and deployment pipeline for DkMOBA.

.DESCRIPTION
    Orchestrates all build and deployment steps in order:
      1. Package the Win64 game client (build + cook + zip).
      2. Package the Linux dedicated server (build + cook + archive).
      3. Copy the packaged server binaries into the ServerDeploy bundle folder.
      4. Compress, transfer, and launch the server on the remote EC2 instance.

    Each step is delegated to its own script; this file is the single entry point
    to run the entire pipeline from a clean state.

.PARAMETER CleanBuildGame
    Builds the game client entirely without cache: forwards -Clean to package_game.ps1,
    which passes -clean to UAT for a full rebuild.

.PARAMETER CleanBuildServer
    Builds the dedicated server entirely without cache: forwards -Clean to package_server.ps1,
    which passes -clean to UAT for a full rebuild.

.EXAMPLE
    .\build_and_deploy.ps1
    Runs the full pipeline using incremental (cached) builds.

.EXAMPLE
    .\build_and_deploy.ps1 -CleanBuildGame -CleanBuildServer
    Runs the full pipeline, rebuilding both the client and server from scratch.
#>

param(
    [switch]$CleanBuildGame,
    [switch]$CleanBuildServer
)

Write-Host ""
Write-Host "############################################################" -ForegroundColor Magenta
Write-Host "  DkMOBA  --  FULL BUILD & DEPLOY PIPELINE" -ForegroundColor Magenta
Write-Host "############################################################" -ForegroundColor Magenta
Write-Host ""

# ----- Load variables -----
. .\config.ps1

# ----- Step 1: Package the game client -----
Write-Host "[PIPELINE 1/4] Starting game client packaging..." -ForegroundColor Magenta
. .\package_game.ps1 -Clean:$CleanBuildGame

# ----- Step 2: Package the dedicated server -----
Write-Host "[PIPELINE 2/4] Starting dedicated server packaging..." -ForegroundColor Magenta
. .\package_server.ps1 -Clean:$CleanBuildServer

# ----- Step 3: Stage server binaries into the deploy bundle -----
# Copies the UAT-archived server output into the ServerDeploy folder so that
# deploy_server.ps1 can zip and transfer a self-contained bundle.
Write-Host "[PIPELINE 3/4] Staging server binaries into deploy bundle..." -ForegroundColor Magenta
if (Test-Path $ServerBinariesDir) {
    Remove-Item -Recurse -Force $ServerBinariesDir
}
Copy-Item -Path "$ServerPackageDir\*" -Destination $ServerBinariesDir -Recurse
Write-Host "[PIPELINE 3/4] Staging complete." -ForegroundColor Green

# ----- Step 4: Deploy the server to the remote host -----
Write-Host "[PIPELINE 4/4] Starting server deployment..." -ForegroundColor Magenta
. .\deploy_server.ps1

Write-Host ""
Write-Host "############################################################" -ForegroundColor Magenta
Write-Host "  FULL BUILD & DEPLOY PIPELINE COMPLETE" -ForegroundColor Magenta
Write-Host "############################################################" -ForegroundColor Magenta
Write-Host ""
