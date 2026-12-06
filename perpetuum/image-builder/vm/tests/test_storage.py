import unittest
from storage.policy import classify, GIB
from storage.snapshot import plan
from storage.monitor import inspect
import tempfile
from pathlib import Path

P = {"min_free_gib":40,"warning_free_gib":20,"critical_free_gib":10}
class StorageTests(unittest.TestCase):
    def test_boundaries(self):
        for n, state in [(0,"critical"),(10,"warning"),(20,"restricted"),(40,"ready")]:
            self.assertEqual(classify(n*GIB,P),state)
    def test_snapshot(self):
        self.assertFalse(plan("critical")["allowed"])
        self.assertTrue(plan("ready")["allowed"])
    def test_empty(self):
        with tempfile.TemporaryDirectory() as d:
            self.assertEqual(inspect(d,P)["disk_allocated_bytes"],0)
    def test_symlink(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d)/"perpetuum.qcow2").symlink_to("/nonexistent")
            with self.assertRaises(ValueError): inspect(d,P)
