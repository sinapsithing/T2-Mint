# Contributing

1. Open an issue describing objective, context, acceptance criteria and risk.
2. Create a focused branch from `main`.
3. Keep changes scoped and independently reviewable.
4. Add tests or explain why physical hardware is required.
5. Open a PR with summary, implementation notes, validation evidence, risks and rollback instructions.
6. Address review comments and update documentation.
7. Merge only after the diff and relevant checks are reviewed.

Branch prefixes: `project/*`, `docs/*`, `build/*`, `hardware/*`, `dioe/*`.

Commit messages use imperative scoped form, e.g. `docs: define T2 hardware validation plan`.

Never commit secrets, firmware blobs, private keys, personal identifiers or generated ISO files. Never add automated destructive disk operations. Privileged or host-mutating actions require explicit review and a documented rollback path.

PR evidence includes what changed, why, affected components, commands/tests and results, hardware evidence where relevant, known limitations and rollback path.
