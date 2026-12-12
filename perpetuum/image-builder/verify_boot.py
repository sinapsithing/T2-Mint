#!/usr/bin/env python3
"""Read-only ISO inspection; optional isolated UEFI smoke test, not guest certification."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

def report(path):
    r = subprocess.run(["/usr/bin/xorriso", "-indev", str(path),
                        "-report_el_torito", "plain", "-report_system_area", "plain"],
                       capture_output=True, text=True, check=True, timeout=120)
    return r.stdout + r.stderr

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("iso", type=Path)
    p.add_argument("--expected-sha256", required=True)
    p.add_argument("--ovmf-code", type=Path)
    p.add_argument("--ovmf-vars", type=Path)
    a = p.parse_args()
    iso = a.iso.resolve(strict=True)
    if not iso.is_file():
        raise ValueError("expected regular ISO")
    with iso.open("rb") as f:
        sha = hashlib.file_digest(f, "sha256").hexdigest()
    if sha != a.expected_sha256:
        raise ValueError("SHA256 mismatch")
    info = report(iso)
    entries = [line for line in info.splitlines() if line.startswith("El Torito boot img")]
    efi = any("UEFI" in line.split() for line in entries)
    result = {"sha256": sha, "efi_entry_present": efi, "boot_entries": entries,
              "vm_attempted": False, "guest_boot_verified": False, "release_ready": False}
    if bool(a.ovmf_code) != bool(a.ovmf_vars):
        raise ValueError("provide both OVMF code and vars")
    if efi and a.ovmf_code:
        with tempfile.TemporaryDirectory(prefix="dioe-uefi-") as tmp:
            vars_copy = Path(tmp) / "vars.fd"
            vars_copy.write_bytes(a.ovmf_vars.read_bytes())
            cmd = ["/usr/bin/qemu-system-x86_64", "-machine", "q35,accel=tcg",
                   "-m", "2048", "-smp", "2", "-nic", "none", "-display", "none",
                   "-monitor", "none", "-serial", "stdio", "-no-reboot",
                   "-drive", f"if=pflash,format=raw,readonly=on,file={a.ovmf_code.resolve(strict=True)}",
                   "-drive", f"if=pflash,format=raw,file={vars_copy}",
                   "-cdrom", str(iso), "-boot", "d"]
            result["vm_attempted"] = True
            try:
                r = subprocess.run(cmd, capture_output=True, timeout=90)
                result["vm_exit_code"] = r.returncode
            except subprocess.TimeoutExpired:
                result["vm_timeout"] = True
            # A running VM or firmware output alone cannot establish Linux boot.
    print(json.dumps(result, indent=2))
    return 0 if efi else 3

if __name__ == "__main__":
    try:
        sys.exit(main())
    except (ValueError, OSError, subprocess.SubprocessError) as e:
        print(str(e), file=sys.stderr)
        sys.exit(2)
