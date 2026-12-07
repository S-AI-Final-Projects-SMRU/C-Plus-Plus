#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#define main random_pivot_quick_sort_demo_main
#include "../../sorting/random_pivot_quick_sort.cpp"
#undef main

namespace {

int assertions = 0;

void expect(bool condition, const std::string &message) {
    ++assertions;
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

template <std::size_t N>
void checkCase(const std::array<int64_t, N> &input,
               const std::array<int64_t, N> &expected,
               const std::string &name) {
    const auto original = input;
    const auto actual = sorting::random_pivot_quick_sort::quickSortRP(
        input, 0, static_cast<int64_t>(N) - 1);

    expect(actual == expected, name + ": returned sorted values");
    expect(input == original, name + ": caller input remains unchanged");

    std::ostringstream output;
    std::streambuf *const oldBuffer = std::cout.rdbuf(output.rdbuf());
    sorting::random_pivot_quick_sort::showArray(actual);
    std::cout.rdbuf(oldBuffer);

    std::ostringstream expectedOutput;
    for (int64_t value : expected) {
        expectedOutput << value << ' ';
    }
    expectedOutput << '\n';
    expect(output.str() == expectedOutput.str(),
           name + ": showArray output and formatting");
}

template <std::size_t N>
void enumerate(std::array<int64_t, N> &values, std::size_t index,
               std::size_t &caseNumber) {
    if (index == N) {
        auto expected = values;
        std::sort(expected.begin(), expected.end());
        checkCase(values, expected, "enumerated case " +
                                        std::to_string(caseNumber++));
        return;
    }

    // The reference uses the standard library sort, independently of quickSortRP.
    for (int64_t value = -1; value <= 1; ++value) {
        values[index] = value;
        enumerate(values, index + 1, caseNumber);
    }
}

template <std::size_t N>
void enumerateLength(std::size_t &caseNumber) {
    std::array<int64_t, N> values{};
    enumerate(values, 0, caseNumber);
}

}  // namespace

int main() {
    checkCase(std::array<int64_t, 3>{{3, 1, 2}},
              std::array<int64_t, 3>{{1, 2, 3}}, "mixed order");
    checkCase(std::array<int64_t, 3>{{2, 2, 1}},
              std::array<int64_t, 3>{{1, 2, 2}}, "duplicate values");
    checkCase(std::array<int64_t, 3>{{1, 2, 3}},
              std::array<int64_t, 3>{{1, 2, 3}}, "already ordered");
    checkCase(std::array<int64_t, 3>{{3, 2, 1}},
              std::array<int64_t, 3>{{1, 2, 3}}, "reversed");
    checkCase(std::array<int64_t, 1>{{7}}, std::array<int64_t, 1>{{7}},
              "smallest nonempty collection");
    checkCase(std::array<int64_t, 0>{{}}, std::array<int64_t, 0>{{}},
              "empty collection");

    std::size_t enumeratedCases = 0;
    enumerateLength<0>(enumeratedCases);
    enumerateLength<1>(enumeratedCases);
    enumerateLength<2>(enumeratedCases);
    enumerateLength<3>(enumeratedCases);
    enumerateLength<4>(enumeratedCases);

    std::cout << "PASS: " << assertions << " assertions across "
              << enumeratedCases << " enumerated inputs and 6 fixtures\n";
    return 0;
}
