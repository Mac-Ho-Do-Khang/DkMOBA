# Pre-defined paths to be refernced in different scripts to avoid hardcoding paths multiple times.

# Unreal Automation Tool (UAT) path
$UAT = "D:\UnrealEngine\Engine\Build\BatchFiles\RunUAT.bat"

# Unreal Editor executable path
$UnrealExe = "D:\UnrealEngine\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"

# 7-Zip executable path
$SevenZip = "D:\7-Zip\7z.exe"

# Project entry point
$Project = "D:\UE\DkMOBA\DkMOBA.uproject"

# Output directory for the packaged game via UAT
$ArchivedGameDir = "D:\UE\DkMOBA\Saved\Game"

# Output file path for the final compressed zip game package
$ZippedGameFile = "D:\UE\DkMOBA\Game.zip"

# Output directory for the packaged server via UAT
$ArchivedServerDir = "D:\UE\DkMOBA\Saved\Server"

# Server deployment folder name
$ServerFolderName = "ServerDeploy"

# Server deployment directory path
$ServerDir = "D:\UE\DkMOBA\$ServerFolderName"

# Output directory for the packaged server on the local machine, to SCP to the remote server later
$DeployedServerDir = "$ServerDir\Server\server"

# Output file path for the compressed zip server folder
$ZippedServerFile = "D:\UE\DkMOBA\$ServerFolderName.zip"

# Path to the SSH private key file for secure connections to remote servers
$SSHPemFile = "D:\UE\DkMOBA\Scripts\DkMOBAServerSSHKey.pem"

# Remote server username for SSH and SCP operations
$RemoteServerUser = "ec2-user"

# Remote server IP address or hostname for deployment
$RemoteServerHost = "3.26.203.30"

# Remote path on the server where the compressed server package will be deployed
$RemoteDeployPath = "/home/$RemoteServerUser/"

# Relative path to the headless server binary within the server folder, used for setting execute permissions and running the server
$HeadlessServerBinaryRelativePath = "Server/server/DkMOBA/Binaries/Linux/DkMOBAServer"