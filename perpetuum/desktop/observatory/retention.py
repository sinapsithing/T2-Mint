"""Pure retention planner; never deletes files."""
import re

def plan_retention(segments, max_segments=64, max_bytes=256*1024*1024):
    if type(max_segments) is not int or not 1 <= max_segments <= 4096:
        raise ValueError("invalid segment limit")
    if type(max_bytes) is not int or not 1 <= max_bytes <= (1 << 64)-1:
        raise ValueError("invalid byte budget")
    rows = []
    names = set()
    sequences = set()
    for name, sequence, size in segments:
        if len(rows) >= 4096:
            raise ValueError("inventory exceeds capacity")
        if type(name) is not str or not re.fullmatch(r"[a-zA-Z0-9_-]{1,80}\.dioe", name) or name in names:
            raise ValueError("invalid or duplicate name")
        if type(sequence) is not int or not 0 <= sequence <= (1 << 64)-1 or sequence in sequences:
            raise ValueError("invalid or duplicate sequence")
        if type(size) is not int or not 1 <= size <= (1 << 64)-1:
            raise ValueError("invalid size")
        names.add(name)
        sequences.add(sequence)
        rows.append((sequence, name, size))
    rows.sort()
    total = sum(row[2] for row in rows)
    remaining = total
    remove = []
    for _, name, size in rows:
        if len(rows)-len(remove) <= max_segments and remaining <= max_bytes:
            break
        if len(rows)-len(remove) <= 1:
            break
        remove.append(name)
        remaining -= size
    return {"remove_candidates": remove, "keep": [r[1] for r in rows[len(remove):]],
            "before_bytes": total, "after_bytes": remaining,
            "within_budget": remaining <= max_bytes and len(rows)-len(remove) <= max_segments,
            "deletion_authorized": False}
