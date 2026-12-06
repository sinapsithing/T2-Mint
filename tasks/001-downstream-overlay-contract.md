# Task 001: Define downstream overlay contract

**Status:** Ready after foundation PR  
**Milestone:** M2  
**Type:** Architecture and implementation preparation

## Objective
Define how PERPETUUM customizations are applied to a T2-Mint image without mutating upstream build scripts or introducing unsafe host operations.

## Scope
- Define overlay manifest schema.
- Define package, configuration, service and desktop customization phases.
- Define preflight checks and explicit build workspace.
- Define idempotency, uninstall and rollback contracts.
- Define provenance manifest linking upstream commit and overlay revision.
- Define test strategy using disposable VM/build environments.

## Non-goals
- No kernel or bootloader modifications.
- No Apple firmware extraction or bundling.
- No disk partitioning or installation automation.
- No AI-driven privileged changes.
- No full ISO build until build resources and isolation are measured.

## Acceptance criteria
- Manifest schema documented and validated.
- Dry-run mode is the default.
- Any mutating action requires explicit opt-in.
- Installer refuses unsupported distro/base versions.
- Rollback path documented and tested in a disposable environment.
- CI tests manifest and scripts without privileged access.

## Dependencies
- M0 repository foundation merged.
- GitHub Issues enabled.
- T2-Mint build stages and release inputs reviewed.

## Evidence required
- Schema validation output.
- Static checks.
- Test logs from disposable environment.
- PR review confirming no upstream README/build behavior is removed.
