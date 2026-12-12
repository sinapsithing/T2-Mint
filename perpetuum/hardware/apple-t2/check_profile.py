import json
import sys
from pathlib import Path

def check(inventory, profile):
    h = inventory["hardware"]
    results = []
    for expected in profile["expected_devices"]:
        matches = [d for d in h["pci_devices"] if d["vendor"] == expected["vendor"] and d["device"] == expected["device"]]
        status = "not_detected" if not matches else ("driver_bound" if any(d["driver"] == expected["expected_driver"] for d in matches) else "driver_unconfirmed")
        results.append({"role": expected["role"], "status": status})
    return {"profile_matches": h["product_name"] == profile["product_name"] and inventory["architecture"] == profile["architecture"], "devices": results, "manual_checks_pending": profile["required_manual_checks"], "certified": False}

if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: check_profile.py INVENTORY_JSON")
    profile = json.loads(Path(__file__).with_name("profile.json").read_text())
    print(json.dumps(check(json.loads(Path(sys.argv[1]).read_text()), profile), indent=2))
