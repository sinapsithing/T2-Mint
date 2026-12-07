import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "cgroups"))
from accounting import inspect

with tempfile.TemporaryDirectory() as directory:
    root = Path(directory)
    child = root / "child"
    child.mkdir()
    for path, limit, usage in [(root, "1000", "900"), (child, "800", "100")]:
        (path / "memory.max").write_text(limit)
        (path / "memory.current").write_text(usage)
    result = inspect(root, child)
    assert result["visible_memory_ceiling_bytes"] == 800
    assert result["visible_headroom_bytes"] == 100
    assert result["allocation_authorized"] is False
    (root / "memory.current").unlink()
    assert inspect(root, child)["visible_headroom_bytes"] is None
    (root / "memory.max").write_text("max")
    assert inspect(root, child)["visible_headroom_bytes"] == 700
    (child / "memory.current").write_text("900")
    assert inspect(root, child)["visible_headroom_bytes"] == 0
    try:
        inspect(child, root)
    except ValueError:
        pass
    else:
        raise AssertionError("outside hierarchy accepted")
