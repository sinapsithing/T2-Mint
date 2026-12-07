"""Bounded single-owner history of read-only observatory snapshots."""
from collections import deque
import json

class SnapshotHistory:
    def __init__(self, capacity=256):
        if type(capacity) is not int or not 1 <= capacity <= 4096:
            raise ValueError("invalid capacity")
        self._records = deque(maxlen=capacity)
        self._last = -1

    def append(self, monotonic_ns, snapshot):
        if type(monotonic_ns) is not int or not self._last < monotonic_ns <= (1 << 64) - 1:
            return False
        if not isinstance(snapshot, dict) or snapshot.get("schema") != 1 or snapshot.get("allocation_authorized") is not False:
            return False
        try:
            encoded = json.dumps(snapshot, allow_nan=False, separators=(",", ":"))
        except (ValueError, TypeError, RecursionError, OverflowError):
            return False
        if len(encoded) > 65536:
            return False
        self._records.append((monotonic_ns, encoded))
        self._last = monotonic_ns
        return True

    def records(self):
        return [{"monotonic_ns": stamp, "snapshot": json.loads(data)}
                for stamp, data in self._records]
