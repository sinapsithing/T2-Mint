"""Bounded retrospective robust anomaly statistics."""
from statistics import median

def robust_anomalies(values, threshold=3.5):
    if type(threshold) not in (int, float) or not 0 < threshold <= 100:
        raise ValueError("invalid threshold")
    samples = []
    total = 0
    for value in values:
        total += 1
        if total > 4096:
            raise ValueError("series exceeds capacity")
        if type(value) in (int, float) and 0 <= value <= (1 << 64)-1:
            samples.append((total-1, float(value)))
    center = median(v for _, v in samples) if samples else None
    mad = median(abs(v-center) for _, v in samples) if samples else None
    result = {"total": total, "count": len(samples), "median": center,
              "mad": mad, "threshold": threshold, "status": "insufficient",
              "outliers": []}
    if len(samples) < 5:
        return result
    if mad == 0:
        result["status"] = "zero_mad"
        return result
    result["status"] = "evaluated"
    for index, value in samples:
        # Compare before division to avoid overflowing on tiny scales.
        delta = value-center
        if abs(delta)*0.6744897501960817 > threshold*mad:
            result["outliers"].append({"index": index, "direction": "high" if delta > 0 else "low"})
    return result
