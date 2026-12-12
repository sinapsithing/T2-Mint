import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "resources" / "gpu"))
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "resources" / "thermal"))
from snapshot import snapshot

with tempfile.TemporaryDirectory() as directory:
    root = Path(directory)
    hwmon = root / "hwmon0"
    hwmon.mkdir()
    (hwmon / "temp1_input").write_text("42000")
    zone = root / "thermal_zone0"
    zone.mkdir()
    (zone / "temp").write_text("51000")
    (zone / "type").write_text("cpu")
    result = snapshot(Path(sys.argv[1]), root, root, root)
    assert result["thermal"]["hwmon"][0]["temperature_millicelsius"] == 42000
    assert result["thermal"]["zones"][0]["temperature_millicelsius"] == 51000
    assert result["thermal"]["zones"][0]["type"] == "cpu"
    assert result["host"]["schema"] == 1
    assert result["gpu"]["devices"] == []
    assert result["allocation_authorized"] is False
    result = snapshot(root / "missing", root / "missing", root / "missing", root / "missing")
    assert result["thermal"] == {"hwmon": None, "zones": None}
    assert result["host"] is None and result["gpu"] is None
    assert result["allocation_authorized"] is False
