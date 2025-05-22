#ifndef FFT_PROCESSOR_H
#define FFT_PROCESSOR_H
#include <vector>
#include <complex>

class FFTProcessor {
public:
    static void fft(std::vector<std::complex<double>>& data);
    static void ifft(std::vector<std::complex<double>>& data);
    static std::vector<double> magnitude(const std::vector<std::complex<double>>& data);
    static std::vector<double> magnitudeDB(const std::vector<std::complex<double>>& data);
    static void applyWindow(std::vector<std::complex<double>>& data, const std::string& type);
    static std::vector<double> hammingWindow(int size);
    static std::vector<double> hanningWindow(int size);
};
#endif
