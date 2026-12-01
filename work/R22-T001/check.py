#!/usr/bin/env python3
"""Configure, build, and run the focused circular queue regression tests."""

from pathlib import Path
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
BUILD_DIR = ROOT / "work" / "R22-T001" / "build"
TARGET = "circular_queue_using_array_test"


def run(command):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    subprocess.run(command, cwd=ROOT, check=True)


def main():
    run(["cmake", "-S", str(ROOT), "-B", str(BUILD_DIR)])
    run(
        [
            "cmake",
            "--build",
            str(BUILD_DIR),
            "--target",
            "circular_queue_using_array",
            TARGET,
        ]
    )

    executable = BUILD_DIR / "operations_on_datastructures" / TARGET
    if sys.platform == "win32":
        executable = executable.with_suffix(".exe")
    run([str(executable)])


if __name__ == "__main__":
    main()
