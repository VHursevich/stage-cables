import unittest
from pathlib import Path
from subprocess import run
from xml.etree import ElementTree as ET


def plan(data, policy="tree", reel=30):
    return run(
        ["./stage-cables", policy, str(reel), "2"],
        input=data,
        text=True,
        capture_output=True,
        check=False,
    )


class Layout(unittest.TestCase):
    def test_selected_cuts(self):
        floor = Path("venue.txt").read_text()
        self.assertIn("total 81   reels 3   unused 9", plan(floor).stdout)
        self.assertIn("total 85   reels 3   unused 5", plan(floor, "A").stdout)
        root = ET.parse("run-sheet.svg")
        self.assertEqual(len(root.findall(".//{*}polyline")), 9)
        self.assertEqual(len(root.findall(".//{*}circle")), 10)

    def test_branch_needed(self):
        # Reaching another branch would require passing through B twice.
        floor = "#A#\nCBD\n###\n"
        self.assertEqual(plan(floor).returncode, 0)
        self.assertEqual(plan(floor, "C").returncode, 1)
        self.assertEqual(plan("A...B", reel=5).returncode, 1)
        self.assertEqual(plan("A...B", reel=6).returncode, 0)

    def test_validation(self):
        for text in ["A...A", "A..B\n..", "A..1B", "..."]:
            self.assertEqual(plan(text).returncode, 2)
        self.assertEqual(plan("A..B", "Z").returncode, 2)


if __name__ == "__main__":
    unittest.main()
