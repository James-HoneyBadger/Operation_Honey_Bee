# SPDX-License-Identifier: MIT
"""Synthetic cabinet selection only; no actual vendor media used."""
import hashlib
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import build_media


def cabinet(body):
    return b"MSCF" + bytes(4) + struct.pack("<I", 36 + len(body)) + bytes(24) + body


class PayloadTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.source = self.root / "synthetic.bin"
        self.target = self.root / "extracted.cab"
        self.valid = cabinet(b"target bytes")

    def extract(self, data):
        self.source.write_bytes(data)
        with patch.object(build_media, "PAYLOAD_HASH", hashlib.sha256(self.valid).hexdigest()):
            build_media.get_payload(self.source, self.target)

    def test_exact_candidate(self):
        self.extract(self.valid)
        self.assertEqual(self.target.read_bytes(), self.valid)

    def test_candidate_after_prefix_and_wrong_digest(self):
        self.extract(b"prefix" + cabinet(b"wrong bytes") + b"middle" + self.valid + b"suffix")
        self.assertEqual(self.target.read_bytes(), self.valid)

    def test_reject_malformed_or_unmatched(self):
        cases = [b"no signature", b"MSCF", b"MSCF"+bytes(7),
                 b"MSCF"+bytes(4)+struct.pack("<I", 20)+bytes(24),
                 b"MSCF"+bytes(4)+struct.pack("<I", 1000)+bytes(24),
                 cabinet(b"wrong bytes")]
        for data in cases:
            with self.subTest(data=data), self.assertRaises(SystemExit):
                self.extract(data)
            self.assertFalse(self.target.exists())

    def test_existing_target_not_changed_on_failure(self):
        self.target.write_bytes(b"keep")
        with self.assertRaises(SystemExit):
            self.extract(cabinet(b"wrong"))
        self.assertEqual(self.target.read_bytes(), b"keep")


if __name__ == "__main__":
    unittest.main()
