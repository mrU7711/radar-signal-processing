#include <iostream>
#include <cassert>
#include <vector>
#include "../src/cfar_detector.h"

void testNoDetections() {
    std::vector<double> flat(100, 1.0);
    CFARDetector cfar(2, 8, 5.0);
    auto dets = cfar.detect(flat);
    assert(dets.empty());
    std::cout << "[PASS] testNoDetections" << std::endl;
}

void testSinglePeak() {
    std::vector<double> signal(128, 1.0);
    signal[64] = 100.0;
    CFARDetector cfar(2, 8, 3.0);
    auto dets = cfar.detect(signal);
    assert(!dets.empty());
    bool found = false;
    for (auto& d : dets) if (d.index == 64) found = true;
    assert(found);
    std::cout << "[PASS] testSinglePeak" << std::endl;
}

void testMultiplePeaks() {
    std::vector<double> signal(256, 1.0);
    signal[50] = 80.0;
    signal[150] = 60.0;
    CFARDetector cfar(2, 8, 3.0);
    auto dets = cfar.detect(signal);
    assert(dets.size() >= 2);
    std::cout << "[PASS] testMultiplePeaks" << std::endl;
}

int main() {
    std::cout << "Running CFAR Tests..." << std::endl;
    testNoDetections();
    testSinglePeak();
    testMultiplePeaks();
    std::cout << "All CFAR tests passed!" << std::endl;
    return 0;
}
