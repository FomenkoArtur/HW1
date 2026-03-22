#include "matrix_sum.h"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <utility>
#include <algorithm>

#include <boost/thread.hpp>

long long parallelSumByRows(const Matrix& matrix, int numThreads) {
    int rows = static_cast<int>(matrix.size());
    if (rows == 0) return 0;

    long long globalSum = 0;
    int finishedCount = 0;
    std::mutex mtx;
    std::condition_variable cv;

    auto worker = [&](int startRow, int endRow) {
        long long localSum = 0;
        for (int i = startRow; i < endRow; ++i) {
            for (int val : matrix[i]) {
                localSum += val;
            }
        }
        {
            std::lock_guard<std::mutex> lock(mtx);
            globalSum += localSum;
            ++finishedCount;
        }
        cv.notify_one();
    };

    int chunkSize = rows / numThreads;
    boost::thread_group tg;

    for (int i = 0; i < numThreads; ++i) {
        int start = i * chunkSize;
        int end = (i == numThreads - 1) ? rows : start + chunkSize;
        tg.create_thread([=, &worker]() { worker(start, end); });
    }

    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&]() { return finishedCount == numThreads; });
    }

    tg.join_all();
    return globalSum;
}

BlockStats parallelSumByBlocks(const Matrix& matrix, int blockSize, int numThreads) {
    int rows = static_cast<int>(matrix.size());
    int cols = rows > 0 ? static_cast<int>(matrix[0].size()) : 0;

    std::vector<std::pair<int, int>> blocks;
    for (int r = 0; r < rows; r += blockSize) {
        for (int c = 0; c < cols; c += blockSize) {
            blocks.emplace_back(r, c);
        }
    }

    std::atomic<int> blockIdx{0};
    std::atomic<long long> globalSum{0};
    std::atomic<int> processedBlocks{0};

    auto worker = [&]() {
        while (true) {
            int idx = blockIdx.fetch_add(1);
            if (idx >= static_cast<int>(blocks.size())) break;

            int startR = blocks[idx].first;
            int startC = blocks[idx].second;
            int endR = std::min(startR + blockSize, rows);
            int endC = std::min(startC + blockSize, cols);

            long long localSum = 0;
            for (int r = startR; r < endR; ++r) {
                for (int c = startC; c < endC; ++c) {
                    localSum += matrix[r][c];
                }
            }

            globalSum.fetch_add(localSum);
            processedBlocks.fetch_add(1);
        }
    };

    boost::thread_group tg;
    for (int i = 0; i < numThreads; ++i) {
        tg.create_thread(worker);
    }
    tg.join_all();

    return {globalSum.load(), static_cast<int>(blocks.size()), processedBlocks.load()};
}
