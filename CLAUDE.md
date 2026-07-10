# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

DkMOBA is an Unreal Engine 5.4 MOBA game project. C++ gameplay code lives in `Source/DkMOBA`, with three build targets (client, editor, dedicated server). The repo also contains a Python matchmaking coordinator and PowerShell scripts that build/package/deploy the game and a Linux dedicated server to AWS via Docker.

This is a Windows development environment; Unreal Engine itself lives outside the repo at `D:\UnrealEngine`.

## Build Commands

There is no CMake/npm-style build here — building means invoking Unreal's toolchain.

- **Compile via Visual Studio**: open `DkMOBA.sln` and build the `DkMOBAEditor` (or `DkMOBA`/`DkMOBAServer`) target — this is the normal day-to-day compile loop for C++ changes.
- **Editor**: launch by opening `DkMOBA.uproject` (regenerates `.sln` via right-click "Generate Visual Studio project files" if project files go stale).
- **Run the packaged client locally**: `Scripts/LaunchGame.bat` (launches `UnrealEditor.exe -game`, points at `127.0.0.1:7777`).
- **Run a dedicated server locally**: `Scripts/LaunchServer.bat` (launches `UnrealEditor.exe -server`, port `7779`).
- There is no separate automated test suite in this repo (no Unreal Automation test files found).

### Packaging & deployment pipeline (PowerShell, run from `Scripts/`)

All scripts dot-source `Scripts/config.ps1` first, which centralizes every path/host setting (Unreal Engine dir, 7-Zip path, UAT, SSH key, remote host, etc.) — update values there rather than hardcoding paths in individual scripts.

- `build_and_deploy.ps1` — full pipeline: package client → package server → stage server binaries into `ServerDeploy/` → deploy to remote. Accepts `-CleanBuildGame` / `-CleanBuildServer` switches, which forward `-Clean` to the respective package script for a full, cache-free rebuild.
- `package_game.ps1` — UAT `BuildCookRun` for Win64 client (Development), then zips output with 7-Zip. Takes `-Clean` (adds UAT `-clean`) to rebuild without cache.
- `package_server.ps1` — verifies the Linux cross-compile SDK via UAT Turnkey, then UAT `BuildCookRun` for the `DkMOBAServer` target, Linux, server-only. Takes `-Clean` (adds UAT `-clean`) to rebuild without cache.
- `deploy_server.ps1` — zips `ServerDeploy/`, locks down the SSH `.pem` key permissions, `scp`s the bundle to the EC2 host, then SSHs in to unzip, `chmod +x` the server binary, and run `docker compose build` + `docker compose up coordinator`.

These scripts perform real network/deploy actions (SCP/SSH to a live EC2 host, Docker restarts) — treat running them as a deployment action requiring explicit user intent, not a routine dev step.

## Architecture

### Module/target layout (`Source/`)
- `DkMOBA.Target.cs` / `DkMOBAEditor.Target.cs` / `DkMOBAServer.Target.cs` — the three UBT targets (Game, Editor, Server), all building the single `DkMOBA` module.
- `Source/DkMOBA/Private` — all gameplay code (no public headers split out; everything is `Private`). Subfolders: `AI`, `Animation`, `Character`, `Framework`, `GAS`, `Inventory`, `Network`, `Player`, `Widgets`.
- Naming convention: every class is prefixed `Dk` (e.g. `ADkCharacterBase`, `UDkAbilitySystemComponent`), following Unreal's `A`/`U`/`F` prefixes underneath that.

### Framework / bootstrapping (`Private/Framework`)
- `UDkGameInstance` — central hub for the EOS login flow, session create/search/join (via `IOnlineSessionInterface` + HTTP calls to the Coordinator), and level transitions (MainMenu → Lobby → Game). Must be set as the project's Game Instance class.
- `ADkGameModeBase` — team-based player spawning (assigns `FGenericTeamId`, picks per-team `PlayerStart`), and listens for `ADkStormCore::OnGoalReached` to end the match.
- `ADkStormCore` — the core "objective" actor: characters near it shift a team-weight tug-of-war that moves it toward a goal; reaching a goal ends the match. This is the game's central win-condition actor.
- `UDkAssetManager` — custom `UAssetManager` for async-loading `PrimaryDataAsset`s (shop items, character definitions) and building derived lookup maps (e.g. shop item crafting combinations/ingredients). Must be set as the project's Asset Manager class. New `PrimaryDataAsset` types need a matching entry under `[/Script/Engine.AssetManagerSettings]` in `Config/DefaultGame.ini`.

