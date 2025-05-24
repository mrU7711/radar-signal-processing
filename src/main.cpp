#include <iostream>
#include <iomanip>
#include "signal_generator.h"
#include "fft_processor.h"
#include "cfar_detector.h"
#include "doppler_processor.h"
#include "utils.h"

int main(int argc, char* argv[]) {
    std::string configFile = "config/radar_config.txt";
    if (argc > 2 && std::string(argv[1]) == "--config") configFile = argv[2];
    auto cfg = loadConfig(configFile);

    double fc = cfg["carrier_frequency"];
    double bw = cfg["bandwidth"];
    double Tc = cfg["chirp_duration"];
    double fs = cfg["sample_rate"];
    int Ns = static_cast<int>(cfg["num_samples"]);
    int Nc = static_cast<int>(cfg["num_chirps"]);
    int guard = static_cast<int>(cfg["cfar_guard_cells"]);
    int train = static_cast<int>(cfg["cfar_training_cells"]);
    double cfarThr = cfg["cfar_threshold_factor"];

    std::cout << "Radar Signal Processing" << std::endl;
    std::cout << "Carrier: " << fc/1e9 << " GHz, BW: " << bw/1e6 << " MHz" << std::endl;

    std::vector<RadarTarget> targets = {{50.0, 10.0, 1.0}, {120.0, -5.0, 0.5}, {80.0, 25.0, 2.0}};

    SignalGenerator gen(fc, bw, Tc, fs, Ns);
    auto frame = gen.generateFrame(targets, Nc);
    std::cout << "Generated " << Nc << " chirps with " << Ns << " samples each." << std::endl;

    auto rangeLine = frame[0];
    FFTProcessor::applyWindow(rangeLine, "hamming");
    FFTProcessor::fft(rangeLine);
    auto mag = FFTProcessor::magnitude(rangeLine);

    CFARDetector cfar(guard, train, cfarThr);
    auto detections = cfar.detect(mag);
    std::cout << "CFAR detections: " << detections.size() << std::endl;
    for (const auto& d : detections) {
        double range = d.index * 3e8 / (2.0 * bw) * (fs / Ns);
        std::cout << "  Bin " << d.index << " range ~" << std::fixed << std::setprecision(1) << range << " m" << std::endl;
    }

    DopplerProcessor doppler(fc, Tc);
    auto rdMap = doppler.processRangeDoppler(frame);
    std::cout << "Range-Doppler map: " << rdMap.size() << "x" << rdMap[0].size() << std::endl;

    return 0;
}
