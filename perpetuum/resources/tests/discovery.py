import sys
import tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "cgroups"))
from discovery import locate, cpu_quota, sample

with tempfile.TemporaryDirectory() as directory:
    root = Path(directory)
    child = root / "child"
    child.mkdir()
    mount = "29 23 0:26 / /sys/fs/cgroup rw - cgroup2 cgroup rw"
    assert locate("0::/child", mount, root) == child
    assert locate("0::/../child", mount, root) is None
    assert locate("0::/child", mount.replace(" / /sys", " /hidden /sys"), root) is None
    (root / "cpu.max").write_text("150000 100000")
    (child / "cpu.max").write_text("200000 100000")
    assert cpu_quota(root, child) == 1500
    (root / "cpu.max").write_text("max 100000")
    assert cpu_quota(root, child) == 2000
    (child / "cpu.max").write_text("1000 0")
    assert cpu_quota(root, child) is None
    (child / "cpu.max").unlink()
    assert cpu_quota(root, child) is None
assert sample()["allocation_authorized"] is False
