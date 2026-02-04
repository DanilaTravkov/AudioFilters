#pragma once
#include "Filter.h"
#include "SineLookup.h"

class LowPassFilter : public Filter {
public:
    LowPassFilter(double alpha, int modDeg, const SineLookup& sine);

    std::vector<double> process(
        const std::vector<double>& input
    ) override;

protected:
    int modDeg_;
    const SineLookup& sine_;
};
