# Radar Signal Processing

A C++ radar signal processing library implementing FFT-based range-Doppler processing, CFAR target detection, and Doppler velocity estimation for automotive radar systems.

## Overview

This project processes simulated radar return signals to detect and characterize targets. It implements range FFT processing, Doppler processing via 2D FFT, and Constant False Alarm Rate (CFAR) detection for robust target identification.

## Project Structure

```
radar-signal-processing/
├── src/
│   ├── main.cpp               # Entry point
│   ├── signal_generator.h/cpp # Radar signal simulation
│   ├── fft_processor.h/cpp    # FFT range processing
│   ├── cfar_detector.h/cpp    # CFAR target detection
│   ├── doppler_processor.h/cpp # Doppler velocity estimation
│   └── utils.h/cpp            # DSP utility functions
├── tests/
│   ├── test_fft.cpp
│   └── test_cfar.cpp
├── config/
│   └── radar_config.txt
├── CMakeLists.txt
└── README.md
```

## Building

```bash
mkdir build && cd build
cmake ..
make
```

## Algorithms

- **Range FFT**: Fast Fourier Transform for range estimation
- **CFAR Detection**: Constant False Alarm Rate for adaptive thresholding
- **Doppler Processing**: 2D FFT for velocity estimation
- **Windowing**: Hamming, Hanning, Blackman windows

## License

MIT License
