#include <iostream>
#include <cassert>
#include <cmath>
#include <complex>
#include "../src/fft_processor.h"

void testFFTSize() {
    std::vector<std::complex<double>> data(8, {1.0, 0.0});
    FFTProcessor::fft(data);
    assert(data.size() == 8);
    assert(std::abs(data[0].real() - 8.0) < 1e-8);
    for (int i = 1; i < 8; ++i) assert(std::abs(data[i]) < 1e-8);
    std::cout << "[PASS] testFFTSize" << std::endl;
}

void testMagnitude() {
    std::vector<std::complex<double>> data = {{3.0, 4.0}, {1.0, 0.0}};
    auto mag = FFTProcessor::magnitude(data);
    assert(std::abs(mag[0] - 5.0) < 1e-8);
    assert(std::abs(mag[1] - 1.0) < 1e-8);
    std::cout << "[PASS] testMagnitude" << std::endl;
}

void testWindow() {
    auto w = FFTProcessor::hammingWindow(8);
    assert(w.size() == 8);
    assert(w[0] > 0.0);
    assert(w[4] > w[0]);
    std::cout << "[PASS] testWindow" << std::endl;
}

int main() {
    std::cout << "Running FFT Tests..." << std::endl;
    testFFTSize();
    testMagnitude();
    testWindow();
    std::cout << "All FFT tests passed!" << std::endl;
    return 0;
}
