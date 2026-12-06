# PERPETUUM distribution overlay

This directory is reserved for downstream, declarative changes layered on top of a verified T2-Mint base.

## Contract

- Do not modify upstream build scripts from this layer.
- Keep package/configuration changes idempotent.
- Every change must have a removal or rollback path.
- Separate build-time customization from first-boot provisioning.
- Never bundle extracted Apple firmware or secrets.
- Keep hardware-specific settings behind explicit machine profiles.
- Do not install services that require an AI model for system boot or recovery.

No installer or system-mutating script is introduced in this foundation PR.
