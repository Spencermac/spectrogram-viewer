#pragma once

#include <string>

#include "dsp.h"

// Render a spectrogram to a PNG using a color map.
// rangeDb: how many dB below the loudest point still show up.
// Time runs left to right, frequency runs bottom (low) to top (high).
bool saveSpectrogramPng(const Spectrogram& spec,
                        const std::string& filename,
                        double rangeDb,
                        std::string& error);