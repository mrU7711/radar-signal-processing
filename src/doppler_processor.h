#ifndef DOPPLER_PROCESSOR_H
#define DOPPLER_PROCESSOR_H
#include <vector>
#include <complex>

class DopplerProcessor {
public:
    DopplerProcessor(double carrierFreq, double chirpDuration);
    std::vector<std::vector<double>> processRangeDoppler(
        std::vector<std::vector<std::complex<double>>>& frame);
    double velocityFromBin(int bin, int numChirps);
private:
    double carrierFreq_, chirpDuration_;
};
#endif
