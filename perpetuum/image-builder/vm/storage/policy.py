"""Pure resource admission policy; no mutation."""
GIB = 1024**3

def classify(free_bytes, policy):
    if free_bytes < 0:
        raise ValueError("negative capacity")
    if free_bytes < policy["critical_free_gib"] * GIB:
        return "critical"
    if free_bytes < policy["warning_free_gib"] * GIB:
        return "warning"
    if free_bytes < policy["min_free_gib"] * GIB:
        return "restricted"
    return "ready"
