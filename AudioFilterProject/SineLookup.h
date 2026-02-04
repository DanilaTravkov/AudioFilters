#pragma once
#include <map>

class SineLookup {
public:
    bool loadFromFile(const char* path);
    double sinDeg(int deg) const;

private:
    std::map<int, double> table_;

    static int normalizeDeg(int deg);
};
