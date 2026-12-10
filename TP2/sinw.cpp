#include "headers/sinw.h"

#include <cmath>


sinw::sinw()
    : TimeSeriesGenerator(), amplitude(1.0), frequency(1.0), phase(0.0) {}

sinw::sinw(int seed)
    : TimeSeriesGenerator(seed), amplitude(1.0), frequency(1.0), phase(0.0) {}

sinw::sinw(double amplitude, double frequency, double phase, int seed)
    : TimeSeriesGenerator(seed), amplitude(amplitude), frequency(frequency), phase(phase) {}

sinw::~sinw() = default;

std::vector<double> sinw::generateTimeSeries(int size) {
    std::vector<double> series;
    if (size <= 0) {
        return series;
    }
    series.reserve(static_cast<std::size_t>(size));

    for (int i = 0; i < size; ++i) {
        series.push_back(amplitude * std::sin(frequency * static_cast<double>(i) + phase));
    }

    return series;
}
