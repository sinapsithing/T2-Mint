"""Read-only inventory of sequenced history segments in a trusted directory."""
import os
import re
import stat
from segment import decode_segment, MAX_BYTES, MAGIC
from retention import plan_retention

MAX_FILE = MAX_BYTES + len(MAGIC) + 65

def inspect_segments(directory):
    root = os.open(directory, os.O_RDONLY | os.O_DIRECTORY | os.O_NOFOLLOW | os.O_CLOEXEC)
    valid = []
    rejected = []
    seen = 0
    try:
        with os.scandir(root) as entries:
            for entry in entries:
                seen += 1
                if seen > 4096:
                    raise ValueError("directory exceeds inventory capacity")
                name = entry.name
                if not name.endswith(".dioe"):
                    continue
                match = re.fullmatch(r"segment-([0-9]{20})\.dioe", name)
                if not match or int(match[1]) > (1 << 64)-1:
                    rejected.append(name)
                    continue
                try:
                    fd = os.open(name, os.O_RDONLY | os.O_NOFOLLOW | os.O_NONBLOCK | os.O_CLOEXEC, dir_fd=root)
                    with os.fdopen(fd, "rb") as stream:
                        before = os.fstat(stream.fileno())
                        if not stat.S_ISREG(before.st_mode) or not 0 < before.st_size <= MAX_FILE:
                            raise ValueError("invalid file")
                        data = stream.read(MAX_FILE+1)
                        after = os.fstat(stream.fileno())
                        if len(data) != before.st_size or (before.st_size, before.st_mtime_ns, before.st_ctime_ns) != (after.st_size, after.st_mtime_ns, after.st_ctime_ns):
                            raise ValueError("file changed")
                        decode_segment(data)
                    valid.append((name, int(match[1]), len(data)))
                except (OSError, ValueError):
                    rejected.append(name)
    finally:
        os.close(root)
    return {"segments": sorted(valid, key=lambda row: row[1]),
            "rejected": sorted(rejected), "deletion_authorized": False}

def inspect_retention(directory, max_segments=64, max_bytes=256*1024*1024):
    inventory = inspect_segments(directory)
    return {"inventory": inventory,
            "plan": None if inventory["rejected"] else plan_retention(inventory["segments"], max_segments, max_bytes)}
