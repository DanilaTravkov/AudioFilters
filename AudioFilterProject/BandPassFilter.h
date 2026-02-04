#pragma once
#include "LowPassFilter.h"
#include "HighPassFilter.h"

class BandPassFilter : public LowPassFilter, public HighPassFilter {
public:
    BandPassFilter(double alpha, int modDeg, const SineLookup& sine);

    std::vector<double> process(
        const std::vector<double>& input
    ) override;
};
