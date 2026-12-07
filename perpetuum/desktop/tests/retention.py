import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from retention import plan_retention
rows = [("c.dioe", 3, 30), ("a.dioe", 1, 10), ("b.dioe", 2, 20)]
p = plan_retention(rows, 2, 50)
assert p["remove_candidates"] == ["a.dioe"] and p["keep"] == ["b.dioe", "c.dioe"]
assert p["after_bytes"] == 50 and p["within_budget"]
assert p["deletion_authorized"] is False
p = plan_retention(rows, 3, 25)
assert p["keep"] == ["c.dioe"] and not p["within_budget"]
assert plan_retention([])["within_budget"]
assert plan_retention(rows, 3, 60)["remove_candidates"] == []
for invalid in [rows + [rows[0]], [("x.dioe", 1, 0)], [("../x.dioe", 1, 1)],
                [("a.dioe", 1, 1), ("b.dioe", 1, 1)]]:
    try:
        plan_retention(invalid)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid inventory accepted")
