#include <cmath>
#include <iostream>
#include <vector>

int main() {
    // Settings for our test tone
    const int sampleRate = 44100;      // samples per second
    const double frequency = 440.0;    // Hz
    const double duration = 2.0;       // seconds
    const double amplitude = 0.5;      // between 0.0 and 1.0
    const double pi = 3.14159265358979323846;

    // How many samples do we need in total?
    const int numSamples = static_cast<int>(sampleRate * duration);

    // Create a container to hold them all
    std::vector<double> samples(numSamples);

    // Fill it in, one sample at a time
    for (int i = 0; i < numSamples; ++i) {
        double t = static_cast<double>(i) / sampleRate;
        samples[i] = amplitude * std::sin(2.0 * pi * frequency * t);
    }

    // Print the first few samples so we can see what we made
    std::cout << "Generated " << numSamples << " samples\n";
    for (int i = 0; i < 10; ++i) {
        std::cout << "sample " << i << ": " << samples[i] << "\n";
    }

    return 0;
}