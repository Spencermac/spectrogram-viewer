#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr double kPi = 3.14159265358979323846;

// WAV files store numbers in little-endian byte order (low byte first).
void writeU16(std::ofstream& out, std::uint16_t value) {
    const char bytes[2] = {
        static_cast<char>(value & 0xFF),
        static_cast<char>((value >> 8) & 0xFF)
    };
    out.write(bytes, 2);
}

void writeU32(std::ofstream& out, std::uint32_t value) {
    const char bytes[4] = {
        static_cast<char>(value & 0xFF),
        static_cast<char>((value >> 8) & 0xFF),
        static_cast<char>((value >> 16) & 0xFF),
        static_cast<char>((value >> 24) & 0xFF)
    };
    out.write(bytes, 4);
}

std::vector<std::int16_t> generateSine(double frequencyHz,
                                       double durationSec,
                                       std::uint32_t sampleRate,
                                       double amplitude) {
    const auto numSamples = static_cast<std::size_t>(durationSec * sampleRate);
    std::vector<std::int16_t> samples(numSamples);

    for (std::size_t i = 0; i < numSamples; ++i) {
        const double t = static_cast<double>(i) / sampleRate;
        const double value = amplitude * std::sin(2.0 * kPi * frequencyHz * t);
        samples[i] = static_cast<std::int16_t>(value * 32767.0);
    }
    return samples;
}

bool writeWav(const std::string& filename,
              const std::vector<std::int16_t>& samples,
              std::uint32_t sampleRate) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        return false;
    }

    const std::uint16_t channels = 1;
    const std::uint16_t bitsPerSample = 16;
    const std::uint16_t blockAlign = channels * bitsPerSample / 8;
    const std::uint32_t byteRate = sampleRate * blockAlign;
    const std::uint32_t dataSize =
        static_cast<std::uint32_t>(samples.size() * sizeof(std::int16_t));

    // RIFF header
    out.write("RIFF", 4);
    writeU32(out, 36 + dataSize);
    out.write("WAVE", 4);

    // "fmt " chunk: describes the audio format
    out.write("fmt ", 4);
    writeU32(out, 16);        // size of this chunk
    writeU16(out, 1);         // format 1 = PCM
    writeU16(out, channels);
    writeU32(out, sampleRate);
    writeU32(out, byteRate);
    writeU16(out, blockAlign);
    writeU16(out, bitsPerSample);

    // "data" chunk: the samples themselves
    out.write("data", 4);
    writeU32(out, dataSize);
    for (std::int16_t s : samples) {
        writeU16(out, static_cast<std::uint16_t>(s));
    }

    return out.good();
}

}  // namespace

int main() {
    const std::uint32_t sampleRate = 44100;
    const double frequencyHz = 440.0;
    const double durationSec = 3.0;
    const double amplitude = 0.5;  // half of full scale, avoids clipping

    const auto samples = generateSine(frequencyHz, durationSec, sampleRate, amplitude);

    const std::string filename = "sine_440hz.wav";
    if (!writeWav(filename, samples, sampleRate)) {
        std::cerr << "Failed to write " << filename << "\n";
        return 1;
    }

    std::cout << "Wrote " << samples.size() << " samples to " << filename << "\n";
    return 0;
}