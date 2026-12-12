import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from inventory import inspect_segments, inspect_retention
from persistence import persist_segment
rows = [{"monotonic_ns": 1, "snapshot": {"schema": 1, "allocation_authorized": False}}]
with tempfile.TemporaryDirectory() as root:
    directory = Path(root)
    a, b = [f"segment-{i:020d}.dioe" for i in (1, 2)]
    persist_segment(directory, b, rows)
    persist_segment(directory, a, rows)
    result = inspect_segments(directory)
    assert [r[0] for r in result["segments"]] == [a, b]
    assert inspect_retention(directory, 1)["plan"]["remove_candidates"] == [a]
    assert (directory / a).exists()
    (directory / "segment-00000000000000000003.dioe").write_bytes(b"bad")
    (directory / "segment-00000000000000000004.dioe").symlink_to(directory / a)
    (directory / "unknown.dioe").write_bytes(b"bad")
    result = inspect_retention(directory)
    assert len(result["inventory"]["rejected"]) == 3
    assert result["plan"] is None
    assert result["inventory"]["deletion_authorized"] is False
