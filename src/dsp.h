#pragma once

#include <complex>
#include <vector>

// Hann window of length n
std::vector<double> hannWindow(int n);

// In-place FFT. The size of 'data' must be a power of 2.
void fft(std::vector<std::complex<double>>& data);

// Spectrogram: one row of dB values per time frame
struct Spectrogram {
    int sampleRate = 0;
    int fftSize = 0;
    int hop = 0;
    int numBins = 0;                           // fftSize / 2 + 1
    std::vector<std::vector<double>> frames;   // frames[time][bin], in dB
};

// Returns false (and an empty result) if fftSize isn't a power of 2
bool computeSpectrogram(const std::vector<double>& samples,
                        int sampleRate,
                        int fftSize,
                        int hop,
                        Spectrogram& result);