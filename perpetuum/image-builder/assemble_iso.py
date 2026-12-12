#!/usr/bin/env python3
"""Experimental assembly for trusted Mint ISO in an isolated Linux workspace."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from stage_overlay import FILES

def run(*args):
    subprocess.run(args, check=True, timeout=1800)

def digest(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("planner", type=Path)
    p.add_argument("source", type=Path)
    p.add_argument("sha256")
    p.add_argument("workspace", type=Path)
    p.add_argument("--assemble", action="store_true", required=True)
    a = p.parse_args()
    if sys.platform != "linux" or os.geteuid() == 0:
        raise ValueError("requires unprivileged Linux")
    source = a.source.resolve(strict=True)
    work = a.workspace.resolve(strict=True)
    if work.stat().st_uid != os.getuid() or work.stat().st_mode & 0o022:
        raise ValueError("unsafe workspace permissions")
    subprocess.run([str(a.planner.resolve(strict=True)), "plan", str(source), a.sha256, str(work)], check=True, timeout=600)
    with tempfile.TemporaryDirectory(prefix="assembly-", dir=work) as tmp:
        tmp = Path(tmp)
        squash = tmp / "filesystem.squashfs"
        run("/usr/bin/xorriso", "-osirrox", "on", "-indev", str(source), "-extract", "/casper/filesystem.squashfs", str(squash))
        if squash.is_symlink() or not squash.is_file():
            raise ValueError("invalid squashfs")
        # Append a unique top-level directory rather than merging existing
        # etc/usr directories; mksquashfs append may rename collisions.
        listing = subprocess.check_output(["/usr/bin/unsquashfs", "-ls", str(squash)], text=True, timeout=600)
        if any(line.strip() == "squashfs-root/perpetuum-dev" or line.strip().startswith("squashfs-root/perpetuum-dev/") for line in listing.splitlines()):
            raise ValueError("overlay directory already exists")
        overlay = tmp / "perpetuum-dev"
        overlay.mkdir()
        for name, value in FILES.items():
            dest = overlay / name
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(json.dumps(value, sort_keys=True, indent=2) + "\n")
        run("/usr/bin/mksquashfs", str(overlay), str(squash), "-keep-as-directory", "-all-root", "-processors", "2")
        verify = tmp / "verify"
        run("/usr/bin/unsquashfs", "-no-xattrs", "-processors", "2", "-d", str(verify), str(squash), "perpetuum-dev")
        for name, value in FILES.items():
            if json.loads((verify / "perpetuum-dev" / name).read_text()) != value:
                raise ValueError("overlay verification failed")
        output = tmp / "candidate.iso"
        run("/usr/bin/xorriso", "-indev", str(source), "-outdev", str(output), "-map", str(squash), "/casper/filesystem.squashfs", "-boot_image", "any", "replay", "-commit", "-end")
        extracted = tmp / "verify.squashfs"
        run("/usr/bin/xorriso", "-osirrox", "on", "-indev", str(output), "-extract", "/casper/filesystem.squashfs", str(extracted))
        if digest(extracted) != digest(squash) or digest(source) != a.sha256:
            raise ValueError("integrity verification failed")
        final = work / "perpetuum-dioe-0.1-dev-amd64.iso"
        os.link(output, final)
        print(json.dumps({"output": str(final), "sha256": digest(final), "source_sha256": a.sha256, "boot_verified": False, "release_ready": False, "mint_checksums_updated": False}, indent=2))
    return 0

if __name__ == "__main__":
    try:
        sys.exit(main())
    except (ValueError, OSError, subprocess.SubprocessError) as e:
        print(str(e), file=sys.stderr)
        sys.exit(2)
