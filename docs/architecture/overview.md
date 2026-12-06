# Architecture overview

## Layers

1. **Hardware and distribution:** T2-Mint base, T2 kernel patches, boot chain, firmware integration, graphics, audio, input, networking, storage and power management. Upstream changes are isolated and reviewed against upstream guidance.
2. **DIOE system overlay:** declarative package sets, configuration, systemd units, desktop integration, diagnostics and installation hooks. The overlay must be independently testable and removable.
3. **Core runtime:** native C/C++ services with explicit interfaces for Block Generator, module registry, task/resource scheduler, node discovery, communication, health, heartbeat and telemetry.
4. **Data services:** DBstate (durable state), DBvector (embedding/vector retrieval), DBmysql (relational adapter), DBlog (event/audit records), DBresource (resource/artifact metadata). These are intended interfaces, not claims of existing implementations.
5. **Intelligence runtime:** model registry, lifecycle manager, inference adapters, embeddings, retrieval, task routing and evaluation. On the initial 16 GB host, load one primary generative model at a time. CPU inference is baseline; GPU inference remains experimental until validated.
6. **User workspace:** MATE integration, IDEs, terminal, browser, code runner, engineering telemetry and configurable side panels.

## Distributed-by-default target

Nodes may include x86_64 and ARM Linux systems, Raspberry Pi devices, GPU hosts and remote servers. A node registers explicit identity, capabilities, resource limits and trust policy. Communication uses authenticated channels; remote actions are allowlisted and auditable.

## Safety boundaries

- Boot, login, networking and recovery must not depend on AI.
- AI starts in read-only observation and recommendation mode.
- System-changing actions require scoped capability, user authorization, audit record, timeout and rollback.
- Resource scheduling accounts for RAM, CPU, GPU memory, disk and thermal limits.
- A failed node or model must not take down the local operating system.
