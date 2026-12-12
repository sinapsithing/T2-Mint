"""Bounded histogram entropy for nonnegative telemetry."""
import math

def histogram_entropy(values, upper=100, bins=10):
    if type(upper) not in (int, float) or not 0 < upper <= (1 << 64)-1:
        raise ValueError("invalid upper bound")
    if type(bins) is not int or not 2 <= bins <= 256:
        raise ValueError("invalid bin count")
    counts = [0] * bins
    total = count = 0
    for value in values:
        total += 1
        if total > 4096:
            raise ValueError("series exceeds capacity")
        if type(value) not in (int, float) or not 0 <= value <= upper:
            continue
        index = min(bins-1, int(value / upper * bins))
        counts[index] += 1
        count += 1
    entropy = -math.fsum((n/count)*math.log2(n/count) for n in counts if n) if count else None
    return {"count": count, "total": total, "upper": upper, "bins": bins,
            "histogram": counts, "entropy_bits": entropy,
            "normalized_entropy": min(1.0, max(0.0, entropy/math.log2(bins))) if count else None}
