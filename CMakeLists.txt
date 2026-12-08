cmake_minimum_required(VERSION 3.16)
project(SpectrogramViewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(wavio src/wav.cpp)

add_executable(spectrogram src/main.cpp)
target_link_libraries(spectrogram PRIVATE wavio)

add_executable(gen_sine src/gen_sine.cpp)
target_link_libraries(gen_sine PRIVATE wavio)

add_executable(fft_demo src/fft_demo.cpp)
target_link_libraries(fft_demo PRIVATE wavio)