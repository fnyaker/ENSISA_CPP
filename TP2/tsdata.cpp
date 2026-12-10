#include "headers/tsdata.h"

#include <cmath>


tsdata::tsdata(bool znormalize, bool isTrain)
    : znormalize(znormalize), isTrain(isTrain), data(), labels(), maxLength(0) {}

tsdata::~tsdata() = default;

void tsdata::addTimeSeries(const std::vector<double> &series) {
    data.push_back(znormalize ? zNormalize(series) : series);
    maxLength = std::max(maxLength, static_cast<int>(series.size()));
}

void tsdata::addTimeSeries(const std::vector<double> &series, int label) {
    addTimeSeries(series);
    labels.push_back(label);
}

const std::vector<std::vector<double> > &tsdata::getData() const {
    return data;
}

const std::vector<int> &tsdata::getLabels() const {
    return labels;
}

int tsdata::getMaxLength() const {
    return maxLength;
}

std::vector<double> tsdata::zNormalize(const std::vector<double> &series) {
    if (series.empty()) {
        return {};
    }

    const double length = static_cast<double>(series.size());

    double mean = 0.0;
    for (const double value: series) {
        mean += value;
    }
    mean /= length;

    double variance = 0.0;
    for (const double value: series) {
        const double diff = value - mean;
        variance += diff * diff;
    }
    variance /= length;
    const double stddev = std::sqrt(variance);

    std::vector<double> normalized;
    normalized.reserve(series.size());

    if (stddev == 0.0) {
        normalized.assign(series.size(), 0.0);
        return normalized;
    }

    for (const double value: series) {
        normalized.push_back((value - mean) / stddev);
    }

    return normalized;
}
