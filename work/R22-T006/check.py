#!/usr/bin/env python3
"""Build and run the focused Vigenere cipher contract checks."""

from pathlib import Path
import os
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = ROOT / "work" / "R22-T006"
BUILD_DIR = TASK_DIR / "build"


def run(command):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    environment = os.environ.copy()
    local_packages = ROOT / "work" / "tools"
    if local_packages.exists():
        environment["PYTHONPATH"] = str(local_packages) + os.pathsep + environment.get("PYTHONPATH", "")
    subprocess.run(command, cwd=ROOT, check=True, env=environment)


def main():
    cmake = shutil.which("cmake")
    if not cmake:
        cmake = str(ROOT / "work" / "tools" / "bin" / "cmake")
    run([cmake, "-S", str(TASK_DIR), "-B", str(BUILD_DIR)])
    run([cmake, "--build", str(BUILD_DIR), "--target", "vigenere_cipher"])

    executable = BUILD_DIR / "vigenere_cipher"
    if sys.platform == "win32":
        executable = executable.with_suffix(".exe")
    run([str(executable)])


if __name__ == "__main__":
    main()
