#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "wav.h"

int main() {
    const int sampleRate = 44100;
    const double frequency = 1000.0;
    const double duration = 2.0;
    const double amplitude = 0.5;
    const double pi = 3.14159265358979323846;

    const int numSamples = static_cast<int>(sampleRate * duration);
    std::vector<double> samples(numSamples);

    for (int i = 0; i < numSamples; ++i) {
        double t = static_cast<double>(i) / sampleRate;
        samples[i] = amplitude * std::sin(2.0 * pi * frequency * t);
    }

    const std::string filename = "sine.wav";
    if (writeWav(filename, samples, sampleRate)) {
        std::cout << "Wrote " << numSamples << " samples to " << filename << "\n";
    } else {
        std::cerr << "Error: could not write " << filename << "\n";
        return 1;
    }

    return 0;
}