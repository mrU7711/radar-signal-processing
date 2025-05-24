#ifndef CFAR_DETECTOR_H
#define CFAR_DETECTOR_H
#include <vector>

struct Detection {
    int index;
    double magnitude;
    double threshold;
};

class CFARDetector {
public:
    CFARDetector(int guardCells, int trainingCells, double thresholdFactor);
    std::vector<Detection> detect(const std::vector<double>& magnitudeSpectrum);
private:
    int guardCells_, trainingCells_;
    double thresholdFactor_;
};
#endif
