# SPDX-License-Identifier: MIT
"""Verify builder check-only behavior without running extraction or guests."""
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import build_media
import sp5_preflight


class BuilderCheckTests(unittest.TestCase):
    def test_delegation_and_exit_status(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            existing = root / "existing.iso"
            existing.write_bytes(b"unchanged")
            absent = root / "new" / "output.iso"
            for status in (0, 1, 2):
                for output in (existing, absent):
                    with self.subTest(status=status, output=output), \
                         patch.object(sp5_preflight, "main", return_value=status) as preflight, \
                         patch.object(build_media, "run", side_effect=AssertionError("build invoked")), \
                         patch.object(build_media, "verify", side_effect=AssertionError("build verify invoked")):
                        self.assertEqual(build_media.main(["--check-only", "--inputs", tmp,
                                                          "--output", str(output)]), status)
                        preflight.assert_called_once_with(["--inputs", tmp])
                        self.assertEqual(existing.read_bytes(), b"unchanged")
                        self.assertFalse(absent.parent.exists())

    def test_cli_matches_preflight(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            output = root / "never-create" / "media.iso"
            for inputs in (root, root / "absent"):
                args = ["--inputs", str(inputs)]
                preflight = subprocess.run([sys.executable, str(ROOT / "tools/sp5_preflight.py"), *args],
                                           capture_output=True, timeout=10)
                builder = subprocess.run([sys.executable, str(ROOT / "tools/build_media.py"), *args,
                                          "--check-only", "--output", str(output)],
                                         capture_output=True, timeout=10)
                self.assertIn(preflight.returncode, (1, 2))
                self.assertEqual((builder.returncode, builder.stdout, builder.stderr),
                                 (preflight.returncode, preflight.stdout, preflight.stderr))
                self.assertFalse(output.parent.exists())

    def test_normal_build_refuses_existing_output(self):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / "existing.iso"
            output.write_bytes(b"unchanged")
            with patch.object(sp5_preflight, "main") as preflight, self.assertRaises(SystemExit) as error:
                build_media.main(["--output", str(output)])
            self.assertIn("Output exists", str(error.exception))
            preflight.assert_not_called()
            self.assertEqual(output.read_bytes(), b"unchanged")


if __name__ == "__main__":
    unittest.main()
