import json
import subprocess
import sys
import tempfile
from pathlib import Path

with tempfile.TemporaryDirectory() as directory:
    result = json.loads(subprocess.check_output([sys.argv[1], directory]))
    assert result["schema"] == 1
    assert result["affinity_cpus"] > 0
    assert result["host_memory_available_bytes"] > 0
    assert result["filesystem_available_bytes"] >= 0
    assert result["cgroup_effective_limits"] is None
    assert result["allocation_authorized"] is False
    assert subprocess.run([sys.argv[1], str(Path(directory) / "missing")]).returncode == 3
    assert subprocess.run([sys.argv[1], directory, "extra"]).returncode == 2
