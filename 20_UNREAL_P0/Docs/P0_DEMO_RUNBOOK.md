# REINO DIGITAL — P0 Demo Runbook

## Goal

Produce a repeatable 5–10 minute demonstration in Unreal Engine 5.8.

The target observation is:

> Two clients can inhabit the same persistent Realm; the owner can grant a scoped capability; a Realm-level mutation is replicated; the state is snapshotted; after restart, the Realm returns with the previous revision.

## Requirements

- Unreal Engine 5.8.
- Windows development machine with Visual Studio configured for Unreal C++ projects, or another supported C++ toolchain.
- This project directory.

Epic's current documentation identifies Unreal Engine 5.8 as the current UE5 release and documents C++ project creation, multiplayer testing, authoritative listen servers, and SaveGame persistence.

## First launch

1. Open `ReinoDigitalP0.uproject` in Unreal Engine 5.8.
2. Allow Unreal to generate project files/build the module if prompted.
3. Open the project.
4. Press Play.

The project uses the engine's built-in Entry map to avoid shipping binary `.umap` assets in this source package. The GameMode itself creates the P0 Realm state and player representation.

## Fast two-client test in the Editor

Use Play-In-Editor with two players and a listen-server configuration.

Recommended test:

- Number of Players: 2
- Net Mode: Play As Listen Server

Start Play.

### Host window

The first player should display:

`OWNER / AUTHORIZED`

Press:

`H` — create the invitation.

A six-digit **DEMO INVITE** code appears.

### Visitor window

The second player should initially display:

`VISITOR / WAITING FOR INVITE`

Press:

`J` — redeem the invitation visible in the HUD.

The visitor should become:

`VISITOR / AUTHORIZED`

with scope:

`experience.play`

### Shared mutation

Press `P` from either authorized player.

Expected result:

- Revision increments.
- Last event changes.
- Canonical prototype digest changes.
- Both clients converge on the same replicated state.

### Node capability

Press `N` on the Owner.

Expected:

`Nodes: 2`

Press `N` on Visitor.

Expected:

No mutation.

This is the minimum demonstration that proximity/connection and authorization are separate concepts in the implementation.

### Persistence

Press `K` on the Owner.

Expected log message:

`Snapshot saved at revision ...`

Close the Play session completely.

Start Play again.

Expected:

- Same Realm ID.
- Same revision as the saved snapshot.
- `RESTORED_FROM_SNAPSHOT` appears as the first current event.
- `Saved/SaveGames/ReinoP0_Journal.log` receives a RESTORE record.

## Standalone host/client test

A listen server can also be launched with a `?listen` URL option.

Create two launcher scripts or use the Unreal Editor binary directly:

Host:

`UnrealEditor.exe "ReinoDigitalP0.uproject" /Engine/Maps/Entry?listen -game -log`

Client:

`UnrealEditor.exe "ReinoDigitalP0.uproject" 127.0.0.1 -game -log`

The exact location of `UnrealEditor.exe` depends on the Epic Games Launcher installation.

## Evidence to capture for an external reviewer

Capture one uninterrupted video containing:

1. Fresh boot and Realm ID.
2. Host creates invitation.
3. Second window joins and becomes authorized.
4. Both windows show the same revision.
5. Visitor attempts `N` and is denied.
6. Owner performs `N`; both windows update.
7. Authorized player performs `P`; revision/digest changes.
8. Owner saves with `K`.
9. Stop host.
10. Restart host.
11. Same Realm ID/revision returns.
12. Show the journal file.

Do not splice away failed attempts. For engineering credibility, keep a complete first run and separately a polished cut.

## Expected limitation

This package has not been compiled against a local Unreal Engine installation in the development environment used to prepare it. The pure C++ Realm core tests were compiled and executed successfully. The Unreal integration must therefore be compiled/tested in a local UE 5.8 installation before it is represented as a verified executable build.
