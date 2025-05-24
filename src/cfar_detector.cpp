#include "cfar_detector.h"
#include <algorithm>
#include <numeric>

CFARDetector::CFARDetector(int guardCells, int trainingCells, double thresholdFactor)
    : guardCells_(guardCells), trainingCells_(trainingCells),
      thresholdFactor_(thresholdFactor) {}

std::vector<Detection> CFARDetector::detect(const std::vector<double>& spectrum) {
    std::vector<Detection> detections;
    int N = spectrum.size();
    int margin = guardCells_ + trainingCells_;

    for (int i = margin; i < N - margin; ++i) {
        double sum = 0.0;
        int count = 0;
        for (int j = i - margin; j < i - guardCells_; ++j) {
            sum += spectrum[j]; count++;
        }
        for (int j = i + guardCells_ + 1; j <= i + margin; ++j) {
            sum += spectrum[j]; count++;
        }
        double noiseLevel = (count > 0) ? sum / count : 0.0;
        double threshold = noiseLevel * thresholdFactor_;

        if (spectrum[i] > threshold) {
            detections.push_back({i, spectrum[i], threshold});
        }
    }
    return detections;
}