### Gameplay Ability System (`Private/GAS`)
Built on Unreal's `GameplayAbilities` plugin:
- `UDkAbilitySystemComponent` — project's ASC subclass. Grants "basic" abilities (attack/movement, always active) and "active" abilities (character skills, granted at start but gated by an unlock/upgrade flow tied to leveling) via `TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>` bindings. Applies initial `GameplayEffect`s and passives server-side via `ServerInitASC`.
- `UDkAttributeSet` / `UDkPlayerAttributeSet` — attribute definitions (Health, Mana, MoveSpeed, Experience, etc.).
- `DkBaseGameplayAbility` / `DkPassiveGameplayAbility` — base classes for active vs. passive abilities. `DkGameplayAbility_GroundTargetedAbility` (extends `DkBaseGameplayAbility`) further factors out the shared "aim a `DkTargetActor_GroundPick`, wait for confirm/cancel" flow plus the Aiming/Focusing hold effects, used by `_GroundBlast` and `_Heal` (one-time-trigger AoE abilities), `_Blackhole`, and `_HealChannel` (hold-then-release abilities; `_HealChannel` spawns a persistent `DkHealZoneActor` and channels a continuous mana drain). Other concrete abilities (`_Laser`, `_Combo`, `_UpperCut`, `_Shoot`, `_Launched`, `_Die`, `_Dash`, `_Teleport`, `_Tornado`) subclass `DkBaseGameplayAbility` directly; `_Dash` and `_Tornado` both react to gameplay events sent by animation notifies mid-montage to apply hits, with `_Dash` also attaching a `DkTargetActor_Around` (continuous hostile-overlap detection volume) to a socket for the duration of the dash. `_Teleport` is a sibling "blink" ability: it relocates the owner forward (authoritative relocation, with local prediction on the owning client) and can affect the actors caught between the start and end positions via a one-shot swept overlap. Applying effects to those actors goes through the base's `ApplyEffectsSplitByTeam` helper, which splits a set of actors by team attitude and applies a hostile effect and/or friendly effect (either omittable) — so an ability can damage enemies, buff allies, or both from one call.
- `DkAbilityTask_ChannelResource` — reusable ability task that both `_Laser` and `_HealChannel` compose to run their continuous "drain a resource while active, end when it is exhausted" behavior: it applies a consumption `GameplayEffect` to the owner, watches a resource attribute, and broadcasts a depletion event (which the ability binds to its own end). Draining/monitoring run authority-only and the effect is auto-removed when the task ends, so the pattern lives in one place instead of being duplicated per ability.
- `DkTargetActor_*` and `DkProjectileActor` — targeting reticles (line, ground-pick, blackhole, around) and projectile logic used by abilities.
- `UDkPrimaryDA_AbilitySystemGenerics` — data asset wiring a character's initial effects, passives, and base-stats data table into the ASC.
- `ADkCharacterBase` implements `IAbilitySystemInterface` and hosts the ASC + attribute set; also owns stun/death/respawn/aim/focus state machines built on gameplay tag count callbacks (`RegisterGameplayTagEvent`-style patterns), team ID (duplicated onto the character, not just the controller, since PlayerController isn't always available client-side), and AI-perception stimuli source registration (see the long comment in `DkCharacterBase.h` about `bAutoRegisterAllPawnsAsSources` in `DefaultGame.ini`).

### Audio (`Private/Audio`)
Deliberately minimal and triggering-focused — there is no AudioModulation/control-bus mixing layer (the project has no audio user settings), and sounds are played locally where each machine already runs the same animation/cue, so nothing audio-specific is replicated.
- **Locomotion/surface sound (footsteps, landings)** — a simplified "context effects" system: the `UDkAnimNotify_ContextEffect` ("Play Context Effect") anim notify carries an effect gameplay tag + socket, and forwards to `UDkContextEffectComponent` (auto-created on every `ADkCharacterBase`). The component optionally line-traces the ground, maps the `EPhysicalSurface` to a context tag via its `SurfaceTypeToContext` map, looks the effect up in the character's `UDkContextEffectsData` asset (`GetEffects` → best-matching entry's sounds + Niagara), and spawns them attached to the socket. Cosmetic and local-only: the notify fires on every client running the animation, and playback is skipped on the dedicated server.
- **Background music (menu/lobby/game)** — `UDkMusicSubsystem` (a `UGameInstanceSubsystem`, so it survives level travel) exposes `PlayMusic`/`StopMusic` with fades, backed by a persistent 2D `UAudioComponent` (`CreateSound2D` with `bPersistAcrossLevelTransition`). Client-side presentation only, not networked.
- **Ability / combat / death / damage / heal sound** — no bespoke audio code: these ride the existing GAS **GameplayCue** path (abilities already call `ExecuteGameplayCue`; `[/Script/GameplayAbilities.AbilitySystemGlobals] GameplayCueNotifyPaths` in `DefaultGame.ini`). Author `GameplayCueNotify_Static`/`Burst` assets (engine built-ins) that play sound + Niagara by tag; GAS handles replication to remote clients.
- **UI sound** — data-driven via UMG/Slate button style fields (Pressed/Hovered sounds); no C++.

