"""Synthetic tests only; these do not qualify any guest."""
import datetime as dt
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from sp5_evidence_gate import evaluate, A_FILES, MANUAL_FILES


class EvidenceGateTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.path = Path(self.tmp.name)
        self.base = dt.datetime(2026, 1, 1, tzinfo=dt.timezone.utc)
        self.boots = [self.rec(n*60, completed=True, boot=n, cold=n <= 10)
                      for n in range(1, 21)]
        self.soak = [self.rec(n*300, completed=n == 288) for n in range(289)]
        self.write("boots.jsonl", self.boots)
        for name, boot in zip(A_FILES, self.boots):
            self.write(name, [boot])
        self.write("B-soak.jsonl", self.soak)
        for name in MANUAL_FILES:
            (self.path / name).write_text("synthetic supporting stub\n")

    def rec(self, seconds, **extra):
        r = dict(timestamp=(self.base + dt.timedelta(seconds=seconds)).isoformat(),
                 monotonic=seconds, samples=1,
                 native_probes=dict(passed=9, total=9),
                 python_tests=dict(passed=6, total=6))
        r.update(extra)
        return r

    def write(self, name, records):
        (self.path / name).write_text("".join(json.dumps(r)+"\n" for r in records))

    def verdict(self, code):
        status, message = evaluate(self.path)
        self.assertEqual(code, status, message)
        return message

    def test_valid(self):
        self.assertIn("normalized smoke", self.verdict(0))

    def test_missing(self):
        (self.path / "A-boot20.jsonl").unlink()
        self.verdict(2)

    def test_missing_support(self):
        (self.path / "verdict.py").unlink()
        self.verdict(2)

    def test_empty_support(self):
        (self.path / "verdict.py").write_text("")
        self.verdict(1)

    def test_bad_json(self):
        (self.path / "B-soak.jsonl").write_text("not json")
        self.verdict(1)

    def test_nonobject(self):
        self.write("B-soak.jsonl", [42])
        self.verdict(1)

    def test_empty(self):
        self.write("B-soak.jsonl", [])
        self.verdict(1)

    def test_bool_numeric(self):
        self.soak[1]["monotonic"] = True
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_nan(self):
        self.soak[1]["monotonic"] = float("nan")
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_invalid_timezone(self):
        self.soak[1]["timestamp"] = "2026-01-01T00:05:00"
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_reversed_monotonic(self):
        self.soak[1]["monotonic"] = 0
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_wall_clock_short(self):
        for n, r in enumerate(self.soak):
            r["timestamp"] = self.rec(n*299)["timestamp"]
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_monotonic_short(self):
        for n, r in enumerate(self.soak):
            r["monotonic"] = n*299
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_exact_gap_limit(self):
        self.soak[1]["monotonic"] = 360
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_wall_gap(self):
        self.soak[1]["timestamp"] = self.rec(360)["timestamp"]
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_no_completion(self):
        self.soak[-1]["completed"] = False
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_early_completion(self):
        self.soak[1]["completed"] = True
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_native_missing(self):
        del self.soak[1]["native_probes"]
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_native_zero_total(self):
        self.soak[1]["native_probes"] = dict(passed=0,total=0)
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_python_failure(self):
        self.soak[1]["python_tests"]["passed"] = 5
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_duplicate_boot(self):
        self.boots[2]["boot"] = 2
        self.write("boots.jsonl", self.boots)
        self.verdict(1)

    def test_cold_count(self):
        self.boots[0]["cold"] = False
        self.write("boots.jsonl", self.boots)
        self.write(A_FILES[0], [self.boots[0]])
        self.verdict(1)

    def test_boot_mismatch(self):
        bad = dict(self.boots[0], boot=2)
        self.write(A_FILES[0], [bad])
        self.verdict(1)

    def test_blocker(self):
        self.soak[1]["blockers"] = ["unresolved dump alias"]
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)

    def test_unknown_blocker(self):
        self.soak[1]["blockers"] = ["other unresolved issue"]
        self.write("B-soak.jsonl", self.soak)
        self.verdict(1)


if __name__ == "__main__":
    unittest.main()
