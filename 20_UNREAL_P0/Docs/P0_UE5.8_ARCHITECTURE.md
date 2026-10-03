# REINO DIGITAL — Unreal Engine 5.8 P0 Architecture

## Architectural decision

The P0 does not reimplement the REINO transport protocol inside Unreal.

It maps the Realm semantics onto Unreal's authoritative client/server replication first. Epic's documentation states that the server holds the authoritative game state and replicates state to connected clients; listen servers are a supported multiplayer mode for casual/cooperative play.

This is deliberate: the first experiment tests the **Realm abstraction**, not a new network transport.

## Mapping

```text
REINO concept                   Unreal P0
────────────────────────────────────────────────────
Realm                           AReinoRealmState
Sovereign identity              AReinoPlayerState / Owner role
Capability                      CapabilityScopes
Experience                      ExperienceId = Arena-01
Authoritative state             Server-owned GameState
Mutation                        GameMode server methods
Persistence                     UReinoSaveGame
Journal                         Saved/SaveGames/ReinoP0_Journal.log
Client                          Player + replicated GameState
Transport (P0)                  Unreal NetDriver replication
Transport (future)              RNP adapter / QUIC-TLS
Discovery (future)              UDP/BLE adapter
Territory (P0)                  simulated NodeCount
Territory (P1/P2)               real nodes + discovery + routing
```

## Why GameState is used for the Realm state

Unreal's Gameplay Framework explicitly supports Actors and GameState-style objects as network-replicated state containers. The GameState exists on server and clients, while the server remains authoritative for replicated state.

The P0 therefore uses `AReinoRealmState : AGameStateBase` as the canonical replicated view of the Realm.

## Why persistence is in SaveGame

Epic's SaveGame documentation provides a standard engine path for custom persistent state. The P0 serializes exactly the Realm-level fields necessary to reproduce the demonstration.

## Why the P0 uses a non-cryptographic digest

The architecture document defines a canonical state hash. In P0 we only need deterministic evidence that:

`state_before != state_after`

and that the saved snapshot can be checked against a recomputed representation.

The current digest is FNV-1a 64 over UTF-8 canonical text. This is intentionally **not** presented as cryptographic integrity.

P1 should replace it with the project's intended cryptographic/content-integrity primitive where required, after precise interoperability requirements are fixed.

## Future RNP boundary

The desired boundary is:

```text
             Realm semantics
                   │
          ┌────────┴────────┐
          │                 │
   Unreal NetDriver      RNP adapter
       (P0)             (future P1/P2)
          │                 │
      LAN/IP          QUIC/TLS / other bearer
```

This is important for IP and engineering clarity: the experiment proves a layer above the bearer.

## Next technical increments

### P0.1

- exact textual invitation entry;
- persistent owner identifier;
- capability object with expiry/revocation;
- automated gameplay test for authorization and restoration;
- cleaner HUD.

### P1

- real discovery;
- three physical nodes;
- presence/territory state;
- node failure and recovery;
- RNP framing adapter.

### P2

- QUIC/TLS implementation;
- multiple relay/cache/zone roles;
- deterministic replication tests;
- partition/recovery experiments.
