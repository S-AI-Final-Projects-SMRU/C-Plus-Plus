#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>

#ifndef R22_T004_SOURCE
#define R22_T004_SOURCE "../../math/finding_number_of_digits_in_a_number.cpp"
#endif

#define main finding_digits_demo_main
#include R22_T004_SOURCE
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

uint64_t referenceDigitCount(double value) {
    if (value == 0) {
        return 0;
    }

    const uint64_t magnitude = static_cast<uint64_t>(std::fabs(value));
    return std::to_string(magnitude).size();
}

void checkValue(double value, const std::string &name) {
    const double original = value;
    const double expected = static_cast<double>(referenceDigitCount(value));
    const double actual = finding_number_of_digits_in_a_number_using_log(value);

    expect(actual == expected,
           name + ": expected " + std::to_string(expected) + ", got " +
               std::to_string(actual));
    expect(value == original, name + ": caller input remains unchanged");

    double equivalentInput = value;
    const double repeated =
        finding_number_of_digits_in_a_number_using_log(equivalentInput);
    expect(repeated == actual,
           name + ": fresh equivalent input produces the same result");
    expect(equivalentInput == original,
           name + ": repeated call leaves fresh input unchanged");
    std::cout << "CASE " << name << " input=" << std::setprecision(17) << value
              << " expected=" << expected << " actual=" << actual << '\n';
}

}  // namespace

int main() {
    // Integer-valued doubles within this bounded domain are exact and avoid
    // ambiguous fractional digit-count semantics or out-of-range conversions.
    checkValue(5492.0, "source anchor 5492");
    checkValue(-0.0, "source anchor negative zero");
    checkValue(10000.0, "source anchor 10000");
    checkValue(5493.0, "neighbor of source anchor");
    checkValue(0.0, "zero");
    checkValue(9.0, "single digit");
    checkValue(10.0, "first two-digit value");
    checkValue(999.0, "below power of ten");
    checkValue(1000.0, "power of ten");
    checkValue(-5492.0, "negative magnitude");

    std::mt19937_64 generator(0x5222A004ULL);
    std::uniform_int_distribution<int64_t> distribution(-1000000000000LL,
                                                        1000000000000LL);
    std::cout << "FIXED SEED: 0x5222A004; generated range: [-1000000000000, "
                 "1000000000000]\n";
    for (int i = 0; i < 100; ++i) {
        const int64_t integerInput = distribution(generator);
        checkValue(static_cast<double>(integerInput),
                   "seeded input " + std::to_string(i) + " (" +
                       std::to_string(integerInput) + ")");
    }

    std::cout << "PASS: " << assertions
              << " assertions for 110 fixtures and fixed-seed inputs\n";
    return 0;
}
