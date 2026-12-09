# R22-T006 verification evidence

## Contract and fixtures recorded before the refactor

`get_char` is an internal helper with one `int` input and a `char` result; it has no mutation or external dependency (`ciphers/vigenere_cipher.cpp:45-55`). It converts a zero-based uppercase alphabet value to its character. The file documents uppercase A-Z support at line 29. Public `encrypt` and `decrypt` take text and key strings and return new strings (`ciphers/vigenere_cipher.cpp:68-103`), and do not mutate caller inputs.

The two executable round-trip anchors are `assert(text1 == decrypted1);` at line 116 and `assert(text2 == decrypted2);` at line 124. Before changing `get_char`, the source compiled and ran with:

```text
Original text : NIKOLATESLA , Encrypted text (with key = TESLA) : GMCZLTXWDLT , Decrypted text : NIKOLATESLA
Original text : GOOGLEIT , Encrypted text (with key = REALLY) : XSORWCZX , Decrypted text : GOOGLEIT
```

An independent Python calculation of the documented modulo-26 encryption formula gave these expected fixtures: `NIKOLATESLA` with `TESLA` -> `GMCZLTXWDLT`; `GOOGLEIT` with `REALLY` -> `XSORWCZX`. The neighboring supported fixture changes only the last character of the first input: `NIKOLATESLB` with `TESLA` -> `GMCZLTXWDLU`. These literal outputs are asserted in the native self-test alongside both round-trip anchors.

## Change

The localized readability improvement replaces the numeric ASCII offset `65` in `get_char` with the character literal `'A'`, making the zero-based-to-uppercase-character conversion clear. No ordering, public arguments, return types, or side effects change.

## Toolchain and verification

Recorded toolchain: `Apple clang version 21.0.0 (clang-2100.4.1.1)`, `Python 3.14.7`. The task CMake project uses C++17 and repository warning options (`-Wall -Wextra -Wno-register -Werror=vla`).

Command: `python3 work/R22-T006/check.py`. The runner configures and builds `vigenere_cipher`, then executes its native assertions. Expected nonzero assertion count: 5 (two existing round-trip assertions and three explicit ciphertext expectations). The check propagates configure, build, and executable failures.

After the refactor, `python3 work/R22-T006/check.py` exited 0 and reproduced the same two fixture lines shown above; the neighboring fixture assertion also passed. `git diff --check` passed.
