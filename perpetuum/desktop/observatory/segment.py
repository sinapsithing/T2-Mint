"""Versioned bounded history segment codec; no filesystem operations."""
import hashlib
import hmac
import json

MAX_BYTES = 16 * 1024 * 1024
MAX_RECORDS = 256
MAGIC = b"DIOE-HISTORY-1\n"

def validate(records):
    if type(records) is not list or not 1 <= len(records) <= MAX_RECORDS:
        raise ValueError("invalid record count")
    previous = -1
    for record in records:
        if type(record) is not dict or set(record) != {"monotonic_ns", "snapshot"}:
            raise ValueError("invalid record")
        stamp = record["monotonic_ns"]
        snapshot = record["snapshot"]
        if type(stamp) is not int or not previous < stamp <= (1 << 64)-1:
            raise ValueError("invalid timestamp")
        if type(snapshot) is not dict or type(snapshot.get("schema")) is not int or snapshot["schema"] != 1 or snapshot.get("allocation_authorized") is not False:
            raise ValueError("invalid snapshot")
        previous = stamp

def encode_segment(records):
    validate(records)
    try:
        payload = json.dumps(records, ensure_ascii=True, allow_nan=False,
                             separators=(",", ":"), sort_keys=True).encode("ascii")
    except (TypeError, ValueError, RecursionError, OverflowError) as exc:
        raise ValueError("invalid payload") from exc
    if len(payload) > MAX_BYTES:
        raise ValueError("segment exceeds capacity")
    return MAGIC + hashlib.sha256(payload).hexdigest().encode("ascii") + b"\n" + payload

def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError("duplicate key")
        result[key] = value
    return result

def reject_constant(value):
    raise ValueError("nonfinite constant")

def decode_segment(data):
    if type(data) is not bytes or len(data) > MAX_BYTES + len(MAGIC) + 65 or not data.startswith(MAGIC):
        raise ValueError("invalid segment envelope")
    digest, sep, payload = data[len(MAGIC):].partition(b"\n")
    if not sep or not hmac.compare_digest(digest, hashlib.sha256(payload).hexdigest().encode("ascii")):
        raise ValueError("segment checksum mismatch")
    try:
        records = json.loads(payload.decode("ascii"), object_pairs_hook=unique_object,
                             parse_constant=reject_constant)
        validate(records)
        if encode_segment(records) != data:
            raise ValueError("noncanonical segment")
    except (TypeError, ValueError, RecursionError, OverflowError) as exc:
        raise ValueError("invalid segment payload") from exc
    return records
