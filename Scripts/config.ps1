<#
.SYNOPSIS
    Shared variable definitions for all DkMOBA build and deployment scripts.

.DESCRIPTION
    Centralises every configurable path and remote-host setting in one place.
    All other scripts dot-source this file at the top so that no value ever
    needs to be hardcoded more than once.

    Categories defined here:
      - Base paths      : Unreal Engine root and project root, used to derive everything else.
      - Unreal tools    : UAT and UnrealEditor-Cmd executables.
      - Third-party     : 7-Zip executable.
      - Project file    : Path to the .uproject entry point.
      - Game package    : UAT output directory and final zip for the game client.
      - Server package  : UAT output directory for the dedicated server.
      - Server deploy   : Local staging bundle, binaries subfolder, and zip sent to remote.
      - SSH / Remote    : PEM key, username, host, remote path, and server binary location.
#>

# ----- Base paths -----
if ($env:COMPUTERNAME -eq "MSI") {
    $UnrealEngineDir = "D:\UnrealEngine"
    $ProjectRoot     = "D:\UE\DkMOBA"
    $SevenZip        = "D:\7-Zip\7z.exe"
}
elseif ($env:COMPUTERNAME -eq "SAI-W-WKS-2492") {
    $UnrealEngineDir = "C:\UnrealEngine"
    $ProjectRoot     = "D:\DkMOBA"
    $SevenZip        = "C:\Users\khang.machodo\Downloads\7-Zip\7z.exe"
}

# ----- Unreal tools -----
$UAT             = "$UnrealEngineDir\Engine\Build\BatchFiles\RunUAT.bat"
$UnrealEditorCmd = "$UnrealEngineDir\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"

# ----- Project file -----
$ProjectFile = "$ProjectRoot\DkMOBA.uproject"

# ----- Game package (UAT output + zip) -----
$GamePackageDir = "$ProjectRoot\Saved\Game"
$GameZipFile    = "$ProjectRoot\Game.zip"

# ----- Server package (UAT output) -----
$ServerPackageDir = "$ProjectRoot\Saved\Server"

# ----- Server deployment bundle -----
$ServerDeployName  = "ServerDeploy"
$ServerDeployDir   = "$ProjectRoot\$ServerDeployName"
$ServerBinariesDir = "$ServerDeployDir\Server\server"  # where UE server binaries are placed inside the bundle
$ServerZipFile     = "$ProjectRoot\$ServerDeployName.zip"

# ----- SSH / Remote deployment -----
$SSHPemFile      = "$ProjectRoot\Scripts\DkMOBAServerSSHKey.pem"
$RemoteUser      = "ec2-user"
$RemoteHost      = "3.26.203.30"
$RemoteDeployPath = "/home/$RemoteUser/"
$ServerBinaryRelPath = "Server/server/DkMOBA/Binaries/Linux/DkMOBAServer"