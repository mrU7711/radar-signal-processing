#ifndef UTILS_H
#define UTILS_H
#include <vector>
#include <string>
#include <map>
std::map<std::string, double> loadConfig(const std::string& filepath);
double linspace(double start, double end, int index, int total);
int nextPowerOf2(int n);
#endif
