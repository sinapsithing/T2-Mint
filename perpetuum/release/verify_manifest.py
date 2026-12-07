"""Validate development release metadata; never certify a bootable image."""
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
manifest = json.loads((root / "release/release.manifest.json").read_text())
expected = {"communication", "builder", "state", "intelligence", "overlay", "image-builder", "services", "resources"}
modules = manifest["modules"]
if manifest["schema"] != 1 or manifest["channel"] != "development":
    raise SystemExit("Invalid development manifest")
if set(modules) != expected or len(modules) != len(expected):
    raise SystemExit("Module inventory mismatch")
for module in modules:
    if not (root / module / "CMakeLists.txt").is_file():
        raise SystemExit("Missing module: " + module)
for key in ("ai_required", "boot_verified", "hardware_certified", "release_ready"):
    if manifest.get(key) is not False:
        raise SystemExit("Unsupported certification: " + key)
print("Development manifest verified; boot and hardware remain unverified.")
