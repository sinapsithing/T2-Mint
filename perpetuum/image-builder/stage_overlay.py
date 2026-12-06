#!/usr/bin/env python3
"""Stage a minimal identity overlay into a disposable extracted rootfs."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import stat
import sys

FILES = {
    "etc/perpetuum/dioe.json": {"schema_version": 1, "distribution": "PERPETUUM DIOE", "release": "0.1-dev", "base": "T2-Mint", "ai_required": False},
    "usr/share/perpetuum/release.json": {"release": "0.1-dev", "release_ready": False},
}

def stage(root, apply):
    if os.geteuid() == 0:
        raise ValueError("run as unprivileged user in disposable workspace")
    root = root.resolve(strict=True)
    if root == Path("/") or root == Path.home() or root.name != "rootfs":
        raise ValueError("expected disposable rootfs directory")
    if root.stat().st_uid != os.getuid() or root.stat().st_mode & 0o022:
        raise ValueError("rootfs must be caller-owned and not group/world writable")
    if not (root.parent / "filesystem.squashfs").is_file():
        raise ValueError("expected extracted workspace")
    planned = []
    for name, value in FILES.items():
        dest = root / name
        for parent in reversed(dest.parents):
            if parent == root or root not in parent.parents:
                continue
            if parent.is_symlink() or (parent.exists() and not parent.is_dir()):
                raise ValueError("unsafe parent: " + str(parent))
        data = (json.dumps(value, sort_keys=True, indent=2) + "\n").encode()
        if dest.is_symlink() or (dest.exists() and not dest.is_file()):
            raise ValueError("unsafe destination")
        if dest.exists() and dest.read_bytes() != data:
            raise ValueError("refusing overwrite: " + name)
        planned.append((name, dest, data))
    if apply:
        for name, dest, data in planned:
            dest.parent.mkdir(parents=True, exist_ok=True)
            if not dest.exists():
                fd = os.open(dest, os.O_WRONLY | os.O_CREAT | os.O_EXCL | os.O_NOFOLLOW, 0o644)
                with os.fdopen(fd, "wb") as f:
                    f.write(data)
    return {"mode": "stage" if apply else "plan", "files": [{"path": n, "sha256": hashlib.sha256(d).hexdigest()} for n, _, d in planned], "release_ready": False}

if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("rootfs", type=Path)
    p.add_argument("--stage", action="store_true")
    a = p.parse_args()
    try:
        print(json.dumps(stage(a.rootfs, a.stage), indent=2))
    except (ValueError, OSError) as e:
        print(str(e), file=sys.stderr)
        sys.exit(2)
