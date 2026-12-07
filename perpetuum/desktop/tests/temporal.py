import math
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from temporal import temporal_summary
s = temporal_summary([(0, 0), (1000000000, None), (2000000000, 4), (5000000000, 10)])
assert s["p50"] == 4
assert math.isclose(s["p95"], 9.4)
assert math.isclose(s["p99"], 9.88)
assert math.isclose(s["slope_per_second"], 2)
assert temporal_summary([(0, 0)])["slope_per_second"] is None
assert temporal_summary([(0, float("nan"))])["p50"] is None
assert temporal_summary([(0, 4), (1, 4)])["slope_per_second"] == 0
for points in ([(1, 0), (1, 2)], [(-1, 0)], [(i, 0) for i in range(4097)]):
    try:
        temporal_summary(points)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid series accepted")
