#!/usr/bin/env python3
"""Combine read-only host and GPU observations without a shell."""
import json
import subprocess
import sys
from pathlib import Path
from discovery import discover

def snapshot(binary, root):
    host = None
    gpu = None
    try:
        result = subprocess.run([str(binary)], capture_output=True, text=True,
                                timeout=5, check=True)
        value = json.loads(result.stdout)
        if isinstance(value, dict) and value.get("schema") == 1 and value.get("allocation_authorized") is False:
            host = value
    except (OSError, ValueError, subprocess.SubprocessError):
        pass
    try:
        gpu = discover(root)
    except (OSError, UnicodeError, RuntimeError):
        pass
    return {"schema": 1, "host": host, "gpu": gpu,
            "allocation_authorized": False}

if __name__ == "__main__":
    if len(sys.argv) != 1:
        sys.exit(2)
    binary = Path(__file__).resolve().with_name("dioe-observatory")
    print(json.dumps(snapshot(binary, Path("/sys/bus/pci/devices")), allow_nan=False))
