"""Read-only Linux hwmon temperature inventory."""
import re
from pathlib import Path

def read_text(path):
    try:
        with path.open() as stream:
            value = stream.read(257).strip()
        return value if len(value) <= 256 else None
    except (OSError, UnicodeError):
        return None

def discover_thermal(root):
    sensors = []
    try:
        devices = sorted(root.iterdir())
    except OSError:
        return None
    for device in devices:
        if not re.fullmatch(r"hwmon[0-9]+", device.name):
            continue
        name = read_text(device / "name")
        try:
            entries = sorted(device.iterdir())
        except OSError:
            continue
        for entry in entries:
            match = re.fullmatch(r"(temp[0-9]+)_input", entry.name)
            if not match:
                continue
            raw = read_text(entry)
            value = None
            if raw is not None and re.fullmatch(r"-?[0-9]{1,9}", raw):
                n = int(raw)
                if -273150 <= n <= 1000000:
                    value = n
            sensors.append({"device": device.name, "driver_name": name,
                            "channel": match[1],
                            "label": read_text(device / (match[1] + "_label")),
                            "temperature_millicelsius": value})
    return sensors

def discover_zones(root):
    """Return thermal-zone readings separately; do not deduplicate hwmon."""
    try:
        devices = sorted(root.iterdir())
    except OSError:
        return None
    zones = []
    for device in devices:
        if not re.fullmatch(r"thermal_zone[0-9]+", device.name):
            continue
        raw = read_text(device / "temp")
        value = None
        if raw is not None and re.fullmatch(r"-?[0-9]{1,9}", raw):
            n = int(raw)
            if -273150 <= n <= 1000000:
                value = n
        zones.append({"device": device.name, "type": read_text(device / "type"),
                      "temperature_millicelsius": value})
    return zones
