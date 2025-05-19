cmake_minimum_required(VERSION 3.14)
project(RadarSignalProcessing VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(radar_processor
    src/main.cpp
    src/signal_generator.cpp
    src/fft_processor.cpp
    src/cfar_detector.cpp
    src/doppler_processor.cpp
    src/utils.cpp
)
target_include_directories(radar_processor PRIVATE src)

add_executable(test_fft tests/test_fft.cpp src/fft_processor.cpp src/utils.cpp)
target_include_directories(test_fft PRIVATE src)

add_executable(test_cfar tests/test_cfar.cpp src/cfar_detector.cpp src/utils.cpp)
target_include_directories(test_cfar PRIVATE src)
