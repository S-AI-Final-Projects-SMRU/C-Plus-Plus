# R22-T007 verification evidence

## Contract and fixtures recorded before documentation changes

`dynamic_programming::lps` accepts a `const std::string&` and returns a `std::string` containing a longest palindromic subsequence (`dynamic_programming/longest_palindromic_subsequence.cpp:25-31`). It leaves the input unchanged and uses no external state or dependencies. Empty input is supported by its existing assertion at line 90.

The executable source anchors are `assert(dynamic_programming::lps("radar") == "radar");` at line 87, `assert(dynamic_programming::lps("abbcbaa") == "abcba");` at line 88, and `assert(dynamic_programming::lps("bbbab") == "bbbb");` at line 89. The baseline source compiled with `c++ -std=c++17 -Wall -Wextra -Wno-register -Werror=vla` and all four existing assertions passed.

For a neighboring supported input, `bbbac` differs from the `bbbab` fixture by its final character. An independent exhaustive enumeration of all subsequences found the only longest palindrome to be `bbb`, so the added expected value is unambiguous.

## Worked example state calculation

For input `bbbab`, the reversed string is `babbb`. The bottom-up table's final value is `L[5][5] = 4`. During backtracking at `(i,j)=(4,4)`, the current characters are `a[3]='a'` and `reverse[3]='b'`; they differ. The compared cells are `L[3][4]=3` and `L[4][3]=2`, so the implementation decrements `i` and skips that unmatched `a`. Matching equal `b` characters then fills the answer as `bbbb`. The documentation example's exact displayed line is `Worked example: lps("bbbab") = bbbb`.

## Toolchain and verification

Recorded toolchain before changes: `Apple clang version 21.0.0 (clang-2100.4.1.1)` and `Python 3.14.7`. CMake is `4.5.1`. The focused target uses C++17 and repository warning options (`-Wall -Wextra -Wno-register -Werror=vla`).

| Input / check | Expected | Actual |
| --- | --- | --- |
| `radar` | `radar` | `radar` (assertion passed) |
| `abbcbaa` | `abcba` | `abcba` (assertion passed) |
| `bbbab` | `bbbb` | `bbbb` (assertion passed) |
| empty string | empty string | empty string (assertion passed) |
| Worked example `bbbab` | `bbbb`; display `Worked example: lps("bbbab") = bbbb` | `bbbb`; exact display matched |
| Neighbor `bbbac` | `bbb` | `bbb` (assertion passed) |

Command: `python3 work/R22-T007/check.py`. It configures and builds the named source, executes six native assertions, and checks that displayed output exactly matches the worked example line. Configure, build, assertion, or output mismatch failures produce a nonzero exit. `git -c core.whitespace=cr-at-eol diff --check` passed; the source retains its existing CRLF line endings.
