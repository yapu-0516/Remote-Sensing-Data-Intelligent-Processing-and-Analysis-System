#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <limits>
#include <map>
#include <cmath>
#include <random>
#include <stdexcept>
#include <algorithm>

namespace RemoteSensingAlgorithms {

    inline double calculateNDVI(double red, double nir)
    {
        double denominator = nir + red;
        if (std::fabs(denominator) < 1e-10)
        {
            return 0.0;
        }
        double ndvi = (nir - red) / denominator;
        return ndvi;
    }

    inline double calculateNDWI(double green, double nir)
    {
        double denominator = green + nir;
        if (denominator == 0.0)
        {
            return 0.0;
        }
        double ndwi = (green - nir) / denominator;
        return ndwi;
    }

    inline double calculateSAVI(double red, double nir, double L = 0.5)
    {
        double denominator = nir + red + L;
        if (std::fabs(denominator) < 1e-10)
        {
            return 0.0;
        }
        return (nir - red) * (1.0 + L) / denominator;
    }

    inline double calculateEVI(double blue, double red, double nir)
    {
        double denominator = nir + 6.0 * red - 7.5 * blue + 1.0;
        if (std::fabs(denominator) < 1e-10)
        {
            return 0.0;
        }
        return 2.5 * (nir - red) / denominator;
    }

    inline double calculateMNDWI(double green, double swir)
    {
        double denominator = green + swir;
        if (std::fabs(denominator) < 1e-10)
        {
            return 0.0;
        }
        double mndwi = (green - swir) / denominator;
        return mndwi;
    }

    inline double calculateAWEI(double blue, double green, double nir, double swir1, double swir2)
    {
        return blue + 2.5 * green - 1.5 * (nir + swir1) - 0.25 * swir2;
    }

    template<typename T>
    std::vector<int> kMeansClustering(const std::vector<T>& data, int k, int maxIter = 100)
    {
        if (data.empty() || k <= 0 || k > (int)data.size()) {
            throw std::invalid_argument("Invalid k");
        }

        int n = (int)data.size();
        std::vector<int> labels(n, 0);
        std::vector<T> centroids(k);

        std::vector<int> indices(n);
        for (int i = 0; i < n; i++) {
            indices[i] = i;
        }

        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(indices.begin(), indices.end(), g);

        for (int i = 0; i < k; i++) {
            centroids[i] = data[indices[i]];
        }

        bool changed = true;
        int iter = 0;

        while (changed && iter < maxIter) {
            changed = false;

            for (int i = 0; i < n; i++) {
                int bestCluster = 0;
                double minDist = std::numeric_limits<double>::max();

                for (int j = 0; j < k; j++) {
                    double dist = std::abs(data[i] - centroids[j]);
                    if (dist < minDist) {
                        minDist = dist;
                        bestCluster = j;
                    }
                }

                if (labels[i] != bestCluster) {
                    labels[i] = bestCluster;
                    changed = true;
                }
            }

            std::vector<T> sums(k, 0);
            std::vector<int> counts(k, 0);

            for (int i = 0; i < n; i++) {
                sums[labels[i]] += data[i];
                counts[labels[i]]++;
            }

            for (int j = 0; j < k; j++) {
                if (counts[j] > 0) {
                    centroids[j] = sums[j] / (T)counts[j];
                }
            }

            iter++;
        }

        return labels;
    }

    template<typename T>
    std::vector<std::vector<T>> convolve(
        const std::vector<std::vector<T>>& image,
        const std::vector<std::vector<double>>& kernel)
    {
        int rows = (int)image.size();
        int cols = (int)image[0].size();
        int kRows = (int)kernel.size();
        int kCols = (int)kernel[0].size();
        int padRows = kRows / 2;
        int padCols = kCols / 2;

        std::vector<std::vector<T>> result(rows, std::vector<T>(cols, 0));

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                double sum = 0.0;
                for (int ki = 0; ki < kRows; ki++) {
                    for (int kj = 0; kj < kCols; kj++) {
                        int imgRow = i + ki - padRows;
                        int imgCol = j + kj - padCols;
                        if (imgRow >= 0 && imgRow < rows && imgCol >= 0 && imgCol < cols) {
                            sum += (double)image[imgRow][imgCol] * kernel[ki][kj];
                        }
                    }
                }
                result[i][j] = (T)sum;
            }
        }

        return result;
    }

    template<typename T>
    double calculateEntropy(const std::vector<T>& data)
    {
        if (data.empty())
            return 0.0;

        std::map<T, int> frequency;
        for (const auto& val : data) {
            frequency[val]++;
        }

        double entropy = 0.0;
        double n = (double)data.size();

        for (const auto& pair : frequency) {
            double probability = pair.second / n;
            if (probability > 0) {
                entropy -= probability * std::log2(probability);
            }
        }

        return entropy;
    }

    template<typename T>
    std::vector<double> calculateHistogram(const std::vector<T>& data, int bins)
    {
        if (data.empty() || bins <= 0) {
            return std::vector<double>();
        }

        T minVal = *std::min_element(data.begin(), data.end());
        T maxVal = *std::max_element(data.begin(), data.end());

        if (maxVal == minVal) {
            return std::vector<double>(bins, 0.0);
        }

        double binWidth = (double)(maxVal - minVal) / bins;
        std::vector<double> histogram(bins, 0.0);

        for (const auto& val : data) {
            int binIdx = (int)((val - minVal) / binWidth);
            if (binIdx >= bins)
                binIdx = bins - 1;
            histogram[binIdx] += 1.0;
        }

        double n = (double)data.size();
        for (auto& count : histogram) {
            count /= n;
        }

        return histogram;
    }

}

#endif