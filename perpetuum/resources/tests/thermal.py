import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "thermal"))
from thermal import discover_thermal, discover_zones
with tempfile.TemporaryDirectory() as directory:
    root = Path(directory)
    assert discover_thermal(root) == []
    assert discover_thermal(root / "missing") is None
    dev = root / "hwmon0"
    dev.mkdir()
    (dev / "name").write_text("coretemp")
    (dev / "temp1_input").write_text("42000")
    (dev / "temp1_label").write_text("Package id 0")
    (dev / "temp2_input").write_text("-1000")
    (dev / "temp3_input").write_text("bad")
    (dev / "temp4_input").write_text("-273151")
    (dev / "temp1_max").write_text("90000")
    sensors = discover_thermal(root)
    assert len(sensors) == 4
    assert [s["temperature_millicelsius"] for s in sensors] == [42000, -1000, None, None]
    assert sensors[0]["label"] == "Package id 0"
    assert sensors[0]["driver_name"] == "coretemp"
    assert discover_zones(root) == []
    assert discover_zones(root / "missing") is None
    zone = root / "thermal_zone0"
    zone.mkdir()
    (zone / "temp").write_text("51000")
    (zone / "type").write_text("cpu")
    assert discover_zones(root) == [{"device": "thermal_zone0", "type": "cpu",
                                     "temperature_millicelsius": 51000}]
    (zone / "temp").write_text("invalid")
    assert discover_zones(root)[0]["temperature_millicelsius"] is None