### Data-driven content
- `UDkPrimaryDA_CharacterDefinition` — one data asset per playable character (name, icon, character class, display mesh/animBP) used for lobby/hero-select UI. Requires an `AssetManagerSettings` entry (see class header comment) pointing at `/Game/Characters/CharacterDefinitions`.
- `UDkPrimaryDA_ShopItem` / `DkInventoryItem` / `DkInventoryComponent` — shop/inventory item data assets and runtime inventory, including item-combination/ingredient relationships resolved via `UDkAssetManager`.

### Networking / session flow
- Sessions are created through EOS (`OnlineSubsystemEOS`) plus a custom out-of-band flow: `UDkGameInstance` POSTs to the Python Coordinator service (`Coordinator/coordinator.py`) to spin up a dedicated server process and get back a port, then creates/searches/joins an online session pointing at it.
- `UDkNetworkStatics` — static helpers for reading session name/search-id/port/coordinator-URL/testing-URL from the command line (see `-SESSION_NAME`, `-SESSION_SEARCH_ID`, `-PORT`, `-TESTING_URL` in `Scripts/LaunchGame.bat`/`LaunchServer.bat`), and for building `FOnlineSessionSettings`. The default coordinator URL comes from `[DkMOBA.Net] CoordinatorURL` in `Config/DefaultGame.ini`.
- `ADkGameSession` — hooks player register/unregister and auto-login for the online session.
- `Coordinator/coordinator.py` — Flask app (`POST /Sessions`) that launches a new `UnrealEditor.exe -server` process per session request and hands back an incrementing port. `Coordinator/consts.py` defines the shared JSON keys (`SESSION_NAME`, `SESSION_SEARCH_ID`, `PORT`) used by both the coordinator and `UDkNetworkStatics`.
- `ServerDeploy/` — the deployable bundle: `Coordinator/` (dockerized copy of the coordinator, spawning containers instead of local processes in production) and `Server/` (packaged Linux dedicated server output), orchestrated by `ServerDeploy/docker-compose.yaml`.

### UI (`Private/Widgets`)
UMG `UUserWidget` subclasses for HUD (ability gauges, overhead stats, crosshair), inventory/shop (drag-drop, tooltips, item trees), lobby/team-selection/character-select, and a render-target-based actor preview system (`DkActorRenderer`/`DkSkeletalMeshActorRenderer` + `IDkRenderActorTargetInterface`, implemented by `ADkCharacterBase`) used to render live 3D character previews into UI widgets (e.g. hero select).

## Notes for making changes
- New `UCLASS`/`UPROPERTY`/`UFUNCTION` types require touching the corresponding `.generated.h` build step — just recompiling via VS/UBT regenerates these; no manual step needed.
- Several systems require matching non-code configuration to work (Game Instance class, Asset Manager class, `AssetManagerSettings` entries, `AISense_Sight` override) — these are called out in the relevant class's header comment; check there before assuming a new C++ class is "wired up" by itself.
- `Content/`, `Saved/`, `Intermediate/`, `DerivedDataCache/`, `Binaries/`, `.vs/` are generated/asset content, not hand-authored source — don't treat them as code to review/refactor.
