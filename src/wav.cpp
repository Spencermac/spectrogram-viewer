#include "wav.h"

#include <algorithm>
#include <cstdint>
#include <fstream>

// ---------- Writing ----------

static void writeUint16(std::ofstream& out, std::uint16_t value) {
    out.put(static_cast<char>(value & 0xFF));
    out.put(static_cast<char>((value >> 8) & 0xFF));
}

static void writeUint32(std::ofstream& out, std::uint32_t value) {
    out.put(static_cast<char>(value & 0xFF));
    out.put(static_cast<char>((value >> 8) & 0xFF));
    out.put(static_cast<char>((value >> 16) & 0xFF));
    out.put(static_cast<char>((value >> 24) & 0xFF));
}

bool writeWav(const std::string& filename,
              const std::vector<double>& samples,
              int sampleRate) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        return false;
    }

    const std::uint16_t numChannels = 1;
    const std::uint16_t bitsPerSample = 16;
    const std::uint16_t bytesPerSample = bitsPerSample / 8;
    const std::uint32_t dataSize =
        static_cast<std::uint32_t>(samples.size() * numChannels * bytesPerSample);

    out.write("RIFF", 4);
    writeUint32(out, 36 + dataSize);
    out.write("WAVE", 4);

    out.write("fmt ", 4);
    writeUint32(out, 16);
    writeUint16(out, 1);
    writeUint16(out, numChannels);
    writeUint32(out, static_cast<std::uint32_t>(sampleRate));
    writeUint32(out, sampleRate * numChannels * bytesPerSample);
    writeUint16(out, numChannels * bytesPerSample);
    writeUint16(out, bitsPerSample);

    out.write("data", 4);
    writeUint32(out, dataSize);

    for (double s : samples) {
        s = std::clamp(s, -1.0, 1.0);
        std::int16_t value = static_cast<std::int16_t>(s * 32767.0);
        writeUint16(out, static_cast<std::uint16_t>(value));
    }

    return true;
}

// ---------- Reading ----------

static bool readUint16(std::istream& in, std::uint16_t& value) {
    unsigned char b[2];
    in.read(reinterpret_cast<char*>(b), 2);
    if (!in) {
        return false;
    }
    value = static_cast<std::uint16_t>(b[0] | (b[1] << 8));
    return true;
}

static bool readUint32(std::istream& in, std::uint32_t& value) {
    unsigned char b[4];
    in.read(reinterpret_cast<char*>(b), 4);
    if (!in) {
        return false;
    }
    value = static_cast<std::uint32_t>(b[0])
          | (static_cast<std::uint32_t>(b[1]) << 8)
          | (static_cast<std::uint32_t>(b[2]) << 16)
          | (static_cast<std::uint32_t>(b[3]) << 24);
    return true;
}

static bool readTag(std::istream& in, std::string& tag) {
    char buf[4];
    in.read(buf, 4);
    if (!in) {
        return false;
    }
    tag.assign(buf, 4);
    return true;
}

bool readWav(const std::string& filename,
             WavData& result,
             std::string& error) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) {
        error = "could not open file";
        return false;
    }

    // --- RIFF header: "RIFF", total size, "WAVE" ---
    std::string tag;
    std::uint32_t riffSize = 0;
    if (!readTag(in, tag) || tag != "RIFF") {
        error = "not a RIFF file";
        return false;
    }
    if (!readUint32(in, riffSize)) {
        error = "file too short";
        return false;
    }
    if (!readTag(in, tag) || tag != "WAVE") {
        error = "not a WAVE file";
        return false;
    }

    // --- Walk through the chunks ---
    bool haveFormat = false;
    std::uint16_t audioFormat = 0, numChannels = 0, blockAlign = 0, bitsPerSample = 0;
    std::uint32_t sampleRate = 0, byteRate = 0;

    while (true) {
        std::string chunkId;
        std::uint32_t chunkSize = 0;
        if (!readTag(in, chunkId) || !readUint32(in, chunkSize)) {
            error = "no data chunk found";
            return false;
        }

        if (chunkId == "fmt ") {
            if (chunkSize < 16 ||
                !readUint16(in, audioFormat) ||
                !readUint16(in, numChannels) ||
                !readUint32(in, sampleRate) ||
                !readUint32(in, byteRate) ||
                !readUint16(in, blockAlign) ||
                !readUint16(in, bitsPerSample)) {
                error = "bad fmt chunk";
                return false;
            }
            in.seekg(chunkSize - 16, std::ios::cur);  // skip any extra format bytes
            haveFormat = true;
        } else if (chunkId == "data") {
            if (!haveFormat) {
                error = "data chunk came before fmt chunk";
                return false;
            }
            if (audioFormat != 1 || bitsPerSample != 16) {
                error = "only 16-bit PCM WAV files are supported";
                return false;
            }
            if (numChannels == 0) {
                error = "file reports zero channels";
                return false;
            }

            const std::uint32_t bytesPerFrame = numChannels * 2u;
            const std::uint32_t numFrames = chunkSize / bytesPerFrame;

            result.sampleRate = static_cast<int>(sampleRate);
            result.numChannels = numChannels;
            result.samples.clear();
            result.samples.reserve(numFrames);

            for (std::uint32_t frame = 0; frame < numFrames; ++frame) {
                for (std::uint16_t ch = 0; ch < numChannels; ++ch) {
                    std::uint16_t raw = 0;
                    if (!readUint16(in, raw)) {
                        error = "file ended early";
                        return false;
                    }
                    if (ch == 0) {  // keep only the first channel for now
                        std::int16_t value = static_cast<std::int16_t>(raw);
                        result.samples.push_back(value / 32768.0);
                    }
                }
            }
            return true;
        } else {
            // Not a chunk we care about: skip its contents.
            // Chunks are padded to an even size, hence the "+ (chunkSize & 1)".
            in.seekg(chunkSize + (chunkSize & 1u), std::ios::cur);
        }
    }
}