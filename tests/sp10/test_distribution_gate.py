import hashlib
import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from sp10_distribution_gate import verify

class DistributionGateTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.stage = Path(self.tmp.name)
        self.file = self.stage / "tool.bin"
        self.file.write_bytes(b"synthetic")
        self.digest = hashlib.sha256(b"synthetic").hexdigest()
        self.row = dict(name="tool.bin", sha256=self.digest, license="synthetic",
                        provenance="test only", review="fixture", source_and_notices="fixture")
        self.blocked = {"BWC.WLU": hashlib.sha256(b"restricted").hexdigest()}
    def run_gate(self, rows=None):
        return verify(self.stage, [self.row] if rows is None else rows, self.blocked)
    def test_valid(self):
        self.assertEqual(self.run_gate(), 1)
    def test_empty(self):
        with self.assertRaises(ValueError): self.run_gate([])
    def test_missing(self):
        self.file.unlink()
        with self.assertRaises(ValueError): self.run_gate()
    def test_extra(self):
        (self.stage / "extra").write_bytes(b"x")
        with self.assertRaises(ValueError): self.run_gate()
    def test_tamper(self):
        self.file.write_bytes(b"tampered")
        with self.assertRaises(ValueError): self.run_gate()
    def test_symlink(self):
        self.file.unlink()
        self.file.symlink_to("/dev/null")
        with self.assertRaises(ValueError): self.run_gate()
    def test_blocked_name(self):
        self.row["name"] = "bwc.wlu"
        with self.assertRaises(ValueError): self.run_gate()
    def test_blocked_hash_renamed(self):
        self.row["sha256"] = self.blocked["BWC.WLU"]
        self.file.write_bytes(b"restricted")
        with self.assertRaises(ValueError): self.run_gate()
    def test_incomplete_review(self):
        self.row["review"] = ""
        with self.assertRaises(ValueError): self.run_gate()
    def test_case_duplicate(self):
        with self.assertRaises(ValueError): self.run_gate([self.row, dict(self.row, name="TOOL.bin")])
    def test_path_escape(self):
        self.row["name"] = "../tool.bin"
        with self.assertRaises(ValueError): self.run_gate()

if __name__ == "__main__":
    unittest.main()
