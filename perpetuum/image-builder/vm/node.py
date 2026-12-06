#!/usr/bin/env python3
"""Read-only Virtual Node Manager."""
import argparse
import json
from pathlib import Path
from storage.monitor import inspect
from storage.reclaim import plan as reclaim
from storage.snapshot import plan as snapshot

def main():
    p = argparse.ArgumentParser()
    p.add_argument("command", choices=["status", "reclaim-plan", "snapshot-plan"])
    p.add_argument("--directory", type=Path, default=Path.home() / "PERPETUUM/vm")
    a = p.parse_args()
    policy = json.loads((Path(__file__).parent / "config/node-001.json").read_text())
    if a.command == "reclaim-plan":
        result = reclaim()
    else:
        status = inspect(a.directory, policy)
        result = status if a.command == "status" else snapshot(status["state"])
    print(json.dumps(result, indent=2))
if __name__ == "__main__":
    main()
