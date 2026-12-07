import tempfile
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "gpu"))
from discovery import discover

with tempfile.TemporaryDirectory() as directory:
    root = Path(directory)
    for address, cls, vendor in [
        ("0000:01:00.0", "0x030000", "0x1002"),
        ("0000:00:02.0", "0x030000", "0x8086"),
        ("0000:02:00.0", "0x020000", "0x10de"),
    ]:
        path = root / address
        path.mkdir()
        (path / "class").write_text(cls)
        (path / "vendor").write_text(vendor)
        (path / "device").write_text("0x1234")
    amd = root / "0000:01:00.0"
    (amd / "mem_info_vram_total").write_text("4294967296")
    (amd / "mem_info_vram_used").write_text("1073741824")
    (amd / "gpu_busy_percent").write_text("42")
    driver = root / "amdgpu"
    driver.mkdir()
    (amd / "driver").symlink_to(driver)
    result = discover(root)
    assert [d["vendor"] for d in result["devices"]] == ["Intel", "AMD"]
    assert result["devices"][0]["reported_vram_bytes"] is None
    assert result["devices"][1]["reported_vram_bytes"] == 4294967296
    assert result["devices"][1]["driver"] == "amdgpu"
    assert all(d["compute_ready"] is None for d in result["devices"])
    assert result["allocation_authorized"] is False
    assert result["devices"][1]["derived_vram_available_bytes"] == 3221225472
    assert result["devices"][1]["gpu_busy_percent"] == 42
    assert result["devices"][0]["gpu_busy_percent"] is None
    (amd / "mem_info_vram_used").write_text("4294967297")
    (amd / "gpu_busy_percent").write_text("101")
    device = discover(root)["devices"][1]
    assert device["derived_vram_available_bytes"] is None
    assert device["gpu_busy_percent"] is None
    (amd / "mem_info_vram_total").write_text("18446744073709551616")
    (amd / "mem_info_vram_used").write_text("0")
    device = discover(root)["devices"][1]
    assert device["reported_vram_bytes"] is None
    assert device["reported_vram_used_bytes"] == 0
    assert device["derived_vram_available_bytes"] is None
