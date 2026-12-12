import math
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from statistics_core import summarize

s = summarize([0, 2, None, 4], 0.5)
assert s["count"] == 3 and s["total"] == 4
assert s["coverage"] == 0.75
assert s["min"] == 0 and s["max"] == 4 and s["mean"] == 2
assert math.isclose(s["population_variance"], 8 / 3)
assert math.isclose(s["stddev"], math.sqrt(8 / 3))
assert s["ewma"] == 2.5
assert summarize([])["coverage"] is None
s = summarize([None, True, float("nan"), float("inf"), -1, 1 << 64])
assert s["count"] == 0 and s["mean"] is None and s["coverage"] == 0
assert summarize([0])["population_variance"] == 0
assert summarize([(1 << 64) - 1])["max"] == (1 << 64) - 1
for values, alpha in [([1], 0), ([1], float("nan")), (range(4097), 0.1)]:
    try:
        summarize(values, alpha)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid input accepted")
