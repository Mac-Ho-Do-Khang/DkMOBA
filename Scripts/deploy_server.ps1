<#
.SYNOPSIS
    Compresses the server deployment bundle and deploys it to the remote EC2 instance.

.DESCRIPTION
    1. Zips the local ServerDeploy folder (which contains the packaged server binaries,
       Docker Compose config, and Coordinator service) using 7-Zip.
    2. Locks down the SSH PEM key file permissions so OpenSSH accepts it.
    3. Transfers the zip to the remote host via SCP.
    4. SSHs into the remote host to unzip, set binary permissions, rebuild the Docker
       image, and restart the coordinator container via Docker Compose.
#>

Write-Host ""
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host "  DEPLOY SERVER  ->  $RemoteUser@$RemoteHost"               -ForegroundColor Cyan
Write-Host "============================================================" -ForegroundColor Cyan
Write-Host ""

# ----- Load variables -----
. .\config.ps1

# ----- Compress the server deployment bundle using 7-Zip -----
# Packages the entire ServerDeploy folder (binaries + Docker files) into one zip
# so it can be transferred in a single SCP call.
Write-Host "[1/4] Compressing server deploy bundle -> $ServerZipFile" -ForegroundColor Yellow
if (!(Test-Path $SevenZip)) {
    Write-Host "[1/4] FAILED: 7-Zip not found at: $SevenZip" -ForegroundColor Red
    exit 1
}

& "$SevenZip" a -tzip "$ServerZipFile" "$ServerDeployDir\*" -mx=9 -mmt=on
if ($LASTEXITCODE -ne 0) {
    Write-Host "[1/4] FAILED: 7-Zip compression failed." -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host "[1/4] Compression complete." -ForegroundColor Green

# ----- Lock down SSH PEM key permissions -----
# OpenSSH requires the private key to be readable only by the current user.
# icacls strips inherited ACEs and any broad groups before granting owner-only read.
Write-Host "[2/4] Setting SSH key permissions on: $SSHPemFile" -ForegroundColor Yellow
icacls "$SSHPemFile" /inheritance:r
icacls "$SSHPemFile" /grant:r "${env:USERNAME}:R"
icacls "$SSHPemFile" /remove "Users"
icacls "$SSHPemFile" /remove "Everyone"
icacls "$SSHPemFile" /remove "Authenticated Users"
icacls "$SSHPemFile"
Write-Host "[2/4] SSH key permissions set." -ForegroundColor Green

# ----- Transfer zip to remote server via SCP -----
Write-Host "[3/4] Uploading $ServerZipFile to ${RemoteUser}@${RemoteHost}:${RemoteDeployPath}" -ForegroundColor Yellow
scp -o StrictHostKeyChecking=no -i "$SSHPemFile" "$ServerZipFile" "${RemoteUser}@${RemoteHost}:${RemoteDeployPath}"
if ($LASTEXITCODE -ne 0) {
    Write-Host "[3/4] FAILED: SCP transfer failed." -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host "[3/4] Upload complete." -ForegroundColor Green

# ----- SSH into remote server and start services -----
# Unzips the bundle, marks the server binary executable, rebuilds the Docker image
# (DOCKER_BUILDKIT=0 for compatibility), then starts only the coordinator service.
Write-Host "[4/4] Running remote setup and starting Docker services on $RemoteHost..." -ForegroundColor Yellow
$RemoteScript = @"

cd $RemoteDeployPath
unzip -o $ServerDeployName.zip -d $ServerDeployName
chmod +x $ServerDeployName/$ServerBinaryRelPath
cd $ServerDeployName
DOCKER_BUILDKIT=0 docker compose build
docker compose up coordinator

"@ -replace "`r`n", "`n"

ssh -o StrictHostKeyChecking=no -i "$SSHPemFile" "$RemoteUser@$RemoteHost" $RemoteScript

if ($LASTEXITCODE -ne 0) {
    Write-Host "[4/4] FAILED: Remote setup or Docker startup failed." -ForegroundColor Red
    exit $LASTEXITCODE
}
Write-Host "[4/4] Remote services started." -ForegroundColor Green

Write-Host ""
Write-Host "------------------------------------------------------------" -ForegroundColor Cyan
Write-Host "  DEPLOY SERVER DONE" -ForegroundColor Cyan
Write-Host "------------------------------------------------------------" -ForegroundColor Cyan
Write-Host ""