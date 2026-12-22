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

add_library(dsp src/dsp.cpp)

add_executable(gen_chirp src/gen_chirp.cpp)
target_link_libraries(gen_chirp PRIVATE wavio)

add_executable(spectro_text src/spectro_text.cpp)
target_link_libraries(spectro_text PRIVATE wavio dsp)

# Image output (uses the stb_image_write header in third_party/)
add_library(imageout src/image.cpp)
target_include_directories(imageout PRIVATE third_party)
target_link_libraries(imageout PUBLIC dsp)

add_executable(spectro_png src/spectro_png.cpp)
target_link_libraries(spectro_png PRIVATE wavio dsp imageout)