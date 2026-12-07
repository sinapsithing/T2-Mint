"""Read-only PCI display inventory. Driver binding is not compute readiness."""
import argparse
import json
import re
from pathlib import Path

def read_hex(path):
    try:
        value = path.read_text().strip()
        if re.fullmatch(r"0x[0-9a-fA-F]{1,8}", value):
            return int(value, 16)
    except OSError:
        pass
    return None

def read_uint(path, maximum=(1 << 64) - 1):
    try:
        raw = path.read_text().strip()
        if raw.isascii() and raw.isdecimal() and len(raw) <= 20:
            value = int(raw)
            if value <= maximum:
                return value
    except (OSError, UnicodeError):
        pass
    return None

def discover(root):
    devices = []
    for path in sorted(root.iterdir()):
        if not re.fullmatch(r"[0-9a-fA-F]{4}:[0-9a-fA-F]{2}:[0-9a-fA-F]{2}\.[0-7]", path.name):
            continue
        cls = read_hex(path / "class")
        if cls is None or cls >> 16 != 3:
            continue
        vendor = read_hex(path / "vendor")
        driver = path / "driver"
        vram = read_uint(path / "mem_info_vram_total")
        used = read_uint(path / "mem_info_vram_used")
        available = None
        if vram is not None and used is not None and used <= vram:
            available = vram - used
        busy = read_uint(path / "gpu_busy_percent", 100)
        devices.append({
            "pci_address": path.name,
            "vendor_id": vendor,
            "device_id": read_hex(path / "device"),
            "vendor": {0x8086: "Intel", 0x1002: "AMD", 0x10de: "NVIDIA",
                       0x1af4: "Virtio", 0x1234: "QEMU/Bochs"}.get(vendor, "unknown"),
            "driver": driver.resolve().name if driver.is_symlink() and driver.exists() else None,
            "reported_vram_bytes": vram,
            "reported_vram_used_bytes": used,
            "derived_vram_available_bytes": available,
            "gpu_busy_percent": busy,
            "compute_ready": None,
        })
    return {"schema": 1, "devices": devices, "allocation_authorized": False}

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path("/sys/bus/pci/devices"))
    args = parser.parse_args()
    print(json.dumps(discover(args.root)))
