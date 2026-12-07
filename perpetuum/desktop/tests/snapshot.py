import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "resources" / "gpu"))
from snapshot import snapshot

with tempfile.TemporaryDirectory() as directory:
    root = Path(directory)
    result = snapshot(Path(sys.argv[1]), root)
    assert result["host"]["schema"] == 1
    assert result["gpu"]["devices"] == []
    assert result["allocation_authorized"] is False
    result = snapshot(root / "missing", root / "missing")
    assert result["host"] is None and result["gpu"] is None
    assert result["allocation_authorized"] is False
