import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from segment import encode_segment, decode_segment

def record(stamp):
    return {"monotonic_ns": stamp, "snapshot": {"schema": 1, "allocation_authorized": False}}

rows = [record(0), record(10)]
data = encode_segment(rows)
assert decode_segment(data) == rows
assert encode_segment(decode_segment(data)) == data
for invalid in [b"", data[:-1], data + b"x", b"X" + data[1:]]:
    try:
        decode_segment(invalid)
    except ValueError:
        pass
    else:
        raise AssertionError("corrupt segment accepted")
for invalid in [[], [record(1), record(1)], [record(True)], [record(i) for i in range(257)],
                [{"monotonic_ns": 1, "snapshot": {"schema": 1, "allocation_authorized": True}}]]:
    try:
        encode_segment(invalid)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid history accepted")
