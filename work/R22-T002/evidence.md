# R22-T002 check evidence

## Contract and inputs

`math::is_prime` accepts one signed 64-bit candidate, returns a Boolean, and does not mutate input or external state. The documented lower boundary is `1`: values at or below it return false, and `2` is the smallest prime. There is no range or upper-bound parameter on this function.

The requested candidate range below 12 uses an exclusive upper bound. Its expected prime list is `{2, 3, 5, 7, 11}`.

## Expected and actual results

| Input/check | Expected | Actual |
| --- | --- | --- |
| `-1`, `0`, `1` | false | false |
| `2` | true | true |
| `9` | false | false |
| `11` | true | true |
| `12` | false | false |
| Candidates `0 <= n < 12` | `{2, 3, 5, 7, 11}` | `{2, 3, 5, 7, 11}` |
| Retained checks `3`, `4`, `-4`, `7`, `-7` | true, false, false, true, false | true, false, false, true, false |
| Retained checks `19`, `50`, `115249` | true, false, true | true, false, true |

Baseline: the original `master` source was compiled with the repository's C++17 warning flags, then run with its existing self-tests plus the requested boundary inputs. All passed. No primality behavior or public input/output was changed; the patch documents the lower boundary and adds assertions for it and the exclusive candidate range.

## Automated check

Command: `python3 work/R22-T002/check.py`

Actual result: CMake built the `check_prime` target and all 16 assertions passed. Any failed C++ assertion terminates the executable with a non-zero status, which the Python runner propagates.

Tool versions: CMake 4.5.1; Apple Clang 21.0.0.21000401 (arm64-apple-darwin27.2.0); Python 3.14.7; Git 2.54.0 (Apple Git-157).
