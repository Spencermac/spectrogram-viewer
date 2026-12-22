#include "image.h"

#include <algorithm>
#include <vector>

// This line makes the library compile its code into THIS file.
// It must appear in exactly one .cpp file in the whole project.
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace {

struct Rgb {
    unsigned char r, g, b;
};

// Five color stops, from quiet (index 0) to loud (index 4)
const unsigned char kStops[5][3] = {
    {  0,   0,   4},   // near black
    { 87,  16, 110},   // purple
    {188,  55,  84},   // red
    {249, 142,   9},   // orange
    {252, 255, 164},   // pale yellow
};

// t is 0.0 (quiet) to 1.0 (loud)
Rgb colorMap(double t) {
    t = std::clamp(t, 0.0, 1.0);
    const double scaled = t * 4.0;           // 4 gaps between 5 stops
    int i = static_cast<int>(scaled);        // which gap are we in?
    if (i > 3) {
        i = 3;                               // t == 1.0 lands exactly on the last stop
    }
    const double f = scaled - i;             // how far through that gap (0..1)

    Rgb c;
    c.r = static_cast<unsigned char>(kStops[i][0] + f * (kStops[i + 1][0] - kStops[i][0]));
    c.g = static_cast<unsigned char>(kStops[i][1] + f * (kStops[i + 1][1] - kStops[i][1]));
    c.b = static_cast<unsigned char>(kStops[i][2] + f * (kStops[i + 1][2] - kStops[i][2]));
    return c;
}

}  // namespace

bool saveSpectrogramPng(const Spectrogram& spec,
                        const std::string& filename,
                        double rangeDb,
                        std::string& error) {
    if (spec.frames.empty() || spec.numBins < 1) {
        error = "spectrogram is empty";
        return false;
    }
    if (rangeDb <= 0.0) {
        error = "dB range must be positive";
        return false;
    }

    const int width = static_cast<int>(spec.frames.size());  // one column per frame
    const int height = spec.numBins;                         // one row per bin

    // Find the loudest value, to anchor the color scale
    double maxDb = -1000.0;
    for (const auto& frame : spec.frames) {
        maxDb = std::max(maxDb, *std::max_element(frame.begin(), frame.end()));
    }
    const double minDb = maxDb - rangeDb;

    // 3 bytes (R, G, B) per pixel, stored row by row from the top
    std::vector<unsigned char> pixels(static_cast<size_t>(width) * height * 3);

    for (int y = 0; y < height; ++y) {
        const int bin = height - 1 - y;   // image row 0 is the TOP, so flip
        for (int x = 0; x < width; ++x) {
            const double t = (spec.frames[x][bin] - minDb) / rangeDb;
            const Rgb c = colorMap(t);
            const size_t idx = (static_cast<size_t>(y) * width + x) * 3;
            pixels[idx + 0] = c.r;
            pixels[idx + 1] = c.g;
            pixels[idx + 2] = c.b;
        }
    }

    // arguments: file, width, height, channels (3 = RGB), pixel data, bytes per row
    if (stbi_write_png(filename.c_str(), width, height, 3,
                       pixels.data(), width * 3) == 0) {
        error = "could not write " + filename;
        return false;
    }
    return true;
}