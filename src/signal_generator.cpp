#include "signal_generator.h"
#include <cmath>
#include <random>

static std::mt19937 rng(42);

SignalGenerator::SignalGenerator(double carrierFreq, double bandwidth,
    double chirpDuration, double sampleRate, int numSamples)
    : carrierFreq_(carrierFreq), bandwidth_(bandwidth),
      chirpDuration_(chirpDuration), sampleRate_(sampleRate),
      numSamples_(numSamples) {}

double SignalGenerator::addNoise(double snr) {
    std::normal_distribution<double> dist(0.0, std::pow(10, -snr/20.0));
    return dist(rng);
}

std::vector<std::complex<double>> SignalGenerator::generateChirp(
    const std::vector<RadarTarget>& targets) {
    std::vector<std::complex<double>> signal(numSamples_, {0.0, 0.0});
    double dt = 1.0 / sampleRate_;
    double slope = bandwidth_ / chirpDuration_;
    double c = 3e8;

    for (const auto& target : targets) {
        double delay = 2.0 * target.range / c;
        double amplitude = std::sqrt(target.rcs);
        for (int n = 0; n < numSamples_; ++n) {
            double t = n * dt;
            double phase = 2.0 * M_PI * (slope * delay * t - slope * delay * delay / 2.0);
            signal[n] += amplitude * std::complex<double>(std::cos(phase), std::sin(phase));
        }
    }
    for (int n = 0; n < numSamples_; ++n) {
        signal[n] += std::complex<double>(addNoise(), addNoise());
    }
    return signal;
}

std::vector<std::vector<std::complex<double>>> SignalGenerator::generateFrame(
    const std::vector<RadarTarget>& targets, int numChirps) {
    std::vector<std::vector<std::complex<double>>> frame;
    double c = 3e8;
    for (int chirp = 0; chirp < numChirps; ++chirp) {
        std::vector<RadarTarget> shifted = targets;
        for (auto& t : shifted) {
            double dopplerPhase = 2.0 * carrierFreq_ * t.velocity * chirp * chirpDuration_ / c;
            t.range += t.velocity * chirp * chirpDuration_;
        }
        frame.push_back(generateChirp(shifted));
    }
    return frame;
}
