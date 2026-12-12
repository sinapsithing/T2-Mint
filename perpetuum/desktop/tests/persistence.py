import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from persistence import persist_segment
from segment import decode_segment

rows = [{"monotonic_ns": 1, "snapshot": {"schema": 1, "allocation_authorized": False}}]
with tempfile.TemporaryDirectory() as root:
    directory = Path(root)
    persist_segment(directory, "session-1.dioe", rows)
    target = directory / "session-1.dioe"
    original = target.read_bytes()
    assert decode_segment(original) == rows
    assert target.stat().st_mode & 0o777 == 0o600
    try:
        persist_segment(directory, target.name, rows)
    except FileExistsError:
        pass
    else:
        raise AssertionError("existing segment replaced")
    assert target.read_bytes() == original
    assert list(directory.iterdir()) == [target]
    for name in ["../escape.dioe", "/escape.dioe", "bad"]:
        try:
            persist_segment(directory, name, rows)
        except ValueError:
            pass
        else:
            raise AssertionError("invalid name accepted")
    link = directory / "link.dioe"
    link.symlink_to(target)
    try:
        persist_segment(directory, link.name, rows)
    except FileExistsError:
        pass
    else:
        raise AssertionError("symlink replaced")
    assert link.is_symlink() and target.read_bytes() == original
    assert not list(directory.glob(".pending-*"))
