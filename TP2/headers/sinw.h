#ifndef ENSISA_CPP_TIMESERIES_SINW_H
#define ENSISA_CPP_TIMESERIES_SINW_H

#include "TimeSeriesGenerator.h"


class sinw : public TimeSeriesGenerator {
public:
    sinw();

    explicit sinw(int seed);

    sinw(double amplitude, double frequency, double phase, int seed = 42);

    ~sinw() override;

    std::vector<double> generateTimeSeries(int size) override;

private:
    double amplitude;
    double frequency;
    double phase;
};


#endif
