#pragma once

#include <string>
#include <vector>

// Holds the result of reading a WAV file
struct WavData {
    int sampleRate = 0;
    int numChannels = 0;
    std::vector<double> samples;  // first channel only, scaled to -1.0 .. 1.0
};

// Save mono samples (-1.0 to 1.0) as a 16-bit WAV file
bool writeWav(const std::string& filename,
              const std::vector<double>& samples,
              int sampleRate);

// Load a 16-bit PCM WAV file. On failure, returns false and fills in 'error'
bool readWav(const std::string& filename,
             WavData& result,
             std::string& error);