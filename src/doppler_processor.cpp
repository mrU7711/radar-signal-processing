#include "doppler_processor.h"
#include "fft_processor.h"
#include <cmath>

DopplerProcessor::DopplerProcessor(double carrierFreq, double chirpDuration)
    : carrierFreq_(carrierFreq), chirpDuration_(chirpDuration) {}

std::vector<std::vector<double>> DopplerProcessor::processRangeDoppler(
    std::vector<std::vector<std::complex<double>>>& frame) {
    int numChirps = frame.size();
    int numSamples = frame[0].size();
    for (auto& chirp : frame) {
        FFTProcessor::applyWindow(chirp, "hamming");
        FFTProcessor::fft(chirp);
    }
    std::vector<std::vector<double>> rdMap(numSamples, std::vector<double>(numChirps));
    for (int r = 0; r < numSamples; ++r) {
        std::vector<std::complex<double>> doppler(numChirps);
        for (int c = 0; c < numChirps; ++c) doppler[c] = frame[c][r];
        FFTProcessor::fft(doppler);
        for (int c = 0; c < numChirps; ++c)
            rdMap[r][c] = 20.0 * std::log10(std::abs(doppler[c]) + 1e-12);
    }
    return rdMap;
}

double DopplerProcessor::velocityFromBin(int bin, int numChirps) {
    double c = 3e8;
    double lambda = c / carrierFreq_;
    double dopplerRes = 1.0 / (numChirps * chirpDuration_);
    int shiftedBin = (bin > numChirps / 2) ? bin - numChirps : bin;
    return shiftedBin * dopplerRes * lambda / 2.0;
}
