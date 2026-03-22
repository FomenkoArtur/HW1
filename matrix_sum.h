#pragma once

#include "matrix.h"

struct BlockStats {
    long long totalSum;
    int totalBlocks;
    int processedBlocks;
};

long long parallelSumByRows(const Matrix& matrix, int numThreads);

BlockStats parallelSumByBlocks(const Matrix& matrix, int blockSize, int numThreads);
