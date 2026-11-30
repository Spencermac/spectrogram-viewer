cmake_minimum_required(VERSION 3.16)
project(SpectrogramViewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(spectrogram src/main.cpp)

add_executable(gen_sine src/gen_sine.cpp)
