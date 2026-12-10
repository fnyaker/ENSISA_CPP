#include "headers/knn.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>


double euclidean_distance(const std::vector<double> &x, const std::vector<double> &y) {
    const std::size_t length = std::min(x.size(), y.size());

    double sum = 0.0;
    for (std::size_t i = 0; i < length; ++i) {
        const double diff = x[i] - y[i];
        sum += diff * diff;
    }

    return std::sqrt(sum);
}

double dtw(const std::vector<double> &x, const std::vector<double> &y) {
    const std::size_t n = x.size();
    const std::size_t m = y.size();

    const double infinity = std::numeric_limits<double>::infinity();

    std::vector<std::vector<double> > D(n + 1, std::vector<double>(m + 1, infinity));
    D[0][0] = 0.0;

    for (std::size_t i = 1; i <= n; ++i) {
        for (std::size_t j = 1; j <= m; ++j) {
            const double diff = x[i - 1] - y[j - 1];
            const double d = diff * diff;
            const double best = std::min({D[i][j - 1], D[i - 1][j], D[i - 1][j - 1]});
            D[i][j] = d + best;
        }
    }

    return std::sqrt(D[n][m]);
}

knn::knn(int k, const std::string &similarity_measure)
    : k(k), similarity_measure(similarity_measure) {
    if (k < 1) {
        throw std::invalid_argument("knn: k doit etre superieur a 0");
    }
    if (similarity_measure != "dtw" && similarity_measure != "euclidean_distance") {
        throw std::invalid_argument("knn: similarity_measure inconnu : " + similarity_measure);
    }
}

knn::~knn() = default;

double knn::evaluate(const tsdata &train, const tsdata &test, const std::vector<int> &ground_truth) const {
    const std::size_t sampleCount = std::min(test.getData().size(), ground_truth.size());
    if (sampleCount == 0) {
        return 0.0;
    }

    std::size_t correct = 0;
    for (std::size_t i = 0; i < sampleCount; ++i) {
        if (predict(train, test.getData()[i]) == ground_truth[i]) {
            ++correct;
        }
    }

    return static_cast<double>(correct) / static_cast<double>(sampleCount);
}

int knn::predict(const tsdata &train, const std::vector<double> &series) const {
    const std::vector<std::vector<double> > &data = train.getData();
    const std::vector<int> &labels = train.getLabels();

    if (data.empty()) {
        return -1;
    }

    std::vector<std::pair<double, int> > neighbors;
    neighbors.reserve(data.size());
    for (std::size_t i = 0; i < data.size(); ++i) {
        neighbors.emplace_back(distance(data[i], series), labels[i]);
    }

    std::sort(neighbors.begin(), neighbors.end(), [](const auto &a, const auto &b) {
        return a.first < b.first;
    });

    const std::size_t neighborCount = std::min<std::size_t>(neighbors.size(), static_cast<std::size_t>(k));

    int bestLabel = neighbors[0].second;
    std::size_t bestCount = 0;
    for (std::size_t i = 0; i < neighborCount; ++i) {
        std::size_t count = 0;
        for (std::size_t j = 0; j < neighborCount; ++j) {
            if (neighbors[j].second == neighbors[i].second) {
                ++count;
            }
        }
        if (count > bestCount) {
            bestCount = count;
            bestLabel = neighbors[i].second;
        }
    }

    return bestLabel;
}

double knn::distance(const std::vector<double> &x, const std::vector<double> &y) const {
    if (similarity_measure == "dtw") {
        return dtw(x, y);
    }
    return euclidean_distance(x, y);
}
