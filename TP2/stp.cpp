#include "headers/stp.h"

#include <cstdlib>

stp::stp() : TimeSeriesGenerator() {
    srand(static_cast<unsigned int>(seed));
}
stp::stp(int seed) : TimeSeriesGenerator(seed) {
    srand(static_cast<unsigned int>(seed));
}

stp::~stp() {}

int stp::random(int min, int max) {
    return min + rand() % (max - min + 1);
}

std::vector<double> stp::generateTimeSeries(int size) {
    if (size <= 0) {
        return {};
    }
    std::vector<double> output = std::vector<double>(size);
    for (int i=1;i<size;i++) {
        if (random(0,1)) {
            output[i]=random(0,100);
        }
        else {
            output[i] = output[i-1];
        }
    }
    return output;
}
