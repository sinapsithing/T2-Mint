#!/usr/bin/env python3
"""Extract a verified, trusted Mint ISO in a disposable Linux workspace."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("planner", type=Path)
    p.add_argument("source", type=Path)
    p.add_argument("sha256")
    p.add_argument("workspace", type=Path)
    p.add_argument("--extract", action="store_true", required=True)
    a = p.parse_args()
    if sys.platform != "linux" or os.geteuid() == 0:
        raise ValueError("requires unprivileged Linux user")
    source = a.source.resolve(strict=True)
    workspace = a.workspace.resolve(strict=True)
    if workspace.stat().st_uid != os.getuid() or workspace.stat().st_mode & 0o022:
        raise ValueError("workspace must be owned by caller and not group/world writable")
    plan = json.loads(subprocess.check_output(
        [str(a.planner.resolve(strict=True)), "plan", str(source), a.sha256, str(workspace)],
        timeout=600))
    if not plan["space_gate"] or any(workspace.iterdir()):
        raise ValueError("workspace gate failed")
    # Only the expected Mint live filesystem is extracted, never arbitrary ISO paths.
    squash = workspace / "filesystem.squashfs"
    root = workspace / "rootfs"
    subprocess.run(["/usr/bin/xorriso", "-osirrox", "on", "-indev", str(source),
                    "-extract", "/casper/filesystem.squashfs", str(squash)],
                   check=True, timeout=600)
    if squash.is_symlink() or not squash.is_file():
        raise ValueError("expected regular squashfs image")
    subprocess.run(["/usr/bin/unsquashfs", "-no-xattrs", "-no-progress",
                    "-processors", "2", "-d", str(root), str(squash)],
                   check=True, timeout=1800)
    print(json.dumps({"rootfs": str(root), "source_sha256": plan["sha256"],
                      "status": "extracted", "release_ready": False}, indent=2))
    return 0

if __name__ == "__main__":
    try:
        sys.exit(main())
    except (ValueError, OSError, subprocess.SubprocessError) as e:
        print(f"Extraction failed: {e}. Inspect workspace; no automatic cleanup.", file=sys.stderr)
        sys.exit(2)
