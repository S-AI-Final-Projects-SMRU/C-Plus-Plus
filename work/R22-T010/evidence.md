# R22-T010 verification evidence

## Test coverage

`work/R22-T010/check.py` builds and runs `search/sublist_search.cpp`, reports the compiler command and named assertion count, and exits non-zero if the original program fails or the mutant does not fail for the expected reason. The `printLinkedList` test checks empty and single-node output, then builds three distinct stack nodes A→B→C with values 11, 22, and 33. It checks the exact output and separately checks each node's value and `next` pointer after printing. The success output reports 9 named assertions.

## Mutation evidence

The one-line mutant in `mutation.patch` changes traversal to skip the node after the current node. Input A→B→C distinguishes the mutant because B is omitted.

| Program | Expected output | Actual result |
| --- | --- | --- |
| Original | `->11->22->33\n` | `->11->22->33\n`; all 9 named assertions pass. |
| Mutant | The same output; all 9 assertions pass | The named assertion `printLinkedList emits all A->B->C nodes in order` fails. Actual output: `->11->33\n`. |

The checker verifies the mutant exits non-zero and that this exact named assertion appears in its diagnostic. It fails if the mutation is not uniquely applied or if the mutant passes.

## Toolchain and command

Toolchain: Apple Clang 21.0.0 (`clang-2100.4.1.1`, arm64-apple-darwin27.2.0), C++17. CMake is not installed in the current environment, so the checker compiles directly with `-Wall -Wextra -Wno-register -Werror=vla`.

Command: `python3 work/R22-T010/check.py`

Result: original source passed all 9 named assertions; the one-line mutant failed the expected named assertion and reported the omitted middle node. `git diff --check` passed.
