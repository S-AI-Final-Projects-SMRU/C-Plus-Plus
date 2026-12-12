#!/usr/bin/env python3
"""Build and run the focused longest palindromic subsequence example."""

from pathlib import Path
import os
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = ROOT / "work" / "R22-T007"
BUILD_DIR = TASK_DIR / "build"
EXPECTED_OUTPUT = 'Worked example: lps("bbbab") = bbbb\n'


def run(command, capture_output=False):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    environment = os.environ.copy()
    local_packages = ROOT / "work" / "tools"
    if local_packages.exists():
        environment["PYTHONPATH"] = str(local_packages) + os.pathsep + environment.get("PYTHONPATH", "")
    return subprocess.run(
        command,
        cwd=ROOT,
        check=True,
        env=environment,
        capture_output=capture_output,
        text=True,
    )


def main():
    cmake = shutil.which("cmake")
    if not cmake:
        cmake = str(ROOT / "work" / "tools" / "bin" / "cmake")
    run([cmake, "-S", str(TASK_DIR), "-B", str(BUILD_DIR)])
    run(
        [
            cmake,
            "--build",
            str(BUILD_DIR),
            "--target",
            "longest_palindromic_subsequence",
        ]
    )

    executable = BUILD_DIR / "longest_palindromic_subsequence"
    if sys.platform == "win32":
        executable = executable.with_suffix(".exe")
    result = run([str(executable)], capture_output=True)
    print(result.stdout, end="", flush=True)
    if result.stdout != EXPECTED_OUTPUT:
        raise SystemExit(
            "worked example output mismatch: expected {!r}, got {!r}".format(
                EXPECTED_OUTPUT, result.stdout
            )
        )
    if result.stderr:
        print(result.stderr, file=sys.stderr, end="", flush=True)


if __name__ == "__main__":
    main()
