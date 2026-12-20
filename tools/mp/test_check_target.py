"""Regression test for the MP0 H4 fingerprint policy (not instrument validation)."""
from pathlib import Path
import tempfile
import unittest

from check_target import ROOT, KNOWN_H4, compare_h4


class H4GoldenPolicy(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.out = Path(self.temp.name)
        self.baseline = (ROOT / "verification/mp0/h4-bat4-observed.txt").read_text()

    def check(self, content):
        (self.out / "h4-observed.txt").write_text(content)
        metrics = {}
        compare_h4(ROOT, self.out, metrics)
        return metrics["h4_golden"]

    def test_exact_known_baseline(self):
        result = self.check(self.baseline)
        self.assertEqual(result["status"], "KNOWN_BASELINE_FAIL")
        self.assertEqual(set(result["official_different"]), KNOWN_H4)
        self.assertEqual(result["mp0_different"], [])

    def test_new_change_within_known_screen_is_rejected(self):
        changed = self.baseline.replace("70e647ff04cea2bc", "0000000000000000")
        self.assertNotEqual(changed, self.baseline)
        with self.assertRaises(RuntimeError):
            self.check(changed)

    def test_new_change_outside_known_screens_is_rejected(self):
        changed = self.baseline.replace("dd7e34867a0344a2", "0000000000000000")
        self.assertNotEqual(changed, self.baseline)
        with self.assertRaises(RuntimeError):
            self.check(changed)

    def test_incomplete_observation_is_rejected(self):
        with self.assertRaises(RuntimeError):
            self.check("\n".join(self.baseline.splitlines()[:-1]))


if __name__ == "__main__":
    unittest.main()
