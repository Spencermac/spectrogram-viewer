#include <cmath>
#include <iostream>
#include <string>

#include "wav.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file.wav>\n";
        return 1;
    }

    WavData wav;
    std::string error;
    if (!readWav(argv[1], wav, error)) {
        std::cerr << "Error reading " << argv[1] << ": " << error << "\n";
        return 1;
    }

    double peak = 0.0;
    for (double s : wav.samples) {
        peak = std::max(peak, std::abs(s));
    }

    const double duration = static_cast<double>(wav.samples.size()) / wav.sampleRate;

    std::cout << "File:        " << argv[1] << "\n";
    std::cout << "Sample rate: " << wav.sampleRate << " Hz\n";
    std::cout << "Channels:    " << wav.numChannels << "\n";
    std::cout << "Samples:     " << wav.samples.size() << "\n";
    std::cout << "Duration:    " << duration << " s\n";
    std::cout << "Peak level:  " << peak << "\n";
    std::cout << "Nyquist:     " << wav.sampleRate / 2 << " Hz\n";

    return 0;
}