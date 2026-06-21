# ----- Load variables  -----
. .\vars.ps1

# ----- Package the game client -----
. .\package_game.ps1

# ----- Package the server -----
. .\package_server.ps1

# ----- Copy the packaged server to the deployed folder for SCP -----
if (Test-Path $DeployedServerDir) {
    Remove-Item -Recurse -Force $DeployedServerDir
}
Copy-Item -Path "$ArchivedServerDir\*" -Destination $DeployedServerDir -Recurse

# ----- Deploy the server to the remote server and run it -----
. .\deploy_server.ps1