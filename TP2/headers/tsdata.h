#ifndef ENSISA_CPP_TIMESERIES_TIMESERIESDATASET_H
#define ENSISA_CPP_TIMESERIES_TIMESERIESDATASET_H

#include <vector>


class tsdata {
public:
    tsdata(bool znormalize = false, bool isTrain = false);

    ~tsdata();

    void addTimeSeries(const std::vector<double> &series);

    void addTimeSeries(const std::vector<double> &series, int label);

    [[nodiscard]] const std::vector<std::vector<double> > &getData() const;

    [[nodiscard]] const std::vector<int> &getLabels() const;

    [[nodiscard]] int getMaxLength() const;

private:
    bool znormalize;
    bool isTrain;
    std::vector<std::vector<double> > data;
    std::vector<int> labels;
    int maxLength;

    static std::vector<double> zNormalize(const std::vector<double> &series);
};


#endif
