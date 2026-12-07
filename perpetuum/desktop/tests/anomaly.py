import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from anomaly import robust_anomalies
s = robust_anomalies([0, 49, 50, None, 51, 52, 100])
assert s["median"] == 50.5 and s["mad"] == 1.5
assert s["status"] == "evaluated"
assert s["outliers"] == [{"index": 0, "direction": "low"}, {"index": 6, "direction": "high"}]
assert robust_anomalies([1, 1, 1, 1, 100])["status"] == "zero_mad"
assert robust_anomalies([None, True, float("nan"), 0])["status"] == "insufficient"
assert robust_anomalies([0, 1, 2, 3, 4])["outliers"] == []
for values, threshold in [([], 0), ([], float("nan")), (range(4097), 3.5)]:
    try:
        robust_anomalies(values, threshold)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid input accepted")
