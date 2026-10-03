# REINO DIGITAL — Epic Engineer Quickstart

## What to observe

This build is intentionally a small proof, not a product build.

The demonstration is designed to answer one question:

> Can a Realm be treated as a persistent object above an individual game/experience, with owner-controlled access and state that survives the host process restarting?

## Launch

Open `ReinoDigitalP0.uproject` in **Unreal Engine 5.8**.

Use two local players in a Listen Server session.

## 60-second experiment

1. Start 2-player Listen Server PIE.
2. Confirm Player 1 is `OWNER / AUTHORIZED`.
3. Press `H` on Player 1.
4. Confirm an invitation code appears.
5. Press `J` on Player 2.
6. Confirm Player 2 becomes `VISITOR / AUTHORIZED` with only `experience.play`.
7. Press `P` on Player 2.
8. Observe the Realm revision and canonical fingerprint changing on both screens.
9. Press `N` on Player 2. Nothing should happen.
10. Press `N` on Player 1. Node count increases on both screens.
11. Press `K` on Player 1.
12. Stop and restart the host.
13. Confirm the same Realm ID and revision return.

## Architectural interpretation

The important observation is not the “Arena-01” gameplay itself. It is the fact that the replicated object called `AReinoRealmState` contains Realm-level state that exists independently of a particular player and survives the gameplay process through a snapshot.

The second observation is the authorization boundary:

```text
CONNECTED != AUTHORIZED

OWNER
  ├── realm.admin
  ├── realm.mutate
  ├── node.manage
  └── experience.play

VISITOR
  └── experience.play
```

## Current implementation boundary

Implemented:

- Realm-level replicated state.
- Owner/visitor roles.
- Explicit scopes.
- Invitation/authorization path.
- Realm revision mutations.
- Persistent SaveGame snapshot.
- Append-only event journal.
- Deterministic prototype fingerprint.
- Local multiplayer proof.

Deferred:

- RNP wire format.
- QUIC/TLS adapter.
- BLE/P2P discovery.
- LoRa/LoRaWAN profile.
- Real multi-node territory.
- Cryptographic capability signatures.
- Third-party sandboxing.
- distributed consensus.

The deliberate boundary makes the PoC easier to falsify: an evaluator can test the core proposition without first trusting a new transport stack.
