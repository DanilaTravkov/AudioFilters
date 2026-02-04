#pragma once
#include <vector>

class Filter {
public:
	virtual ~Filter() = default;

	virtual std::vector<double> process(
		const std::vector<double>& input
	) = 0;

protected:
	double alpha_;
};