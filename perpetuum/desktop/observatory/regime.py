"""Advisory classification of bounded percentage telemetry."""
from statistics_core import summarize
from temporal import temporal_summary
from entropy import histogram_entropy

def classify_regime(points):
    rows = []
    for point in points:
        if len(rows) >= 4096:
            raise ValueError("series exceeds capacity")
        stamp, value = point
        valid = type(value) in (int, float) and 0 <= value <= 100
        rows.append((stamp, value if valid else None))
    values = [v for _, v in rows]
    stats = summarize(values)
    temporal = temporal_summary(rows)
    entropy = histogram_entropy(values)
    result = {"regime": "UNKNOWN", "coverage": stats["coverage"],
              "slope_per_second": temporal["slope_per_second"],
              "stddev": stats["stddev"],
              "normalized_entropy": entropy["normalized_entropy"],
              "allocation_authorized": False}
    if stats["count"] < 5 or stats["coverage"] < 0.8:
        return result
    slope = temporal["slope_per_second"]
    if slope is None:
        return result
    if stats["stddev"] >= 15 and entropy["normalized_entropy"] >= 0.5:
        result["regime"] = "VOLATILE"
    elif slope >= 0.5:
        result["regime"] = "EXPANDING"
    elif slope <= -0.5:
        result["regime"] = "CONTRACTING"
    elif stats["stddev"] <= 3:
        result["regime"] = "STABLE"
    else:
        result["regime"] = "TRANSITIONAL"
    return result
