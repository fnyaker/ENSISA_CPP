#ifndef ENSISA_CPP_POKEMONTRADE_GAUSSIANGENERATOR_H
#define ENSISA_CPP_POKEMONTRADE_GAUSSIANGENERATOR_H

#include <vector>

#include "TimeSeriesGenerator.h"


class gau : public TimeSeriesGenerator {
public:
    gau();

    explicit gau(int seed);

    gau(double mean, double stddev, int seed = 42);

    ~gau() override;

    std::vector<double> generateTimeSeries(int size) override;

    double getMean() const;

    double getStdDev() const;

private:
    double mean;
    double stddev;
};


#endif
