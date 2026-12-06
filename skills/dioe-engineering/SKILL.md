# Skill: PERPETUUM DIOE Engineering

## Purpose
Operate the PERPETUUM DIOE downstream repository as an evidence-gated systems engineering project.

## Required workflow
1. Read `PROJECT.md`, `project.manifest.json`, `project/decisions.md`, `project/roadmap.md` and the relevant module docs before changing architecture.
2. Check upstream T2-Mint changes and official T2 Linux documentation when touching distribution, kernel, firmware, drivers, boot or hardware assumptions.
3. For each task, define problem, scope, non-goals, dependencies, acceptance criteria, risk and rollback.
4. Use a focused branch. Open or update a GitHub Issue when repository Issues are enabled.
5. Implement the smallest independently testable change.
6. Run static checks and relevant tests. Mark physical hardware tests as pending unless actually run.
7. Open a PR with exact files changed, test evidence, limitations and rollback instructions.
8. Read every review comment, classify it as actionable, informational or incorrect, and respond with evidence.
9. Merge only after the diff, CI and risk have been reviewed.
10. Update decisions, roadmap and checkpoint after accepted changes.

## Non-negotiable safety
- Never automate destructive partitioning, formatting, bootloader writes or OS installation.
- Never commit firmware, credentials, private keys, serial numbers or MAC addresses.
- Never make the OS boot-critical path depend on AI.
- AI system operations begin read-only. Any future write action needs explicit scope, authorization, audit and rollback.
- Never claim hardware compatibility without evidence from the target device.
- Do not replace upstream T2-Mint documentation with downstream project summaries. Add links/sections without deleting upstream material.

## Model and host constraints
Initial validation host: MacBookPro16,1, 16 GiB RAM, Intel UHD 630 and AMD Radeon Pro 5500M 4 GiB. Keep one primary generative model loaded at a time. CPU inference is baseline; GPU inference is experimental until tested.
