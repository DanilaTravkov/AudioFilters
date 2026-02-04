#include "HighPassFilter.h"

static constexpr double MOD_AMPL = 0.1;

HighPassFilter::HighPassFilter(
    double alpha,
    int modDeg,
    const SineLookup& sine
)
    : modDeg_(modDeg), sine_(sine)
{
    alpha_ = alpha;
}


std::vector<double> HighPassFilter::process(
    const std::vector<double>& input
) {
    std::vector<double> y(input.size());
    if (input.empty()) return y;

    y[0] = 0.0;

    for (size_t n = 1; n < input.size(); ++n) {
        int deg = (n * modDeg_) % 360;
        double m = 1.0 + MOD_AMPL * sine_.sinDeg(deg);

        y[n] = alpha_ * (y[n - 1] + m * input[n] - m * input[n - 1]);
    }
    return y;
}
