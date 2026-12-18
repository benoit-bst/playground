#!/usr/bin/env python3
# Goal: Check training/exercise documentation links and compile C++ course examples.
# Example: Compile the vector page and check an API fragment against its exercise.
# Compile: No Python build; this runner invokes GCC with -std=c++20.
# Syntax check: python3 -m py_compile test_training.py
# Run: CXX=g++-15 python3 interview/tests/test_training.py
"""Offline checks; illustrative shell/config commands in the course are never run."""

import os
import re
import shlex
import subprocess
import tempfile
import unittest
from pathlib import Path
from urllib.parse import unquote, urlsplit

ROOT = Path(__file__).resolve().parents[1]
TRAINING = ROOT / "training"
CXX = shlex.split(os.environ.get("CXX", "g++"))
LINK = re.compile(r"\[[^\]\n]+\]\(([^)\n]+)\)")


class TrainingTests(unittest.TestCase):
    def test_local_links_and_index(self):
        for page in sorted(ROOT.rglob("*.md")):
            for raw in LINK.findall(page.read_text()):
                target = urlsplit(raw)
                if target.scheme or not target.path:
                    continue
                resolved = (page.parent / unquote(target.path)).resolve()
                with self.subTest(page=str(page.relative_to(ROOT)), link=raw):
                    self.assertTrue(resolved.exists(), f"Missing target: {resolved}")

        sources = {path.relative_to(ROOT).as_posix() for path in ROOT.rglob("*")
                   if path.suffix in {".cc", ".cpp", ".py"}
                   and "tests" not in path.relative_to(ROOT).parts}
        indexed = LINK.findall((ROOT / "INDEX.md").read_text())
        indexed = [path for path in indexed if Path(path).suffix in {".cc", ".cpp", ".py"}]
        self.assertEqual(len(indexed), len(set(indexed)), "Duplicate index entry")
        self.assertEqual(set(indexed), sources)
        self.assertEqual(len(list((TRAINING / "structures").glob("*.md"))), 34)
        self.assertEqual(len(list((TRAINING / "systems").glob("*.md"))), 12)

    def test_structure_examples(self):
        checked = 0
        with tempfile.TemporaryDirectory(prefix="interview-training-") as temporary:
            directory = Path(temporary)
            for page in sorted((TRAINING / "structures").glob("*.md")):
                markdown = page.read_text()
                blocks = re.findall(r"```cpp\n(.*?)\n```", markdown, re.S)
                api = re.search(
                    r"API example using the implementation in \[[^\]]+\]\(([^)]+)\)",
                    markdown,
                )
                for index, code in enumerate(blocks):
                    with self.subTest(page=page.name, block=index):
                        source = directory / f"{page.stem}_{index}.cc"
                        binary = directory / f"{page.stem}_{index}"
                        if api:
                            implementation = (page.parent / api[1]).resolve()
                            code = ("#define main example_main\n"
                                    f'#include "{implementation.as_posix()}"\n'
                                    "#undef main\nint main() {\n" + code + "\n}\n")
                        source.write_text(code)
                        compiled = subprocess.run(
                            CXX + ["-std=c++20", "-Wall", "-Wextra", "-Wpedantic",
                                   "-pedantic-errors", "-Werror", "-D_GLIBCXX_ASSERTIONS",
                                   str(source), "-o", str(binary)],
                            capture_output=True, text=True, timeout=60,
                        )
                        self.assertEqual(compiled.returncode, 0, compiled.stderr)
                        executed = subprocess.run(
                            [str(binary)], capture_output=True, text=True, timeout=10,
                        )
                        self.assertEqual(executed.returncode, 0, executed.stderr)
                        checked += 1
        self.assertEqual(checked, 33, "Expected 24 standalone and 9 API examples")


if __name__ == "__main__":
    unittest.main(verbosity=2)
