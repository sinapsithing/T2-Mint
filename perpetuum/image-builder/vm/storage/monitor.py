"""Read-only host storage telemetry."""
import shutil
from pathlib import Path
from .policy import classify

def inspect(directory, policy):
    directory = Path(directory)
    disk = directory / "perpetuum.qcow2"
    usage = shutil.disk_usage(directory)
    if disk.is_symlink():
        raise ValueError("symlink disk refused")
    st = disk.stat() if disk.exists() else None
    return {"free_bytes": usage.free, "total_bytes": usage.total,
            "disk_file_bytes": st.st_size if st else 0,
            "disk_allocated_bytes": st.st_blocks * 512 if st else 0,
            "state": classify(usage.free, policy)}
