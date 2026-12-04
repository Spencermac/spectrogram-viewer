#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Write a 16-bit number to the file, least significant byte first
void writeUint16(std::ofstream& out, std::uint16_t value) {
    out.put(static_cast<char>(value & 0xFF));
    out.put(static_cast<char>((value >> 8) & 0xFF));
}

// Write a 32-bit number to the file, least significant byte first
void writeUint32(std::ofstream& out, std::uint32_t value) {
    out.put(static_cast<char>(value & 0xFF));
    out.put(static_cast<char>((value >> 8) & 0xFF));
    out.put(static_cast<char>((value >> 16) & 0xFF));
    out.put(static_cast<char>((value >> 24) & 0xFF));
}

// Save samples (-1.0 to 1.0) as a mono, 16-bit WAV file
bool writeWav(const std::string& filename,
              const std::vector<double>& samples,
              int sampleRate) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        return false;  // couldn't open the file
    }

    const std::uint16_t numChannels = 1;
    const std::uint16_t bitsPerSample = 16;
    const std::uint16_t bytesPerSample = bitsPerSample / 8;
    const std::uint32_t dataSize =
        static_cast<std::uint32_t>(samples.size() * numChannels * bytesPerSample);

    // --- Header ---
    out.write("RIFF", 4);
    writeUint32(out, 36 + dataSize);
    out.write("WAVE", 4);

    out.write("fmt ", 4);
    writeUint32(out, 16);                                   // size of this section
    writeUint16(out, 1);                                    // 1 = PCM
    writeUint16(out, numChannels);
    writeUint32(out, static_cast<std::uint32_t>(sampleRate));
    writeUint32(out, sampleRate * numChannels * bytesPerSample);  // byte rate
    writeUint16(out, numChannels * bytesPerSample);         // block align
    writeUint16(out, bitsPerSample);

    out.write("data", 4);
    writeUint32(out, dataSize);

    // --- Samples ---
    for (double s : samples) {
        s = std::clamp(s, -1.0, 1.0);  // guard against values out of range
        std::int16_t value = static_cast<std::int16_t>(s * 32767.0);
        writeUint16(out, static_cast<std::uint16_t>(value));
    }

    return true;
}

int main() {
    // Settings for our test tone
    const int sampleRate = 44100;      // samples per second
    const double frequency = 440.0;    // Hz
    const double duration = 2.0;       // seconds
    const double amplitude = 0.5;      // between 0.0 and 1.0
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