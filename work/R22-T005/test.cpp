#include <cassert>
#include <cstddef>
#include <cmath>
#include <cstdint>
#include <vector>

#include "../../math/integral_approximation2.cpp"

int main() {
    using math::monte_carlo::Function;
    using math::monte_carlo::generate_samples;

    const Function standard_normal = [](double& x) {
        return std::exp(-x * x / 2.0);
    };
    const double minimal_start = 0.0;
    const uint32_t minimal_count = 1;
    const uint32_t minimal_discard = 0;
    const uint32_t seed = 12345;
    const std::vector<double> minimal_expected = {0.086185081206168329};

    const auto minimal_first = generate_samples(
        minimal_start, standard_normal, minimal_count, minimal_discard, seed);
    assert(minimal_first.size() == minimal_count);
    assert(std::abs(minimal_first[0] - minimal_expected[0]) < 1e-12);

    const auto repeated = generate_samples(
        minimal_start, standard_normal, minimal_count, minimal_discard, seed);
    assert(repeated == minimal_first);

    const double ordinary_start = 10.0;
    const uint32_t ordinary_count = 5;
    const uint32_t ordinary_discard = 2;
    const std::vector<double> ordinary_expected = {
        9.4444155093556681, 9.4444155093556681, 9.4444155093556681,
        9.4444155093556681, 8.1136163541470143};
    const auto ordinary = generate_samples(ordinary_start, standard_normal,
                                           ordinary_count, ordinary_discard,
                                           seed);
    assert(ordinary.size() == ordinary_count);
    for (size_t i = 0; i < ordinary_expected.size(); ++i) {
        assert(std::abs(ordinary[i] - ordinary_expected[i]) < 1e-12);
    }

    const auto after_other_input = generate_samples(
        minimal_start, standard_normal, minimal_count, minimal_discard, seed);
    assert(after_other_input == minimal_first);
}
