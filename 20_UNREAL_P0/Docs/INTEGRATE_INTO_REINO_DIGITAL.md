# Integrating P0 into REINO DIGITAL

This package can remain a standalone laboratory repository or be merged under a new branch/folder in the main `REINO_DIGITAL` repository.

Recommended structure in the main repository:

```text
REINO_DIGITAL/
├── ...existing architecture docs...
└── 20_UNREAL_P0/
    ├── ReinoDigitalP0.uproject
    ├── Config/
    ├── Source/
    ├── Docs/
    └── Scripts/
```

Do not move the production RNP documents into the Unreal demo's public package merely to make the demo work. The P0 is intentionally an adapter/proof layer.

## Versioning rule

Tag the first engine-verified build as:

`P0-UE5.8-verified-YYYYMMDD`

The tag should only be created after the complete runbook succeeds on a clean machine.

## Evidence rule

Record:

- Unreal Engine exact version/build.
- OS.
- GPU/CPU/RAM.
- build configuration.
- two-client test result.
- save/restart result.
- journal file.
- video hash.

This creates a reproducible engineering evidence package rather than a claim based on screenshots alone.
