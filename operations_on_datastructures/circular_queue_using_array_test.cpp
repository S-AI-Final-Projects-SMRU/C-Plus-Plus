#include <algorithm>  /// for std::fill
#include <cassert>    /// for assert
#include <cstddef>    /// for std::size_t
#include <iostream>   /// for std::cout, std::streambuf
#include <sstream>    /// for std::ostringstream
#include <string>     /// for std::string, std::to_string
#include <type_traits>  /// for std::is_same
#include <vector>     /// for std::vector

#define CIRCULAR_QUEUE_USING_ARRAY_TEST
#include "circular_queue_using_array.cpp"

namespace tests {

void expect_equal(const std::string &label, const std::string &expected,
                  const std::string &actual) {
    std::cout << label << "\nExpected: " << expected << "\nActual: " << actual
              << '\n';
    assert(expected == actual);
}

std::string values_to_string(const int *values, std::size_t size) {
    std::ostringstream output;
    output << '{';
    for (std::size_t i = 0; i < size; ++i) {
        if (i != 0) {
            output << ", ";
        }
        output << values[i];
    }
    output << '}';
    return output.str();
}

void reset_queue() {
    std::fill(queue, queue + 10, 0);
    front = 0;
    rear = 0;
    count = 0;
}

std::string capture_dequeues(int number) {
    std::ostringstream output;
    std::streambuf *original = std::cout.rdbuf(output.rdbuf());
    for (int i = 0; i < number; ++i) {
        Deque();
    }
    std::cout.rdbuf(original);
    return output.str();
}

void test_single_enqueue_mutation() {
    static_assert(std::is_same<decltype(Enque('A')), void>::value,
                  "Enque keeps its existing void return type");
    reset_queue();

    Enque('A');

    expect_equal("Single enqueue writes the first slot", "65",
                 std::to_string(queue[0]));
    expect_equal("Single enqueue advances rear", "1", std::to_string(rear));
    expect_equal("Single enqueue increments count", "1",
                 std::to_string(count));
}

void test_fifo_wraparound_fixture() {
    reset_queue();
    Enque('A');
    Enque('B');
    Enque('C');
    const std::string first_removals = capture_dequeues(2);
    Enque('D');

    const std::string actual = first_removals + capture_dequeues(2);
    const std::string expected =
        "\n65 deleted\n66 deleted\n67 deleted\n68 deleted";
    expect_equal("A, B, C; remove twice; add D; drain returns A, B, C, D",
                 expected, actual);
    expect_equal("Queue count after draining", "0", std::to_string(count));
    expect_equal("Front and rear meet after draining", "1",
                 front == rear ? "1" : "0");
}

void test_empty_queue_behavior() {
    reset_queue();

    const std::string actual = capture_dequeues(1);

    expect_equal("Deque on an empty queue reports underflow", "\nUnderflow",
                 actual);
    expect_equal("Underflow leaves count unchanged", "0",
                 std::to_string(count));
    expect_equal("Underflow leaves front unchanged", "0",
                 std::to_string(front));
}

void test_repeated_values_remain_distinct_queue_entries() {
    reset_queue();
    Enque(7);
    Enque(7);

    expect_equal("Repeated values occupy two slots", "{7, 7}",
                 values_to_string(queue, 2));
    expect_equal("Repeated values increment count twice", "2",
                 std::to_string(count));
    expect_equal("Repeated values dequeue twice", "\n7 deleted\n7 deleted",
                 capture_dequeues(2));
}

void test_full_queue_rejects_enqueue_without_mutation() {
    reset_queue();
    for (int value = 0; value < 10; ++value) {
        Enque(value);
    }
    const std::vector<int> before(queue, queue + 10);
    std::ostringstream output;
    std::streambuf *original = std::cout.rdbuf(output.rdbuf());

    Enque(99);

    std::cout.rdbuf(original);
    expect_equal("Enque on a full queue reports overflow", "\nOverflow",
                 output.str());
    expect_equal("Overflow preserves all queue slots",
                 "{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}",
                 values_to_string(queue, 10));
    assert(std::vector<int>(queue, queue + 10) == before);
    expect_equal("Overflow preserves count", "10", std::to_string(count));
    expect_equal("Overflow preserves rear", "0", std::to_string(rear));
    expect_equal("A full queue still removes its oldest value", "\n0 deleted",
                 capture_dequeues(1));
    expect_equal("Deque from a full queue decrements count", "9",
                 std::to_string(count));
}

void run_all() {
    test_single_enqueue_mutation();
    test_fifo_wraparound_fixture();
    test_empty_queue_behavior();
    test_repeated_values_remain_distinct_queue_entries();
    test_full_queue_rejects_enqueue_without_mutation();
    std::cout << "All circular queue regression tests passed (5 cases).\n";
}

}  // namespace tests

int main() {
    tests::run_all();
    return 0;
}
