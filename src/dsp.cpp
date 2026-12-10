#include "dsp.h"

#include <algorithm>
#include <cmath>

static const double kPi = 3.14159265358979323846;

std::vector<double> hannWindow(int n) {
    std::vector<double> w(n);
    for (int i = 0; i < n; ++i) {
        w[i] = 0.5 - 0.5 * std::cos(2.0 * kPi * i / n);
    }
    return w;
}

void fft(std::vector<std::complex<double>>& a) {
    const size_t n = a.size();

    // Step 1: reorder the samples (bit-reversal permutation) so the
    // butterflies below can work in place.
    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            std::swap(a[i], a[j]);
        }
    }

    // Step 2: combine small transforms into bigger ones (butterflies).
    for (size_t len = 2; len <= n; len <<= 1) {
        const double angle = -2.0 * kPi / static_cast<double>(len);
        const std::complex<double> wlen(std::cos(angle), std::sin(angle));
        for (size_t i = 0; i < n; i += len) {
            std::complex<double> w(1.0, 0.0);
            for (size_t j = 0; j < len / 2; ++j) {
                const std::complex<double> u = a[i + j];
                const std::complex<double> v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
}

bool computeSpectrogram(const std::vector<double>& samples,
                        int sampleRate,
                        int fftSize,
                        int hop,
                        Spectrogram& result) {
    result = Spectrogram();
    if (fftSize < 2 || (fftSize & (fftSize - 1)) != 0 || hop < 1) {
        return false;
    }

    result.sampleRate = sampleRate;
    result.fftSize = fftSize;
    result.hop = hop;
    result.numBins = fftSize / 2 + 1;

    const std::vector<double> window = hannWindow(fftSize);
    double windowSum = 0.0;
    for (double w : window) {
        windowSum += w;
    }

    std::vector<std::complex<double>> buffer(fftSize);

    for (size_t start = 0; start + fftSize <= samples.size(); start += hop) {
        // Copy one frame, applying the window
        for (int i = 0; i < fftSize; ++i) {
            buffer[i] = samples[start + i] * window[i];
        }

        fft(buffer);

        // Magnitude -> amplitude -> dB, for bins 0 .. N/2
        std::vector<double> row(result.numBins);
        for (int k = 0; k < result.numBins; ++k) {
            const double amplitude = std::abs(buffer[k]) * 2.0 / windowSum;
            row[k] = 20.0 * std::log10(std::max(amplitude, 1e-6));
        }
        result.frames.push_back(row);
    }

    return true;
}