import os
import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from recovery import inspect_pending
from segment import encode_segment
rows = [{"monotonic_ns": 1, "snapshot": {"schema": 1, "allocation_authorized": False}}]
with tempfile.TemporaryDirectory() as root:
    directory = Path(root)
    names = [".pending-" + str(i)*32 for i in range(6)]
    (directory / names[0]).write_bytes(encode_segment(rows))
    (directory / names[1]).write_bytes(b"bad")
    (directory / names[2]).symlink_to(directory / names[0])
    (directory / names[3]).mkdir()
    os.mkfifo(directory / names[4])
    (directory / names[5]).touch()
    (directory / ".pending-invalid").touch()
    before = sorted(p.name for p in directory.iterdir())
    result = inspect_pending(directory)
    statuses = {r["name"]: r["status"] for r in result["pending"]}
    assert statuses == dict(zip(names + [".pending-invalid"], ["valid_pending", "corrupt", "unreadable", "invalid_file", "invalid_file", "invalid_file", "invalid_name"]))
    fd_count = len(os.listdir("/proc/self/fd"))
    for _ in range(32):
        assert inspect_pending(directory) == result
    assert len(os.listdir("/proc/self/fd")) == fd_count
    assert result["mutation_authorized"] is False
    assert sorted(p.name for p in directory.iterdir()) == before
