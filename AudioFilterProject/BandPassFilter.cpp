#include "BandPassFilter.h"

BandPassFilter::BandPassFilter(
    double alpha,
    int modDeg,
    const SineLookup& sine
)
    : LowPassFilter(alpha, modDeg, sine),
    HighPassFilter(alpha, modDeg, sine)
{
}

std::vector<double> BandPassFilter::process(
    const std::vector<double>& input
) {
    auto high = HighPassFilter::process(input);
    return LowPassFilter::process(high);
}
