# Official documentation and source register

This register records authoritative sources used for distribution and hardware decisions. Re-check release notes and support state before each hardware-changing milestone.

## T2-Mint
- Repository and build source: https://github.com/t2linux/T2-Mint
- Releases and image checksums: https://github.com/t2linux/T2-Mint/releases
- T2-Mint README: https://github.com/t2linux/T2-Mint/blob/main/README.md

## T2 Linux hardware support
- Hardware support matrix: https://wiki.t2linux.org/state/
- Wi-Fi and Bluetooth firmware guide: https://wiki.t2linux.org/guides/wifi-bluetooth/

## GitHub engineering workflow
- Forks API: https://docs.github.com/en/rest/repos/forks
- Repository contents API: https://docs.github.com/en/rest/repos/contents
- Git database API: https://docs.github.com/en/rest/git
- Issues API: https://docs.github.com/en/rest/issues/issues
- Pull requests API: https://docs.github.com/en/rest/pulls/pulls
- Actions workflow runs: https://docs.github.com/en/rest/actions/workflow-runs

## Source-handling rules

- Prefer official project documentation and release notes over third-party summaries.
- Record the exact page and retrieval date in task/PR notes when a decision depends on mutable documentation.
- Treat issue comments and forum reports as evidence of individual experiences, not universal hardware guarantees.
- Never turn an unverified hardware report into a default kernel parameter or installer action.
- Do not copy upstream content into downstream files unless required; link to the source and preserve attribution.
