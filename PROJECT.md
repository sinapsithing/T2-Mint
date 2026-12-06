# PERPETUUM DIOE

## Project charter

PERPETUUM DIOE is a modular, Linux-native distributed intelligence operating environment. This repository is a downstream project based on the T2-Mint distribution, initially targeting Apple T2 hardware for validation.

The initial host is a MacBookPro16,1. The development host is a validation platform, not the final hardware commitment. The first deployment is macOS + Linux dual boot. macOS remains available until Linux hardware support, firmware preservation, backups and recovery are verified.

## Engineering principles

1. Preserve upstream T2-Mint functionality and provenance.
2. Keep downstream system customization in a distinct overlay.
3. One independently versioned module per repository where module boundaries justify it.
4. C/C++ are the primary systems implementation languages; prefer C++20 and CMake for new native services unless a documented constraint says otherwise.
5. Linux boots and operates without AI models.
6. AI-assisted system operations start in observe/recommend mode, then may gain narrowly scoped, explicitly authorized actions with audit and rollback.
7. Every capability has tests, documentation, ownership, resource limits and a recovery path.
8. Do not claim hardware support without test evidence from the target machine.
9. Never commit secrets, personal identifiers, extracted Apple firmware or generated ISO images.

## Initial milestone

Create a reproducible downstream project foundation, document hardware constraints, and validate a safe build workflow before modifying boot, kernel, firmware or driver behavior.

## Current development host

- Apple MacBookPro16,1
- Intel Core i7, 6 cores
- 16 GB RAM
- Intel UHD Graphics 630
- AMD Radeon Pro 5500M, 4 GB
- Internal SSD: 500 GB
- Current OS: macOS
- Planned Linux base: T2-Mint, Linux Mint 22.3 MATE

These are user-reported inventory details. Serial numbers, MAC addresses and other identifiers are intentionally excluded.

## Deployment strategy

1. Preserve macOS data and required Apple firmware.
2. Prepare verified installation media.
3. Install T2-Mint alongside macOS, never by automated destructive disk operations.
4. Validate hardware in a live session and installed dual-boot system.
5. Develop and test the DIOE overlay.
6. Transfer the validated distribution to a separate target machine when ready.

## Release gates

A release requires source provenance, reproducible build instructions, checksums, build logs, documented known issues, test results and rollback/recovery instructions.
