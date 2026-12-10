#ifndef ENSISA_CPP_POKEMONTRADE_TIMESERIESGENERATOR_H
#define ENSISA_CPP_POKEMONTRADE_TIMESERIESGENERATOR_H
#include <vector>


class TimeSeriesGenerator {
public:
    TimeSeriesGenerator();

    explicit TimeSeriesGenerator(int seed);

    virtual ~TimeSeriesGenerator();

    virtual std::vector<double> generateTimeSeries(int size);

    virtual void printTimeSeries(const std::vector<double>&);
protected:
    int seed;

};


#endif
