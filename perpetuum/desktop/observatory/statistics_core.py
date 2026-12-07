"""Descriptive statistics for bounded nonnegative telemetry series."""
import math

def summarize(values, alpha=0.1):
    if type(alpha) not in (int, float) or not 0 < alpha <= 1:
        raise ValueError("invalid alpha")
    count = total = 0
    mean = m2 = ewma = 0.0
    low = high = None
    for value in values:
        total += 1
        if total > 4096:
            raise ValueError("series exceeds capacity")
        if type(value) not in (int, float) or not 0 <= value <= (1 << 64) - 1:
            continue
        x = float(value)
        count += 1
        delta = x - mean
        mean += delta / count
        m2 += delta * (x - mean)
        ewma = x if count == 1 else ewma + alpha * (x - ewma)
        low = value if low is None else min(low, value)
        high = value if high is None else max(high, value)
    variance = max(0.0, m2 / count) if count else None
    return {"count": count, "total": total,
            "coverage": count / total if total else None,
            "min": low, "max": high,
            "mean": mean if count else None,
            "population_variance": variance,
            "stddev": math.sqrt(variance) if count else None,
            "ewma": ewma if count else None}
