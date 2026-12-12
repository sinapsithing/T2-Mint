import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from sampler import sample_session

stamps = iter([1, 2, 3])
values = iter([{"schema": 1, "allocation_authorized": False}, None,
               {"schema": 1, "allocation_authorized": False}])
delays = []
result = sample_session(lambda: next(values), 3, 250,
                        lambda: next(stamps), delays.append)
assert delays == [0.25, 0.25]
assert result["attempted"] == 3 and result["rejected"] == 1
assert [r["monotonic_ns"] for r in result["records"]] == [1, 3]
assert result["allocation_authorized"] is False
for count, interval in [(0, 100), (257, 100), (1, 99), (1, 10001), (True, 100)]:
    try:
        sample_session(lambda: None, count, interval)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid configuration accepted")
