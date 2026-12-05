#!/usr/bin/env python3
"""Configure, build, and run the check_prime boundary assertions."""

from pathlib import Path
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
BUILD_DIR = ROOT / "work" / "R22-T002" / "build"
TARGET = "check_prime"


def run(command):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    subprocess.run(command, cwd=ROOT, check=True)


def main():
    run(["cmake", "-S", str(ROOT), "-B", str(BUILD_DIR)])
    run(["cmake", "--build", str(BUILD_DIR), "--target", TARGET])

    executable = BUILD_DIR / "math" / TARGET
    if sys.platform == "win32":
        executable = executable.with_suffix(".exe")
    run([str(executable)])


if __name__ == "__main__":
    main()
