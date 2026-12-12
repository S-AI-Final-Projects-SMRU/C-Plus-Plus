# R22-T004 check evidence

## Contract and input domain

`finding_number_of_digits_in_a_number_using_log` accepts a `double` and returns a `double` containing the base-10 digit count of the absolute integer magnitude. Zero, including negative zero, returns `0`; nonzero integer-valued inputs return an integer-valued count. The function takes its input by value, so it must leave the caller's variable unchanged. Repeating the call with a fresh equivalent input must produce the same result.

The generated domain is finite, integer-valued doubles in `[-1,000,000,000,000, 1,000,000,000,000]`. Every integer in this range is exactly representable as a `double`, and the range is safe to convert to `uint64_t` for the reference calculation. Fractional values, infinities, and NaNs are not generated because their digit-count semantics are unspecified by this task.

The independent reference converts the absolute integer magnitude to a decimal string and counts its characters; it does not call the logarithmic function. The fixed generator seed is `0x5222A004`.

## Expected and actual results

| Input | Expected digit count | Actual digit count |
| --- | ---: | ---: |
| `5492` | 4 | 4 |
| `-0` | 0 | 0 |
| `10000` | 5 | 5 |
| Neighbor `5493` | 4 | 4 |
| `0` | 0 | 0 |
| `9` | 1 | 1 |
| `10` | 2 | 2 |
| `999` | 3 | 3 |
| `1000` | 4 | 4 |
| `-5492` | 4 | 4 |
| Fixed-seed values `0–99` | 100 reference matches | 100 matches |

Each of 110 inputs checks expected result, unchanged input, repeatability with a fresh equivalent value, and unchanged fresh input: 440 assertions passed. All 100 generated inputs and their expected/actual counts are recorded in [actual-results.txt](actual-results.txt).

## Automated check

Command: `python3 work/R22-T004/check.py`

The runner builds and runs the repository CMake target `finding_number_of_digits_in_a_number`, builds and runs `digit_count_check`, saves the full fixture and generated-case results, and performs a fault-injection check. For that check, it compiles a temporary source copy with the digit formula changed from `floor(log10(n) + 1)` to `floor(log10(n) + 2)`; the assertions exited with status 1 as expected (`5492`: expected 4, got 5). The repository source is not modified by fault injection. The failure output is recorded in [fault-injection.txt](fault-injection.txt). Build failures and unexpected zero status from the fault check fail the runner.

Tool versions: CMake 4.5.1; Apple Clang 21.0.0.21000401 (arm64-apple-darwin27.2.0); Python 3.14.7.

No production behavior defect was found, so the original implementation and public interface are unchanged.
