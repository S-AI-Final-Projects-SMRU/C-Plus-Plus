#!/usr/bin/env python3
"""Build and run the printLinkedList tests, including a mutation check."""

from pathlib import Path
import os
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
TASK_DIR = Path(__file__).resolve().parent
BUILD_DIR = TASK_DIR / "build"
SOURCE = ROOT / "search" / "sublist_search.cpp"
MUTATION_TARGET = "        start = start->next;\n"
MUTATION_REPLACEMENT = (
    "        start = (start->next != nullptr) ? start->next->next : nullptr;\n"
)
MUTATION_FAILURE = "FAIL: printLinkedList emits all A->B->C nodes in order"


def command_text(command):
    return " ".join(str(part) for part in command)


def run(command):
    print("$ {}".format(command_text(command)), flush=True)
    subprocess.run(command, cwd=ROOT, check=True)


def main():
    compiler = shutil.which(os.environ.get("CXX", ""))
    if compiler is None:
        compiler = next(
            (shutil.which(name) for name in ("clang++", "c++", "g++")
             if shutil.which(name) is not None),
            None,
        )
    if compiler is None and Path("/usr/bin/clang++").exists():
        compiler = "/usr/bin/clang++"
    if compiler is None:
        raise RuntimeError("A C++ compiler is required")

    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    original_binary = BUILD_DIR / "sublist_search"
    mutant_source = BUILD_DIR / "sublist_search_mutant.cpp"
    mutant_binary = BUILD_DIR / "sublist_search_mutant"
    flags = ["-std=c++17", "-Wall", "-Wextra", "-Wno-register", "-Werror=vla"]

    run([compiler, *flags, str(SOURCE), "-o", str(original_binary)])
    print("$ {}".format(original_binary), flush=True)
    original = subprocess.run(
        [str(original_binary)], cwd=ROOT, text=True, capture_output=True
    )
    print(original.stdout, end="")
    if original.stderr:
        print(original.stderr, end="", file=sys.stderr)
    if original.returncode != 0:
        raise SystemExit("Original source failed with exit code {}".format(original.returncode))
    success_marker = "[PASS] : TEST CASE 4 PASS (9 named assertions)!"
    if success_marker not in original.stdout:
        raise SystemExit("Expected printLinkedList assertion count was not reported")

    source_text = SOURCE.read_text()
    if source_text.count(MUTATION_TARGET) != 1:
        raise SystemExit("Mutation target must occur exactly once in the source")
    mutant_source.write_text(
        source_text.replace(MUTATION_TARGET, MUTATION_REPLACEMENT, 1)
    )
    run([compiler, *flags, str(mutant_source), "-o", str(mutant_binary)])
    print("$ {} (expected named assertion failure)".format(mutant_binary), flush=True)
    mutant = subprocess.run(
        [str(mutant_binary)], cwd=ROOT, text=True, capture_output=True
    )
    if mutant.returncode == 0:
        print(mutant.stdout, end="")
        raise SystemExit("Mutant unexpectedly passed")
    if MUTATION_FAILURE not in mutant.stderr:
        print(mutant.stdout, end="")
        print(mutant.stderr, end="")
        raise SystemExit("Mutant failed for a reason other than the named assertion")
    print(mutant.stderr, end="")
    print("PASS: original source passed 9 named assertions")
    print("PASS: one-line mutant failed the same named assertion")


if __name__ == "__main__":
    main()
