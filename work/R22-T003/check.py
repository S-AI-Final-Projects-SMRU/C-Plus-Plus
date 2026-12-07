#!/usr/bin/env python3
"""Build the repository example and run focused showArray checks."""

from pathlib import Path
import subprocess
import sys
import os


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = Path(__file__).resolve().parent
BUILD_DIR = TASK_DIR / "build"
ENV = os.environ.copy()
LOCAL_CMAKE_BIN = ROOT / "work" / "tools" / "bin"
if LOCAL_CMAKE_BIN.is_dir():
    ENV["PATH"] = str(LOCAL_CMAKE_BIN) + os.pathsep + ENV.get("PATH", "")
    ENV["PYTHONPATH"] = str(ROOT / "work" / "tools") + os.pathsep + ENV.get("PYTHONPATH", "")


def run(command):
    print("$ {}".format(" ".join(str(part) for part in command)), flush=True)
    subprocess.run(command, cwd=ROOT, check=True, env=ENV)


def executable(path):
    return path.with_suffix(".exe") if sys.platform == "win32" else path


def main():
    repository_build = BUILD_DIR / "repository"
    check_build = BUILD_DIR / "check"

    run(["cmake", "-S", str(ROOT), "-B", str(repository_build), "-DUSE_OPENMP=OFF"])
    run(["cmake", "--build", str(repository_build), "--target", "random_pivot_quick_sort"])
    run([str(executable(repository_build / "sorting" / "random_pivot_quick_sort"))])

    run(["cmake", "-S", str(TASK_DIR), "-B", str(check_build)])
    run(["cmake", "--build", str(check_build), "--target", "show_array_check"])
    run([str(executable(check_build / "show_array_check"))])


if __name__ == "__main__":
    main()
