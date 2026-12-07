"""Read-only cgroup v2 accounting for a supplied, trusted hierarchy."""
import argparse
import json
from pathlib import Path

def metric(path):
    try:
        value = path.read_text().strip()
        if value == "max":
            return "max"
        if value.isascii() and value.isdecimal() and len(value) <= 20:
            return int(value)
    except OSError:
        pass
    return None

def inspect(root, group):
    root = root.resolve(strict=True)
    group = group.resolve(strict=True)
    if not group.is_relative_to(root) or not group.is_dir():
        raise ValueError("group outside hierarchy")
    levels = []
    current = group
    while True:
        limit = metric(current / "memory.max")
        usage = metric(current / "memory.current")
        levels.append({"group": str(current.relative_to(root)),
                       "memory_max": limit, "memory_current": usage})
        if current == root:
            break
        current = current.parent
    limits = [x["memory_max"] for x in levels if isinstance(x["memory_max"], int)]
    headroom = [max(0, x["memory_max"] - x["memory_current"])
                for x in levels if isinstance(x["memory_max"], int)
                and isinstance(x["memory_current"], int)]
    complete = all(x["memory_max"] is not None and
                   (x["memory_max"] == "max" or isinstance(x["memory_current"], int))
                   for x in levels)
    return {"schema": 1, "levels": levels,
            "visible_memory_ceiling_bytes": min(limits) if limits else None,
            "visible_headroom_bytes": min(headroom) if complete and headroom else None,
            "visible_accounting_complete": complete,
            "allocation_authorized": False}

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, required=True)
    parser.add_argument("--group", type=Path, required=True)
    args = parser.parse_args()
    print(json.dumps(inspect(args.root, args.group)))
