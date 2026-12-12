import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from regime import classify_regime

def classify(values):
    result = classify_regime((i*1000000000, v) for i, v in enumerate(values))
    assert result["allocation_authorized"] is False
    return result["regime"]

assert classify([50]*5) == "STABLE"
assert classify([10, 11, 12, 13, 14]) == "EXPANDING"
assert classify([14, 13, 12, 11, 10]) == "CONTRACTING"
assert classify([0, 100, 25, 75, 50]) == "VOLATILE"
assert classify([40, 50, 40, 50, 40]) == "TRANSITIONAL"
assert classify([0, 1, 2, 3]) == "UNKNOWN"
assert classify([0, 1, 2, 3, 4, None, None]) == "UNKNOWN"
assert classify([101]*5) == "UNKNOWN"
assert classify([]) == "UNKNOWN"
try:
    classify_regime([(1, 10), (1, 20)])
except ValueError:
    pass
else:
    raise AssertionError("duplicate timestamps accepted")
