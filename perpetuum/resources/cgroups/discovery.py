"""Conservative self cgroup v2 discovery for the standard Linux mount."""
import json
from pathlib import Path
from accounting import inspect

def locate(cgroup, mountinfo, root):
    paths = [line[3:] for line in cgroup.splitlines() if line.startswith("0::")]
    if len(paths) != 1:
        return None
    mounts = []
    for line in mountinfo.splitlines():
        left, sep, right = line.partition(" - ")
        fields = left.split()
        if sep and len(fields) >= 5 and right.split()[:1] == ["cgroup2"]:
            mounts.append((fields[3], fields[4]))
    if mounts != [("/", "/sys/fs/cgroup")]:
        return None
    path = paths[0]
    if not path.startswith("/") or any(p in (".", "..") for p in path.split("/")):
        return None
    root = root.resolve(strict=True)
    group = (root / path.lstrip("/")).resolve(strict=True)
    return group if group.is_relative_to(root) and group.is_dir() else None

def cpu_quota(root, group):
    root, group = root.resolve(), group.resolve()
    if not group.is_relative_to(root):
        raise ValueError("outside hierarchy")
    limits = []
    current = group
    while True:
        try:
            q, p = (current / "cpu.max").read_text().split()
            if not p.isascii() or not p.isdecimal() or not 0 < int(p) <= 2**64-1:
                return None
            if q != "max":
                if not q.isascii() or not q.isdecimal() or not 0 < int(q) <= 2**64-1:
                    return None
                limits.append(int(q)*1000//int(p))
        except (OSError, ValueError):
            return None
        if current == root:
            break
        current = current.parent
    return min(limits) if limits else None

def sample():
    root = Path("/sys/fs/cgroup")
    result = {"schema": 1, "memory": None, "visible_cpu_quota_millicores": None,
              "allocation_authorized": False}
    try:
        group = locate(Path("/proc/self/cgroup").read_text(),
                       Path("/proc/self/mountinfo").read_text(), root)
        if group is not None:
            result["memory"] = inspect(root, group)
            result["visible_cpu_quota_millicores"] = cpu_quota(root, group)
    except (OSError, ValueError, RuntimeError):
        pass
    return result

if __name__ == "__main__":
    print(json.dumps(sample()))
