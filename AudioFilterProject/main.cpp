#include <iostream>
#include <fstream>
#include <memory>
#include <cstdlib>

#include "LowPassFilter.h"
#include "HighPassFilter.h"
#include "BandPassFilter.h"
#include "SineLookup.h"
#include "WavWriter.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cout << "Usage: <lowpass|highpass|bandpass> alpha mod_deg\n";
        return 1;
    }

    std::string type = argv[1];
    double alpha = std::atof(argv[2]);
    int modDeg = std::atoi(argv[3]);

    SineLookup sine;
    if (!sine.loadFromFile("sine_table.txt")) {
        std::cerr << "Cannot load sine_table.txt\n";
        return 1;
    }

    std::ifstream signalFile("signal.txt");
    if (!signalFile) {
        std::cerr << "Cannot load signal.txt\n";
        return 1;
    }

    std::vector<double> signal;
    double s;
    while (signalFile >> s) {
        signal.push_back(s);
    }

    std::unique_ptr<Filter> filter;
    std::vector<double> output;

    if (type == "lowpass") {
        LowPassFilter f(alpha, modDeg, sine);
        output = f.process(signal);
    }
    else if (type == "highpass") {
        HighPassFilter f(alpha, modDeg, sine);
        output = f.process(signal);
    }
    else if (type == "bandpass") {
        BandPassFilter f(alpha, modDeg, sine);
        output = f.process(signal);
    }
    else {
        std::cerr << "Unknown filter type\n";
        return 1;
    }

    if (!WavWriter::write("output.wav", output)) {
        std::cerr << "WAV write failed\n";
        return 1;
    }

    std::cout << "output.wav generated successfully\n";
    return 0;
}
