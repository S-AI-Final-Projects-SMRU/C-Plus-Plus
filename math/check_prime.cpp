/**
 * @file
 * @brief
 * A simple program to check if the given number is
 * [Prime](https://en.wikipedia.org/wiki/Primality_test) or not.
 * @details
 * A prime number is any number that can be divided only by itself and 1. It
 * must be positive and a whole number, therefore any prime number is part of
 * the set of natural numbers. The majority of prime numbers are even numbers,
 * with the exception of 2. This algorithm finds prime numbers using this
 * information. additional ways to solve the prime check problem:
 * https://cp-algorithms.com/algebra/primality_tests.html#practice-problems
 * @author [Omkar Langhe](https://github.com/omkarlanghe)
 * @author [ewd00010](https://github.com/ewd00010)
 */

#include <cassert>   /// for assert
#include <cstddef>   /// for std::size_t
#include <cstdint>   /// for std::int64_t
#include <iostream>  /// for IO operations
#include <sstream>   /// for std::ostringstream
#include <string>    /// for std::string
#include <vector>    /// for std::vector

using std::int64_t;

/**
 * @brief Mathematical algorithms
 * @namespace
 */
namespace math {
/**
 * @brief Checks whether a signed integer is prime.
 * @param num Signed integer candidate to check.
 * @return true if number is a prime
 * @return false if number is not a prime.
 * @details Values at or below 1 return false; 2 is the smallest prime and
 * returns true. The function checks one candidate and does not mutate input
 * or external state. It has no range or upper-bound parameter.
 */
bool is_prime(int64_t num) {
    /*!
     * Reduce all possibilities of a number which cannot be prime with the first
     * 3 if, else if conditionals. Example: Since no even number, except 2 can
     * be a prime number and the next prime we find after our checks is 5,
     * we will start the for loop with i = 5. then for each loop we increment
     * i by +6 and check if i or i+2 is a factor of the number; if it's a factor
     * then we will return false. otherwise, true will be returned after the
     * loop terminates at the terminating condition which is i*i <= num
     */
    if (num <= 1) {
        return false;
    } else if (num == 2 || num == 3) {
        return true;
    } else if (num % 2 == 0 || num % 3 == 0) {
        return false;
    } else {
        for (int64_t i = 5; i * i <= num; i = i + 6) {
            if (num % i == 0 || num % (i + 2) == 0) {
                return false;
            }
        }
    }
    return true;
}
}  // namespace math

/**
 * @brief Self-test implementations
 * @returns void
 */
static void expect_is_prime(int64_t num, bool expected) {
    const bool actual = math::is_prime(num);
    std::cout << "is_prime(" << num << ") expected "
              << (expected ? "true" : "false") << ", actual "
              << (actual ? "true" : "false") << '\n';
    assert(actual == expected);
}

static std::string format_values(const std::vector<int64_t> &values) {
    std::ostringstream output;
    output << '{';
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            output << ", ";
        }
        output << values[i];
    }
    output << '}';
    return output.str();
}

static void tests() {
    // Boundary: values at or below 1 are not prime; 2 is the first prime.
    expect_is_prime(-1, false);
    expect_is_prime(0, false);
    expect_is_prime(1, false);
    expect_is_prime(2, true);

    // Composite and prime inputs from the requested interior values.
    expect_is_prime(9, false);
    expect_is_prime(11, true);
    expect_is_prime(12, false);
    expect_is_prime(3, true);
    expect_is_prime(4, false);
    expect_is_prime(-4, false);
    expect_is_prime(7, true);
    expect_is_prime(-7, false);

    const std::vector<int64_t> expected_primes = {2, 3, 5, 7, 11};
    std::vector<int64_t> actual_primes;
    for (int64_t candidate = 0; candidate < 12; ++candidate) {
        if (math::is_prime(candidate)) {
            actual_primes.push_back(candidate);
        }
    }
    std::cout << "Primes below exclusive bound 12 expected "
              << format_values(expected_primes) << ", actual "
              << format_values(actual_primes) << '\n';
    assert(actual_primes == expected_primes);

    expect_is_prime(19, true);
    expect_is_prime(50, false);
    expect_is_prime(115249, true);
    std::cout << "All prime-boundary tests have successfully passed (16 assertions)."
              << std::endl;
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    tests();  // perform self-tests implementations
    return 0;
}
