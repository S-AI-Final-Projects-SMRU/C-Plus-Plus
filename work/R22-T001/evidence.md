# R22-T001 check evidence

## Fixture

Enqueue `A`, `B`, and `C`; dequeue twice; enqueue `D`; then drain the queue. The expected dequeue sequence is `A, B, C, D`. `Enque` returns `void`; its successful result is observable through the stored value, rear index, and count.

## Expected and actual results

| Check | Expected | Actual |
| --- | --- | --- |
| Single enqueue of `A` | Slot 0 is 65, rear is 1, count is 1 | Slot 0 is 65, rear is 1, count is 1 |
| FIFO fixture | Dequeue output is 65, 66, 67, 68; count returns to 0 | Dequeue output is 65, 66, 67, 68; count returned to 0 |
| Empty dequeue | Prints `Underflow`; count and front stay 0 | Printed `Underflow`; count and front stayed 0 |
| Repeated value `7` | Stored twice and dequeued twice | Stored twice and dequeued twice |
| Enqueue while full | Prints `Overflow`; all ten slots, rear, and count stay unchanged | Printed `Overflow`; all ten slots, rear, and count stayed unchanged |
| Dequeue while full | Removes the oldest value (`0`) | Removed the oldest value (`0`) |

Baseline finding: the specified A/B/C/D fixture passed. After filling all ten slots, the original `Deque` reported `Underflow` because it treated `front == rear` as empty even though `count == 10`. The regression reproduced this mismatch; checking `count == 0` now distinguishes an empty queue from a full queue.

## Automated check

Command: `python3 work/R22-T001/check.py`

Actual result: CMake configured the repository and built both `circular_queue_using_array` and `circular_queue_using_array_test`. The runner completed 5 cases with all expected and actual values matching. Assertion failures abort the C++ test process and propagate a non-zero exit from the Python runner.

Tool versions: CMake 4.5.1; Apple Clang 21.0.0.21000401 (arm64-apple-darwin27.2.0); Python 3.14.7; Git 2.54.0 (Apple Git-157).
