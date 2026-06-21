# ----- Load variables  -----
. .\vars.ps1

# ----- Compress the server folder using 7-Zip -----
if (!(Test-Path $SevenZip)) {
    Write-Host "7-Zip not found at: $SevenZip" -ForegroundColor Red
    exit 1
}

& "$SevenZip" a -tzip "$ZippedServerFile" "$ServerDir\*" -mx=9 -mmt=on
if ($LASTEXITCODE -ne 0) {
    Write-Host "7-Zip compression failed." -ForegroundColor Red
    exit $LASTEXITCODE
}

# ----- Set permissions for the SSH private key file -----
icacls "$SSHPemFile" /inheritance:r
icacls "$SSHPemFile" /grant:r "${env:USERNAME}:R"
icacls "$SSHPemFile" /remove "Users"
icacls "$SSHPemFile" /remove "Everyone"
icacls "$SSHPemFile" /remove "Authenticated Users"
icacls "$SSHPemFile" # Check permissions

# ----- Copy to remote server -----
scp -o StrictHostKeyChecking=no -i "$SSHPemFile" "$ZippedServerFile" "${RemoteServerUser}@${RemoteServerHost}:${RemoteDeployPath}"
if ($LASTEXITCODE -ne 0) {
    Write-Host "SCP transfer failed." -ForegroundColor Red
    exit $LASTEXITCODE
}

# ----- SSH into remote server -----
$RemoteScript = @"

cd $RemoteDeployPath
unzip -o $ServerFolderName.zip -d $ServerFolderName
chmod +x $ServerFolderName/$HeadlessServerBinaryRelativePath
cd $ServerFolderName
DOCKER_BUILDKIT=0 docker compose build
docker compose up coordinator

"@ -replace "`r`n", "`n"

ssh -o StrictHostKeyChecking=no -i "$SSHPemFile" "$RemoteServerUser@$RemoteServerHost" $RemoteScript

if ($LASTEXITCODE -ne 0) {
    Write-Host "SSH connection failed." -ForegroundColor Red
    exit $LASTEXITCODE
}