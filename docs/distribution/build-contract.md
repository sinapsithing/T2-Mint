# Distribution build contract

## Separation

Upstream T2-Mint scripts remain the source of the hardware-enabled base. PERPETUUM changes live under a downstream overlay and must not silently alter upstream behavior.

## Build safety

- No privileged container builds in CI by default.
- Never mount host root into a build container.
- Never run partitioning, formatting, bootloader installation or firmware extraction in CI.
- Use disposable workspaces and explicit output directories.
- Record upstream commit, overlay commit, package versions, environment and checksums.
- Fail closed when required inputs are missing.
- Preserve logs and build manifests.
- Test scripts with static analysis and mocked commands before hardware use.

## Artifact policy

Do not store ISO images, firmware blobs, private keys, credentials or user-specific hardware identifiers in Git. Publish release artifacts separately with SHA-256 checksums and provenance manifest.

## Initial CI

Initially perform documentation checks, shell syntax checks, whitespace checks and manifest validation. Full ISO build is a later opt-in workflow after resource requirements and isolation are measured.

## Resource constraints

The initial Mac has 16 GB RAM and 25 GB free at last inspection. Full image builds and model downloads require more storage or a suitable external build volume.
