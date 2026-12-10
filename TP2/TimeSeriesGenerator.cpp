#include "headers/TimeSeriesGenerator.h"

#include <cstdio>


TimeSeriesGenerator::TimeSeriesGenerator() : seed(42){};

TimeSeriesGenerator::TimeSeriesGenerator(int seed) : seed(seed) {}

TimeSeriesGenerator::~TimeSeriesGenerator()= default;

std::vector<double> TimeSeriesGenerator::generateTimeSeries(int size) {
    return std::vector<double>(size);
}

void TimeSeriesGenerator::printTimeSeries(const std::vector<double> &) {
    printf("TimeSeriesGenerator::printTimeSeries\n");
}
