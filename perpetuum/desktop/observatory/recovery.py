"""Read-only pending segment diagnostics for a quiescent private directory."""
import os
import re
import stat
from segment import decode_segment
from inventory import MAX_FILE

def inspect_pending(directory):
    root = os.open(directory, os.O_RDONLY | os.O_DIRECTORY | os.O_NOFOLLOW | os.O_CLOEXEC)
    results = []
    try:
        with os.scandir(root) as entries:
            for index, entry in enumerate(entries):
                if index >= 4096:
                    raise ValueError("directory exceeds inventory capacity")
                name = entry.name
                if not name.startswith(".pending-"):
                    continue
                status = "invalid_name"
                if re.fullmatch(r"\.pending-[0-9a-f]{32}", name):
                    status = "unreadable"
                    try:
                        fd = os.open(name, os.O_RDONLY | os.O_NOFOLLOW | os.O_NONBLOCK | os.O_CLOEXEC, dir_fd=root)
                        try:
                            before = os.fstat(fd)
                            if not stat.S_ISREG(before.st_mode) or not 0 < before.st_size <= MAX_FILE:
                                status = "invalid_file"
                            else:
                                with os.fdopen(fd, "rb", closefd=False) as stream:
                                    data = stream.read(MAX_FILE+1)
                                after = os.fstat(fd)
                                if len(data) != before.st_size or (before.st_size, before.st_mtime_ns, before.st_ctime_ns) != (after.st_size, after.st_mtime_ns, after.st_ctime_ns):
                                    status = "changed"
                                else:
                                    try:
                                        decode_segment(data)
                                    except ValueError:
                                        status = "corrupt"
                                    else:
                                        status = "valid_pending"
                        finally:
                            os.close(fd)
                    except OSError:
                        status = "unreadable"
                results.append({"name": name, "status": status})
    finally:
        os.close(root)
    return {"pending": sorted(results, key=lambda row: row["name"]),
            "mutation_authorized": False}
