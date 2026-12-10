#ifndef ENSISA_CPP_TIMESERIES_KNN_H
#define ENSISA_CPP_TIMESERIES_KNN_H

#include <string>
#include <vector>

#include "tsdata.h"


double euclidean_distance(const std::vector<double> &x, const std::vector<double> &y);

double dtw(const std::vector<double> &x, const std::vector<double> &y);

class knn {
public:
    knn(int k, const std::string &similarity_measure);

    ~knn();

    double evaluate(const tsdata &train, const tsdata &test, const std::vector<int> &ground_truth) const;

    int predict(const tsdata &train, const std::vector<double> &series) const;

private:
    int k;
    std::string similarity_measure;

    double distance(const std::vector<double> &x, const std::vector<double> &y) const;
};


#endif
