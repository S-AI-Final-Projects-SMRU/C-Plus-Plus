# R22-T005 verification evidence

## Fixture recorded before implementation changes

The source contract is established at `math/integral_approximation2.cpp:57-62`: inputs are a starting point, a PDF callable, sample count and optional discard count; the result is a vector with `num_samples` samples. The implementation's random engine and wall-clock seed are at lines 73-76, and its chain transition/output behavior is at lines 78-95.

The PDF fixture is the positive standard-normal kernel `exp(-x*x/2)`. The smallest valid requested sample count is 1, start 0, discard 0, seed 12345; independently evaluated expected result is `[0.086185081206168329]`. The ordinary case uses start 10, count 5, discard 2, seed 12345; independently evaluated expected result is `[9.4444155093556681, 9.4444155093556681, 9.4444155093556681, 9.4444155093556681, 8.1136163541470143]`. A standalone reference calculation implementing the documented Metropolis-Hastings transition produced these literals before modifying the repository implementation. The checks also rerun the smallest fixture before and after the ordinary fixture to detect cross-call state leakage.

Both fixtures assert exact output counts, and each expected value is checked with absolute tolerance `1e-12`. Repeated identical seeded calls and input isolation are checked by vector equality.

## Toolchain and run

Recorded before implementation edits: `Apple clang version 21.0.0 (clang-2100.4.1.1)` and `Python 3.14.7`. The native target uses C++17 and repository warning settings (`-Wall -Wextra -Wno-register -Werror=vla`). CMake is `4.5.1`.

## Verification results

Command: `python3 work/R22-T005/check.py` (CMake configures, builds `generate_samples_test`, then runs `work/R22-T005/build/generate_samples_test`). Result: exit status 0. The harness executed 10 nonzero `assert` checks: sample count, literal expected values, repeat-call equality, ordinary fixture count and five expected values, plus post-intervening-input equality. The production source also compiled independently with `c++ -std=c++17 -Wall -Wextra -Wno-register -Werror=vla -c math/integral_approximation2.cpp`. `git diff --check` passed.
