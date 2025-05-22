#include "fft_processor.h"
#include <cmath>
#include <algorithm>

void FFTProcessor::fft(std::vector<std::complex<double>>& data) {
    int N = data.size();
    if (N <= 1) return;
    std::vector<std::complex<double>> even(N/2), odd(N/2);
    for (int i = 0; i < N/2; ++i) {
        even[i] = data[2*i];
        odd[i] = data[2*i+1];
    }
    fft(even);
    fft(odd);
    for (int k = 0; k < N/2; ++k) {
        double angle = -2.0 * M_PI * k / N;
        std::complex<double> w(std::cos(angle), std::sin(angle));
        data[k] = even[k] + w * odd[k];
        data[k + N/2] = even[k] - w * odd[k];
    }
}

void FFTProcessor::ifft(std::vector<std::complex<double>>& data) {
    for (auto& d : data) d = std::conj(d);
    fft(data);
    for (auto& d : data) d = std::conj(d) / static_cast<double>(data.size());
}

std::vector<double> FFTProcessor::magnitude(const std::vector<std::complex<double>>& data) {
    std::vector<double> mag(data.size());
    for (size_t i = 0; i < data.size(); ++i) mag[i] = std::abs(data[i]);
    return mag;
}

std::vector<double> FFTProcessor::magnitudeDB(const std::vector<std::complex<double>>& data) {
    auto mag = magnitude(data);
    for (auto& v : mag) v = 20.0 * std::log10(v + 1e-12);
    return mag;
}

std::vector<double> FFTProcessor::hammingWindow(int size) {
    std::vector<double> w(size);
    for (int i = 0; i < size; ++i)
        w[i] = 0.54 - 0.46 * std::cos(2.0 * M_PI * i / (size - 1));
    return w;
}

std::vector<double> FFTProcessor::hanningWindow(int size) {
    std::vector<double> w(size);
    for (int i = 0; i < size; ++i)
        w[i] = 0.5 * (1.0 - std::cos(2.0 * M_PI * i / (size - 1)));
    return w;
}

void FFTProcessor::applyWindow(std::vector<std::complex<double>>& data, const std::string& type) {
    auto win = (type == "hamming") ? hammingWindow(data.size()) : hanningWindow(data.size());
    for (size_t i = 0; i < data.size(); ++i) data[i] *= win[i];
}
