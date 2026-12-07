"""Bounded descriptive quantiles and time-based linear trend."""
import math

def temporal_summary(points):
    valid = []
    previous = -1
    for index, (stamp, value) in enumerate(points):
        if index >= 4096:
            raise ValueError("series exceeds capacity")
        if type(stamp) is not int or not previous < stamp <= (1 << 64)-1:
            raise ValueError("invalid monotonic timestamp")
        previous = stamp
        if type(value) in (int, float) and 0 <= value <= (1 << 64)-1:
            valid.append((stamp, float(value)))
    result = {"p50": None, "p95": None, "p99": None, "slope_per_second": None}
    if not valid:
        return result
    ordered = sorted(v for _, v in valid)
    for name, p in (("p50", .5), ("p95", .95), ("p99", .99)):
        position = (len(ordered)-1)*p
        i = int(position)
        result[name] = ordered[i] + (ordered[min(i+1, len(ordered)-1)]-ordered[i])*(position-i)
    if len(valid) >= 2:
        origin = valid[0][0]
        xs = [(t-origin)/1e9 for t, _ in valid]
        ys = [v for _, v in valid]
        mx = math.fsum(xs)/len(xs)
        my = math.fsum(ys)/len(ys)
        denominator = math.fsum((x-mx)**2 for x in xs)
        if denominator > 0:
            slope = math.fsum((x-mx)*(y-my) for x,y in zip(xs,ys))/denominator
            if math.isfinite(slope):
                result["slope_per_second"] = slope
    return result
