#include "utils.h"
#include <fstream>
#include <sstream>
#include <cmath>

std::map<std::string, double> loadConfig(const std::string& filepath) {
    std::map<std::string, double> config;
    std::ifstream file(filepath);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        std::string key; double value;
        if (iss >> key >> value) config[key] = value;
    }
    return config;
}

double linspace(double start, double end, int index, int total) {
    return start + (end - start) * index / (total - 1);
}

int nextPowerOf2(int n) {
    int p = 1;
    while (p < n) p <<= 1;
    return p;
}
