#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "wav.h"

int main() {
    const int sampleRate = 44100;
    const double startFreq = 500.0;
    const double endFreq = 10000.0;
    const double duration = 5.0;
    const double amplitude = 0.05;
    const double pi = 3.14159265358979323846;

    const int numSamples = static_cast<int>(sampleRate * duration);
    const double sweepRate = (endFreq - startFreq) / duration;  // Hz per second

    std::vector<double> samples(numSamples);
    for (int i = 0; i < numSamples; ++i) {
        const double t = static_cast<double>(i) / sampleRate;
        // Phase is the integral of frequency over time
        const double phase = 2.0 * pi * (startFreq * t + 0.5 * sweepRate * t * t);
        samples[i] = amplitude * std::sin(phase);
    }

    const std::string filename = "chirp.wav";
    if (!writeWav(filename, samples, sampleRate)) {
        std::cerr << "Error: could not write " << filename << "\n";
        return 1;
    }
    std::cout << "Wrote " << filename << "\n";
    return 0;
}