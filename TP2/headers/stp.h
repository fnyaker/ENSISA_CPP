#ifndef ENSISA_CPP_STEPGENERATOR_H
#define ENSISA_CPP_STEPGENERATOR_H
#include "TimeSeriesGenerator.h"


class stp : public TimeSeriesGenerator {
public:
    stp();

    explicit stp(int seed);

    ~stp() override;

    std::vector<double> generateTimeSeries(int size) override;
private:
    int random(int min, int max);
};


#endif
