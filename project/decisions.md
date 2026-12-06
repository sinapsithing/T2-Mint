# Architecture decision log

## D-001: Downstream fork of T2-Mint
**Status:** Accepted. Use T2-Mint as hardware enablement and Linux Mint base. Keep upstream provenance and maintain a distinct downstream overlay.

## D-002: Dual-boot validation before migration
**Status:** Accepted. Retain macOS while installing and validating Linux alongside it. Firmware retrieval, data backup and recovery access remain available.

## D-003: Modular system architecture
**Status:** Accepted. Build independent modules/services with explicit contracts and a central builder/release manager, not a monolith.

## D-004: AI is not a boot dependency
**Status:** Accepted. OS operates without models. AI system functions begin read-only and gain narrowly scoped permissions only after safety controls exist.

## D-005: Primary systems language
**Status:** Accepted. C and C++ are primary. Prefer C++20 and CMake for new native modules unless measured constraints justify otherwise.

## D-006: Model lifecycle on initial host
**Status:** Accepted. One primary generative model loaded at a time. CPU inference is baseline; GPU inference follows graphics stability tests.
