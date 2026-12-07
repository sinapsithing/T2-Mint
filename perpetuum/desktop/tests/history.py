import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from history import SnapshotHistory

h = SnapshotHistory(2)
s = {"schema": 1, "allocation_authorized": False, "host": None}
assert h.append(0, s)
s["host"] = {"cpu": 0}
assert h.append(1, s)
assert h.records()[0]["snapshot"]["host"] is None
assert not h.append(1, s)
assert not h.append(2, dict(s, allocation_authorized=True))
assert not h.append(2, dict(s, host=float("nan")))
assert not h.append(2, dict(s, host="x" * 65536))
assert h.append(2, s)
assert [r["monotonic_ns"] for r in h.records()] == [1, 2]
h.records()[0]["snapshot"]["host"]["cpu"] = 99
assert h.records()[0]["snapshot"]["host"]["cpu"] == 0
for capacity in (0, 4097, True):
    try:
        SnapshotHistory(capacity)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid capacity accepted")
