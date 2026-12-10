#include "headers/gau.h"

#include <cmath>
#include <cstdlib>

namespace {
    constexpr double PI = 3.14159265358979323846;
}


gau::gau()
    : TimeSeriesGenerator(), mean(0.0), stddev(1.0) {
    srand(static_cast<unsigned int>(seed));
}

gau::gau(int seed)
    : TimeSeriesGenerator(seed), mean(0.0), stddev(1.0) {
    srand(static_cast<unsigned int>(seed));
}

gau::gau(double mean, double stddev, int seed)
    : TimeSeriesGenerator(seed), mean(mean), stddev(stddev) {
    srand(static_cast<unsigned int>(seed));
}

gau::~gau() = default;

std::vector<double> gau::generateTimeSeries(int size) {
    std::vector<double> series;
    if (size <= 0) {
        return series;
    }
    series.reserve(static_cast<std::size_t>(size));

    for (int i = 0; i < size; ++i) {
        const double u1 = (rand() + 1.0) / (RAND_MAX + 1.0);
        const double u2 = (rand() + 1.0) / (RAND_MAX + 1.0);

        const double radius = std::sqrt(-2.0 * std::log(u1));
        const double theta = 2.0 * PI * u2;

        series.push_back(mean + stddev * radius * std::cos(theta));
    }

    return series;
}

double gau::getMean() const {
    return mean;
}

double gau::getStdDev() const {
    return stddev;
}
