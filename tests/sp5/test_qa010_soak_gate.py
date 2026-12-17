import copy
import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location(
    "qa010_soak_gate", Path(__file__).resolve().parents[2] / "tools" / "qa010_soak_gate.py")
gate = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gate)


def fixture():
    guest = [dict(event="start", elapsed=0, utc=2000000,
                  target_seconds=86400, interval_seconds=300)]
    for i in range(289):
        guest.append(dict(event="sample", sample=i+1, gap=None if i == 0 else 300,
                          elapsed=i*300+0.5, utc=2000000+i*300+0.5,
                          native_pass=True, native_exit=0, native_output="SP5 smoke RESULT 9/9",
                          python_pass=True, python_exit=0, python_output="RESULT 6/6"))
    guest.append(dict(event="complete", status="PASS", samples=289,
                      elapsed=86400.5, utc=2086400.5))
    host = [dict(state="running", rc=0, elapsed=i*60, utc=1000000+i*60)
            for i in range(1442)]
    return guest, host


class SupplementalGateTests(unittest.TestCase):
    def test_pass(self):
        self.assertEqual(gate.check(*fixture())["status"], "SUPPLEMENTAL_PASS")

    def test_partial(self):
        g, h = fixture()
        self.assertEqual(gate.check(g[:20], h[:100])["status"], "IN_PROGRESS")

    def invalid(self, mutate):
        g, h = fixture()
        mutate(g, h)
        with self.assertRaises(ValueError):
            gate.check(g, h)

    def test_probe(self):
        self.invalid(lambda g, h: g[2].update(native_output="wrong"))

    def test_failure(self):
        self.invalid(lambda g, h: g[-1].update(status="FAIL"))

    def test_missing_sample(self):
        self.invalid(lambda g, h: g.pop(2))

    def test_gap(self):
        self.invalid(lambda g, h: g[2].update(gap=360))

    def test_host_stopped(self):
        self.invalid(lambda g, h: h[3].update(state="shut off"))

    def test_host_gap(self):
        self.invalid(lambda g, h: h.pop(3))

    def test_short_host(self):
        self.invalid(lambda g, h: h.__delitem__(slice(200, None)))

    def test_bad_guest_clock(self):
        self.invalid(lambda g, h: g[2].update(utc=g[1]["utc"]))

    def test_early_completion(self):
        self.invalid(lambda g, h: (g.__delitem__(slice(20, -1)),
                                    g[-1].update(samples=19, elapsed=5400.5, utc=2005400.5)))

    def test_duplicate_start(self):
        self.invalid(lambda g, h: g.insert(2, copy.deepcopy(g[0])))


if __name__ == "__main__":
    unittest.main()
