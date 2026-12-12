#!/usr/bin/env python3
"""Build the repository target and run digit-count property checks."""

import os
from pathlib import Path
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = Path(__file__).resolve().parent
BUILD_DIR = TASK_DIR / "build"
ENV = os.environ.copy()
LOCAL_CMAKE_BIN = ROOT / "work" / "tools" / "bin"
if LOCAL_CMAKE_BIN.is_dir():
    ENV["PATH"] = str(LOCAL_CMAKE_BIN) + os.pathsep + ENV.get("PATH", "")
    ENV["PYTHONPATH"] = str(ROOT / "work" / "tools") + os.pathsep + ENV.get(
        "PYTHONPATH", ""
    )


def run(command, check=True, capture_output=False):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    return subprocess.run(
        command,
        cwd=ROOT,
        check=check,
        capture_output=capture_output,
        text=True,
        env=ENV,
    )


def executable(path):
    return path.with_suffix(".exe") if sys.platform == "win32" else path


def main():
    repository_build = BUILD_DIR / "repository"
    check_build = BUILD_DIR / "check"
    broken_build = BUILD_DIR / "broken-check"
    broken_source = BUILD_DIR / "finding_number_of_digits_in_a_number_broken.cpp"
    source = ROOT / "math" / "finding_number_of_digits_in_a_number.cpp"

    run(["cmake", "-S", str(ROOT), "-B", str(repository_build), "-DUSE_OPENMP=OFF"])
    run(
        [
            "cmake",
            "--build",
            str(repository_build),
            "--target",
            "finding_number_of_digits_in_a_number",
        ]
    )
    run(
        [
            str(
                executable(
                    repository_build / "math" / "finding_number_of_digits_in_a_number"
                )
            )
        ]
    )

    run(["cmake", "-S", str(TASK_DIR), "-B", str(check_build)])
    run(["cmake", "--build", str(check_build), "--target", "digit_count_check"])
    focused_check = run(
        [str(executable(check_build / "digit_count_check"))], capture_output=True
    )
    print(focused_check.stdout, end="", flush=True)
    (TASK_DIR / "actual-results.txt").write_text(focused_check.stdout)

    original_source = source.read_text()
    broken_text = "double count = floor(log10(n) + 1);"
    if original_source.count(broken_text) != 1:
        raise RuntimeError("Could not locate the digit-count expression for fault check")
    broken_source.parent.mkdir(parents=True, exist_ok=True)
    broken_source.write_text(
        original_source.replace(broken_text, "double count = floor(log10(n) + 2);")
    )

    run(
        [
            "cmake",
            "-S",
            str(TASK_DIR),
            "-B",
            str(broken_build),
            "-DR22_T004_SOURCE={}".format(broken_source),
        ]
    )
    run(["cmake", "--build", str(broken_build), "--target", "digit_count_check"])
    fault_check = run(
        [str(executable(broken_build / "digit_count_check"))],
        check=False,
        capture_output=True,
    )
    fault_results = (
        "Temporary mutation: floor(log10(n) + 1) -> floor(log10(n) + 2)\n"
        "Expected: nonzero exit status\n"
        "Actual exit status: {}\n{}{}".format(
            fault_check.returncode, fault_check.stdout, fault_check.stderr
        )
    )
    (TASK_DIR / "fault-injection.txt").write_text(fault_results)
    if fault_check.returncode == 0:
        raise RuntimeError("The assertions did not catch the deliberate fault")
    print(fault_results, flush=True)
    print("PASS: the temporary digit-count fault was detected", flush=True)


if __name__ == "__main__":
    main()
