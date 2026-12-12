#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

#include "dsp.h"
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

    Spectrogram spec;
    if (!computeSpectrogram(wav.samples, wav.sampleRate, 1024, 512, spec) ||
        spec.frames.empty()) {
        std::cerr << "Could not compute spectrogram (file too short?)\n";
        return 1;
    }

    const int numFrames = static_cast<int>(spec.frames.size());
    const double binWidth = static_cast<double>(spec.sampleRate) / spec.fftSize;

    // Loudest value anywhere, used to set the display range
    double maxDb = -1000.0;
    for (const auto& frame : spec.frames) {
        maxDb = std::max(maxDb, *std::max_element(frame.begin(), frame.end()));
    }

    const int rows = 20;       // frequency rows on screen
    const int cols = 70;       // time columns on screen
    const double rangeDb = 60.0;  // show the top 60 dB
    const std::string shades = " .:-=+*#%@";

    std::cout << "Frames: " << numFrames << "   Bins: " << spec.numBins
              << "   Bin width: " << binWidth << " Hz"
              << "   Loudest: " << maxDb << " dB\n\n";

    for (int r = rows - 1; r >= 0; --r) {  // top of screen = high frequency
        const int binStart = r * spec.numBins / rows;
        const int binEnd = std::max(binStart + 1, (r + 1) * spec.numBins / rows);

        std::cout << std::setw(6) << static_cast<int>(binEnd * binWidth) << " Hz |";

        for (int c = 0; c < cols; ++c) {
            const int frameIdx = c * numFrames / cols;
            double level = -1000.0;
            for (int k = binStart; k < binEnd && k < spec.numBins; ++k) {
                level = std::max(level, spec.frames[frameIdx][k]);
            }
            double t = (level - (maxDb - rangeDb)) / rangeDb;  // 0..1
            t = std::clamp(t, 0.0, 1.0);
            std::cout << shades[static_cast<int>(t * 9.0)];
        }
        std::cout << "\n";
    }

    std::cout << "          +" << std::string(cols, '-') << "> time\n";
    return 0;
}