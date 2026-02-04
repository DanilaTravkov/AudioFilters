#include "LowPassFilter.h"

static constexpr double MOD_AMPL = 0.1;

LowPassFilter::LowPassFilter(
    double alpha,
    int modDeg,
    const SineLookup& sine
)
    : modDeg_(modDeg), sine_(sine)
{
    alpha_ = alpha;
}

std::vector<double> LowPassFilter::process(
    const std::vector<double>& input
) {
    std::vector<double> y(input.size());
    if (input.empty()) return y;

    y[0] = input[0];

    for (size_t n = 1; n < input.size(); ++n) {
        int deg = (n * modDeg_) % 360;
        double m = 1.0 + MOD_AMPL * sine_.sinDeg(deg);

        y[n] = y[n - 1] + alpha_ * (m * input[n] - y[n - 1]);
    }
    return y;
}
