# DkMOBA

DkMOBA is my personal project made during a hands-on learning exercise for [**Unreal Engine**](UE.md) and its [**Gameplay Ability System**](GAS.md). The goal was to build a small but coherent **Multiplayer Online Battle Arena (MOBA)** from scratch, making real design and engineering decisions along the way, confronting the networking and replication challenges that GAS was originally built to solve at Epic (see the Paragon story in [GAS.md](GAS.md#gas-example)). Game features include:

- **Central objective**: a team-weight tug-of-war core that moves toward a goal as characters stand near it, ending the match when it's captured.
- **Ability roster**: ground-targeted area abilities (blast, black hole), persistent channeled abilities (a healing zone that drains mana while held), a continuous-beam laser, a melee combo chain, and a mobility kit (dash, blink/teleport, tornado spin), all built on a small set of reusable, composable base classes rather than one-off logic per ability.
- **Shop & inventory**: data-driven shop items with ingredient/combination crafting relationships.
- **Hero select**: data-driven character definitions with a live 3D character preview rendered into the UI.
- **Lobby**: team selection before a match starts.
- **HUD**: ability gauges, overhead stats, and crosshair.
- **Audio**: surface-aware footstep/motion sound driven by animation notifies, background music that survives level transitions, and combat/ability sound routed through GAS Gameplay Cues, all designed to need zero audio-specific replication.
- **Multiplayer session flow**: Epic Online Services login and session create/search/join, backed by a custom matchmaking Coordinator service that spins up a dedicated server process per match and hands back the connection info.
- **Dedicated server pipeline**: packaging, Docker containerization, and deployment of a Linux dedicated server to a cloud host.

Main Tech Stack

- Unreal Engine 5.4
- C++ and Blueprints Visual Scripting
- Gameplay Ability System (GAS)
- Epic Online Services (EOS): login and session management
- Python (Flask): the matchmaking Coordinator service
- Docker: dedicated server containerization and deployment

---

## Demo

Here is a short 🎞️ [**walkthrough video**](...) of the latest version.

---

## Server Deployment

The multiplayer flow needs a dedicated server host reachable over the internet. Getting one running has three parts: 

- Create a remote Linux instance
- Configure the instance once with Docker
- Point this repository's `Scripts/` at it so the deployment pipeline can reach it. 

The steps below use AWS EC2 as the reference host, since that is what this project itself deploys to, but any Linux box reachable over SSH with Docker installed works the same way.

### Instance Creation

`deploy_server.ps1` needs an actual remote host to deploy to. The pipeline itself is host agnostic (it just needs SSH and Docker on the other end), but here is the <a href="https://ap-southeast-1.console.aws.amazon.com/ec2/home" target="_blank">AWS EC2</a> setup I use, shared as a reference in case you are standing up your own:

- **AMI**: Amazon Linux 2023
- **Instance type**: t2.micro is enough to run the Coordinator container and a handful of dedicated server instances for a small project
- **Key pair**: create a new key pair at launch time rather than reusing an old one
- **Network settings**: default VPC, public IP enabled, and a security group allowing
  - SSH, TCP port 22, from your own IP (or anywhere, if you are fine with that tradeoff)
  - Custom TCP, ports 7777 to 8000, for dedicated server and Coordinator traffic
  - Custom UDP, ports 7777 to 8000, for dedicated server game traffic
  - HTTP, TCP port 80, for the Coordinator's API
- **Storage**: 30 GiB gp3 root volume is plenty

AWS only lets you download the private key once, at the moment the instance is created, so grab it right away. The deployment scripts in `Scripts/` expect that key locally: place the downloaded `.pem` file at the path pointed to by `$SSHPemFile` in `Scripts/config.ps1` (by default `Scripts/DkMOBAServerSSHKey.pem`). `deploy_server.ps1` locks down that file's permissions for you before every SSH/SCP call, so no manual chmod is required on Windows.

### Instance Configuration

Once connected to the instance over SSH, a few one time steps get it ready to run the Docker based deployment:

1. Set a password for the default user. Key based SSH login does not need one, but some package installs still ask for a sudo password:
   ```
   sudo passwd ec2-user
   ```

2. Install Docker:
   ```
   sudo yum install docker -y
   ```
   If the Docker daemon is not running afterward, start it explicitly:
   ```
   sudo systemctl start docker
   ```

3. Allow the default user to run Docker without sudo:
   ```
   sudo usermod -aG docker $USER
   ```
   Log out and back in for the group change to take effect, then confirm it worked:
   ```
   docker ps
   ```
   An empty container list, rather than a permission error, means it's working.

4. Install the Docker Compose plugin. Amazon Linux's package manager does not ship it, so it has to be pulled in manually:
   - Point Docker at a config directory and create the folder it looks for CLI plugins in:
     ```
     echo 'export DOCKER_CONFIG=$HOME/.docker' >> ~/.bashrc # Add this line to ~/.bashrc so that the variable is set in future sessions
     source ~/.bashrc                                       # Reload the shell to apply the change
     mkdir -p $DOCKER_CONFIG/cli-plugins
     ```
   - From the <a href="https://github.com/docker/compose/releases" target="_blank">Docker Compose releases page</a>, grab the download link for the current release's **Linux x86_64 binary**, then download it into the plugins folder and make it executable:
     ```
     curl -SL <compose-download-url> -o $DOCKER_CONFIG/cli-plugins/docker-compose # Replace <compose-download-url> with the actual URL from the releases page
     chmod +x $DOCKER_CONFIG/cli-plugins/docker-compose
     ```
   - Verify with:
     ```
     docker compose
     ```

With these steps done, the instance can run `docker compose build` and `docker compose up`, exactly what `deploy_server.ps1` invokes over SSH after uploading the deployment bundle.

### Pointing Scripts at Your Instance

All of the deployment scripts read their configuration from `Scripts/config.ps1` rather than hardcoding values inline, so this is the only file that needs editing to point the pipeline at your own setup:

- `$UnrealEngineDir` and `$ProjectRoot` are the local Unreal Engine install directory and this repository's checkout path, respectively.
- The pipeline uses 7-Zip to compress the deployment bundle, so `$SevenZipExe` shall point at your local `7z.exe`.
- `$RemoteHost` should be your instance's public IP. A plain EC2 public IP changes every time the instance stops and restarts, so allocate an Elastic IP if you want this to stay stable across reboots.
- `$RemoteUser` and `$RemoteDeployPath` default to Amazon Linux's `ec2-user` and its home directory; adjust them if you are deploying to a different distribution or user.
- `$SSHPemFile` should point at the private key downloaded during instance creation, as covered above.

### Running the Deployment

With the instance configured and `config.ps1` pointing at it, `build_and_deploy.ps1` runs the full pipeline: 

- Package the client
- Package the Linux dedicated server
- Stage the server binaries into `ServerDeploy/`
- Deploy the bundle to the remote host. 

Pass `-CleanBuildGame` and or `-CleanBuildServer` to force a full rebuild without cache. Packaging the Linux server target requires Unreal's Linux cross compile toolchain to be installed locally; `package_server.ps1` checks for it automatically via UAT Turnkey and will prompt you if it is missing.

If a `ServerDeploy/` bundle is already staged locally and only needs to be pushed out again, `deploy_server.ps1` can be run on its own, skipping the packaging steps.

On the remote end, deployment only ever runs `docker compose build` and `docker compose up coordinator`. The Coordinator container is the one long running process; it spins up the actual per match dedicated server containers on demand, over the Docker socket it is given access to, whenever a client requests a session, so there is nothing else to start manually.

---

## Codebase

Code only accounts for part of the total work in this project. The remaining effort was poured within the Unreal Engine editor, doing things such as:

- Asset Creation
- Blueprint Wiring
- Animation Blueprints
- Data Assets
- Level Design
- and so on.

These non-code work is inherently embedded in the project's binary assets. The C++ source files are shared [**here**](annotated.html) as a transparent record of my coding practice, trying my best to follow the conventions of the Unreal Engine codebase itself, including naming conventions, comment style, system design, etc.
