# SPDX-License-Identifier: MIT
"""Synthetic preflight checks; never execute an installer or guest."""
import hashlib
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import sp5_preflight as preflight


class PreflightTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.digest = hashlib.sha256(b"ok").hexdigest()

    def read(self, text):
        manifest = self.root / "SHA256SUMS"
        manifest.write_text(text)
        return preflight.manifest(manifest)

    def test_inventory(self):
        (self.root / "match.exe").write_bytes(b"ok")
        (self.root / "wrong.exe").write_bytes(b"wrong")
        entries = self.read("".join(f"{self.digest} {name}\n" for name in
                                    ("wrong.exe", "missing.exe", "match.exe")))
        statuses = [(name, status) for name, status, _ in preflight.inspect(self.root, entries)]
        self.assertEqual(statuses, [("match.exe", "MATCH"), ("missing.exe", "MISSING"),
                                    ("wrong.exe", "MISMATCH")])

    def test_symlink_rejected(self):
        (self.root / "real.exe").write_bytes(b"ok")
        (self.root / "link.exe").symlink_to(self.root / "real.exe")
        self.assertEqual(list(preflight.inspect(self.root, {"link.exe": self.digest}))[0][1], "UNSAFE")

    def test_directory_rejected(self):
        (self.root / "fake.exe").mkdir()
        self.assertEqual(list(preflight.inspect(self.root, {"fake.exe": self.digest}))[0][1], "UNSAFE")

    def test_invalid_manifest(self):
        for text in ("", "abc file.exe", f"{self.digest} ../outside",
                     f"{self.digest} /absolute", f"{self.digest} C:\\Windows",
                     f"{self.digest} file.exe\n{self.digest} FILE.EXE"):
            with self.subTest(text=text), self.assertRaises(ValueError):
                self.read(text)

    def test_manifest_uppercase_hash(self):
        self.assertEqual(self.read(f"{self.digest.upper()} file.exe\n"),
                         {"file.exe": self.digest})


if __name__ == "__main__":
    unittest.main()
