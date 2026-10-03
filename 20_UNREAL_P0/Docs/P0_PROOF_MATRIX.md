# REINO DIGITAL — P0 Proof Matrix

Version: 0.1 — 03/10/2026  
Target: Unreal Engine 5.8

## 1. Purpose

This document converts the REINO DIGITAL architecture into an executable proof.
The objective is not to prove the whole RNP, territorial mesh, or cryptographic production stack. It is to make one engineer able to launch the project and observe the central proposition:

> A game/experience can live inside a persistent Realm whose authoritative state survives a host restart and whose access is capability-scoped.

## 2. What P0 demonstrates

| Requirement | Demonstration | Evidence |
|---|---|---|
| R1 Persistence | Realm state saved and restored after process restart | `USaveGame` snapshot + `Saved/SaveGames/ReinoP0_Journal.log` |
| R2 Sovereignty | First session becomes Owner; only Owner has `realm.admin`, `realm.mutate`, `node.manage` | `AReinoPlayerState` |
| R3 Invitation | Owner issues a time-limited demo invitation | `ActiveInviteCode` + expiry |
| R4 Local multiplayer | Listen-server host + client see the same replicated Realm state | `AReinoRealmState` replication |
| R5 Remote model | Logical model is host/client independent; network bearer remains replaceable | P0 architecture note |
| R6 Discovery | Deferred | P1 |
| R7 Territory | Node count can be mutated by Owner as a simulated node registry | `N` action |
| R8 Access control | Visitor cannot pulse/add node until authorized | server-side scope checks |
| R9 Isolation | Not fully implemented; P0 only exposes explicit scopes | P0 limitation |
| R10 Recovery | Snapshot restore and state fingerprint check | load path + journal |

## 3. State transition proof

P0 exposes these intended session transitions:

`ABSENT → DISCOVERED → INVITED → AUTHENTICATING → AUTHORIZED → ESTABLISHED → ACTIVE`

Rejected/expired paths are explicitly represented in the pure C++ core and the Unreal authorization path.

## 4. Mutation pipeline

The demonstrated mutation path is:

`input → server validation → scope check → state mutation → canonical encoding → fingerprint → journal`

The snapshot path is:

`canonical state → USaveGame snapshot → process restart → load → recompute fingerprint → restored Realm`

## 5. Security boundary

P0 is intentionally **not** a security product.

The invitation code is visible to clients so that the demonstration can be performed without a separate UI/input system. It is therefore not a secret, not a cryptographic capability, and not evidence that Ed25519/TLS/QUIC are implemented.

Production claims about cryptographic capabilities, secure transport, sandboxing, third-party content isolation, or anti-cheat are deferred until the corresponding implementation and tests exist.

## 6. Architectural mapping

| REINO concept | Unreal P0 representation |
|---|---|
| Realm | `AReinoRealmState` |
| Sovereign owner | `AReinoPlayerState` with Owner role/scopes |
| Visitor capability | `CapabilityScopes = [experience.play]` |
| Experience | `ExperienceId = Arena-01` |
| State DB/snapshot | `UReinoSaveGame` |
| Journal | append-only text log |
| Node Manager | `NodeCount` simulated in P0 |
| Realm Client | local `AReinoP0Character` / PlayerController path |
| RNP | deferred adapter; Unreal replication is the P0 bearer |

## 7. Exit criteria for P0

P0 is considered demonstrable when all of the following can be observed:

1. Host starts with a newly created Realm or a restored Realm.
2. Host presses `H`; a temporary invitation appears.
3. A second client presses `J`; its role changes from Visitor/Waiting to Visitor/Authorized.
4. Authorized players press `P`; the same revision and fingerprint change are visible to both.
5. Owner presses `N`; node count increases; visitor cannot increase it.
6. Owner presses `K`; a snapshot is written.
7. Host process is closed and restarted.
8. The same Realm ID and revision reappear from the saved snapshot.
9. Journal contains the corresponding CREATE / INVITE / AUTHORIZATION / PULSE / NODE / SNAPSHOT / RESTORE sequence.

## 8. What this proves — and what it does not

### Proven if the run succeeds

- The core Realm abstraction can be represented cleanly in Unreal.
- Authoritative replicated state can carry Realm-level state independently of a specific gameplay mechanic.
- Access can be represented as explicit scopes rather than a single binary account flag.
- The Realm can survive a process restart through a persistent snapshot.
- A reviewer can observe the transition from document-level architecture to running software.

### Not proven yet

- QUIC/TLS 1.3 transport implementation.
- RNP wire compatibility.
- BLE/local discovery.
- LoRa territorial signaling.
- Multi-hop routing.
- cryptographic capability signatures.
- secure third-party sandboxing.
- distributed consensus or host election.
- cloud persistence.
- hardware node operation.

Those belong to P1/P2 and should not be claimed in a pitch as already implemented.
