#!/usr/bin/env python3
"""Finite local observatory sampling session."""
import argparse
import json
import time
from pathlib import Path
from history import SnapshotHistory

def sample_session(collect, count, interval_ms, clock=time.monotonic_ns, sleep=time.sleep):
    if type(count) is not int or not 1 <= count <= 256:
        raise ValueError("count must be 1..256")
    if type(interval_ms) is not int or not 100 <= interval_ms <= 10000:
        raise ValueError("interval must be 100..10000 ms")
    history = SnapshotHistory(count)
    rejected = 0
    for index in range(count):
        if index:
            sleep(interval_ms / 1000)
        value = collect()
        if not history.append(clock(), value):
            rejected += 1
    return {"schema": 1, "attempted": count, "rejected": rejected,
            "records": history.records(), "allocation_authorized": False}

def main():
    from snapshot import snapshot
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--summary", action="store_true")
    parser.add_argument("--count", type=int, default=10)
    parser.add_argument("--interval-ms", type=int, default=1000)
    args = parser.parse_args()
    binary = Path(__file__).resolve().with_name("dioe-observatory")
    try:
        result = sample_session(lambda: snapshot(binary, Path("/sys/bus/pci/devices")),
                                args.count, args.interval_ms)
    except ValueError as exc:
        parser.error(str(exc))
    if args.summary:
        from metric_summary import summarize_records
        result["summary"] = summarize_records(result["records"])
    print(json.dumps(result, allow_nan=False))

if __name__ == "__main__":
    main()
