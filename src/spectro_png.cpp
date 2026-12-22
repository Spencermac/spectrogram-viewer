#include <cstdlib>
#include <iostream>
#include <string>

#include "dsp.h"
#include "image.h"
#include "wav.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0]
                  << " <input.wav> <output.png> [fftSize=1024] [rangeDb=80]\n";
        return 1;
    }

    const int fftSize = (argc >= 4) ? std::atoi(argv[3]) : 1024;
    const double rangeDb = (argc >= 5) ? std::atof(argv[4]) : 80.0;
    const int hop = fftSize / 2;   // 50% overlap

    WavData wav;
    std::string error;
    if (!readWav(argv[1], wav, error)) {
        std::cerr << "Error reading " << argv[1] << ": " << error << "\n";
        return 1;
    }

    Spectrogram spec;
    if (!computeSpectrogram(wav.samples, wav.sampleRate, fftSize, hop, spec) ||
        spec.frames.empty()) {
        std::cerr << "Could not compute spectrogram (FFT size must be a power of 2, "
                     "and the file must be at least one frame long)\n";
        return 1;
    }

    if (!saveSpectrogramPng(spec, argv[2], rangeDb, error)) {
        std::cerr << "Error: " << error << "\n";
        return 1;
    }

    const double binWidth = static_cast<double>(spec.sampleRate) / spec.fftSize;
    std::cout << "Wrote " << argv[2] << " (" << spec.frames.size() << " x "
              << spec.numBins << " pixels)\n"
              << "Frequency range: 0 to " << spec.sampleRate / 2 << " Hz, "
              << binWidth << " Hz per pixel row\n"
              << "Time per pixel column: "
              << static_cast<double>(hop) / spec.sampleRate << " s\n";
    return 0;
}