import math
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from entropy import histogram_entropy
s = histogram_entropy([0, 25, 50, 75, 100, None, True, float("nan"), 101], bins=4)
assert s["histogram"] == [1, 1, 1, 2]
assert s["count"] == 5 and s["total"] == 9
assert math.isclose(s["entropy_bits"], 1.9219280948873623)
assert histogram_entropy([0, 25, 50, 75], bins=4)["normalized_entropy"] == 1
assert histogram_entropy([100, 100])["entropy_bits"] == 0
assert histogram_entropy([None])["entropy_bits"] is None
for values, upper, bins in [([], 0, 10), ([], 100, True), ([], float("inf"), 10), (range(4097), 100, 10)]:
    try:
        histogram_entropy(values, upper, bins)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid input accepted")
