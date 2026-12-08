#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "wav.h"

const double kPi = 3.14159265358979323846;

// Hann window: fades smoothly from 0 up to 1 and back to 0
std::vector<double> hannWindow(int n) {
    std::vector<double> w(n);
    for (int i = 0; i < n; ++i) {
        w[i] = 0.5 - 0.5 * std::cos(2.0 * kPi * i / n);
    }
    return w;
}

// Slow, simple DFT. Returns the magnitude of bins 0 .. N/2
std::vector<double> computeDft(const std::vector<double>& x) {
    const int n = static_cast<int>(x.size());
    const int numBins = n / 2 + 1;
    std::vector<double> magnitudes(numBins);

    for (int k = 0; k < numBins; ++k) {
        double real = 0.0;
        double imag = 0.0;
        for (int i = 0; i < n; ++i) {
            double angle = 2.0 * kPi * k * i / n;
            real += x[i] * std::cos(angle);
            imag -= x[i] * std::sin(angle);
        }
        magnitudes[k] = std::sqrt(real * real + imag * imag);
    }
    return magnitudes;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file.wav> [nowindow]\n";
        return 1;
    }
    const bool useWindow = !(argc >= 3 && std::string(argv[2]) == "nowindow");

    WavData wav;
    std::string error;
    if (!readWav(argv[1], wav, error)) {
        std::cerr << "Error reading " << argv[1] << ": " << error << "\n";
        return 1;
    }

    const int n = 2048;  // chunk size
    if (wav.samples.size() < static_cast<size_t>(n)) {
        std::cerr << "File too short: need at least " << n << " samples\n";
        return 1;
    }

    // Take the first n samples
    std::vector<double> chunk(wav.samples.begin(), wav.samples.begin() + n);

    // Optionally apply the window, and track the sum of the window values
    double windowSum = n;  // with no window, every weight is 1, so the sum is n
    if (useWindow) {
        std::vector<double> w = hannWindow(n);
        windowSum = 0.0;
        for (int i = 0; i < n; ++i) {
            chunk[i] *= w[i];
            windowSum += w[i];
        }
    }

    std::vector<double> mags = computeDft(chunk);

    // Scale so a pure tone reports (roughly) its true amplitude
    for (double& m : mags) {
        m *= 2.0 / windowSum;
    }

    // Find the strongest bin
    const int peakBin = static_cast<int>(
        std::max_element(mags.begin(), mags.end()) - mags.begin());
    const double binWidth = static_cast<double>(wav.sampleRate) / n;

    std::cout << "Window:      " << (useWindow ? "Hann" : "none") << "\n";
    std::cout << "Chunk size:  " << n << " samples\n";
    std::cout << "Bin width:   " << binWidth << " Hz\n";
    std::cout << "Peak bin:    " << peakBin << " ("
              << peakBin * binWidth << " Hz)\n\n";

    std::cout << "Bins around the peak:\n";
    const int first = std::max(0, peakBin - 4);
    const int last = std::min(static_cast<int>(mags.size()) - 1, peakBin + 4);
    for (int k = first; k <= last; ++k) {
        std::cout << "  bin " << k << "  " << k * binWidth << " Hz  "
                  << mags[k] << "\n";
    }

    return 0;
}