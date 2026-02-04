#include "SineLookup.h"
#include <fstream>

int SineLookup::normalizeDeg(int deg) {
	deg %= 360;
	if (deg < 0) deg += 360;
	return deg;
}

bool SineLookup::loadFromFile(const char* path) {
	std::ifstream file(path);
	if (!file) return false;

	int d;
	double v;
	while (file >> d >> v) {
		table_[normalizeDeg(d)] = v;
	}
	return !table_.empty();
}

double SineLookup::sinDeg(int deg) const {
    deg = normalizeDeg(deg);

    auto it = table_.find(deg);
    if (it != table_.end())
        return it->second;

    auto upper = table_.lower_bound(deg);
    if (upper == table_.begin())
        return upper->second;
    if (upper == table_.end())
        return std::prev(upper)->second;

    auto lower = std::prev(upper);

    double x0 = lower->first;
    double y0 = lower->second;
    double x1 = upper->first;
    double y1 = upper->second;

    double t = (deg - x0) / (x1 - x0);
    return y0 + t * (y1 - y0);
}