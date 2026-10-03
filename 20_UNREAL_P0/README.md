# REINO DIGITAL — P0 Unreal Proof of Concept

**Target:** Unreal Engine 5.8  
**Status:** P0 source prototype — architecture-to-runtime transition

This repository is the first executable proof layer of REINO DIGITAL.

The purpose is deliberately narrow:

> demonstrate that a persistent Realm can exist above an individual game/experience, carry scoped access, replicate Realm-level state to another player, and survive a host restart.

## P0 story

```text
Create Realm
   ↓
Issue invitation
   ↓
Visitor redeems scoped capability
   ↓
Both clients share authoritative Realm state
   ↓
Authorized mutation changes Realm revision
   ↓
Snapshot + journal
   ↓
Restart
   ↓
Same Realm returns
```

## Important scope statement

This is **not yet** the full REINO network stack.

P0 uses Unreal's native authoritative multiplayer replication as the transport/bearer so the project can isolate and demonstrate the Realm model first.

RNP, QUIC/TLS, BLE discovery, LoRa, real multi-node territory, cryptographic capabilities and content sandboxing remain later implementation stages.

## Files

- `Source/ReinoDigitalP0/ReinoP0GameMode.*` — authoritative Realm operations.
- `Source/ReinoDigitalP0/ReinoRealmState.*` — replicated Realm state.
- `Source/ReinoDigitalP0/ReinoPlayerState.*` — owner/visitor and scoped capability model.
- `Source/ReinoDigitalP0/ReinoSaveGame.*` — persistent snapshot.
- `Source/ReinoDigitalP0/ReinoP0HUD.*` — visible demonstration state.
- `Source/ReinoDigitalP0/ReinoP0Character.*` — local actions / server RPCs.
- `Source/ReinoDigitalP0/Core/*` — engine-independent core invariants.
- `Tests/test_realm_core.cpp` — deterministic core test.
- `Docs/P0_PROOF_MATRIX.md` — what is and is not demonstrated.
- `Docs/P0_DEMO_RUNBOOK.md` — exact test procedure.
- `Docs/P0_UE5.8_ARCHITECTURE.md` — Unreal mapping decisions.

## Controls

`H` create invitation  
`J` redeem visible demo invitation  
`P` commit Realm mutation  
`N` add simulated node (Owner only)  
`K` save snapshot (Owner only)

## Verification status

The engine-independent core was compiled and executed in the preparation environment:

`REINO DIGITAL P0 core tests: PASS`

The Unreal module itself has **not** been compiled in this preparation environment because a local Unreal Engine installation is not available there. It must be built and exercised in UE 5.8 before claiming an end-to-end verified build.
