#pragma once
#include <vector>

class WavWriter {
public:
    static bool write(
        const char* path,
        const std::vector<double>& samples,
        int sampleRate = 44100
    );
};
