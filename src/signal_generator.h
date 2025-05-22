#ifndef SIGNAL_GENERATOR_H
#define SIGNAL_GENERATOR_H
#include <vector>
#include <complex>

struct RadarTarget {
    double range;
    double velocity;
    double rcs;
};

class SignalGenerator {
public:
    SignalGenerator(double carrierFreq, double bandwidth, double chirpDuration,
                    double sampleRate, int numSamples);
    std::vector<std::complex<double>> generateChirp(const std::vector<RadarTarget>& targets);
    std::vector<std::vector<std::complex<double>>> generateFrame(
        const std::vector<RadarTarget>& targets, int numChirps);

private:
    double carrierFreq_, bandwidth_, chirpDuration_, sampleRate_;
    int numSamples_;
    double addNoise(double snr = 20.0);
};
#endif
