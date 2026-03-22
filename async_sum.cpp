#include "async_sum.h"

#include <future>
#include <vector>

static long long sumChunk(const Matrix& matrix, int startRow, int endRow) {
    long long localSum = 0;
    for (int i = startRow; i < endRow; ++i) {
        for (int val : matrix[i]) {
            localSum += val;
        }
    }
    return localSum;
}

long long asyncParallelSum(const Matrix& matrix, int numThreads) {
    int rows = static_cast<int>(matrix.size());
    if (rows == 0) return 0;

    int chunkSize = rows / numThreads;
    std::vector<std::future<long long>> futures;

    for (int i = 0; i < numThreads; ++i) {
        int start = i * chunkSize;
        int end = (i == numThreads - 1) ? rows : start + chunkSize;
        futures.push_back(
            std::async(std::launch::async, sumChunk, std::cref(matrix), start, end)
        );
    }

    long long totalSum = 0;
    for (auto& f : futures) {
        totalSum += f.get();
    }
    return totalSum;
}
