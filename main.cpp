#include <chrono>
#include <iostream>
#include <string>

#include "async_sum.h"
#include "matrix.h"
#include "matrix_add.h"
#include "matrix_sum.h"

static const int MATRIX_ROWS    = 1000;
static const int MATRIX_COLS    = 1000;
static const int NUM_THREADS    = 4;
static const int BLOCK_SIZE     = 250;
static const std::string OUTPUT_FILE = "result_matrix.txt";

template<typename Func>
static long long measureTime(const std::string& label, Func&& func, long long& result) {
    auto start = std::chrono::high_resolution_clock::now();
    result = func();
    auto end = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "[" << label << "] Sum = " << result << " | Time = " << ms << " ms\n";
    return ms;
}

int main() {
    std::cout << "=== Multithreaded Matrix Sum ===\n";
    std::cout << "Matrix size : " << MATRIX_ROWS << " x " << MATRIX_COLS << "\n";
    std::cout << "Threads     : " << NUM_THREADS << "\n";
    std::cout << "Block size  : " << BLOCK_SIZE << " x " << BLOCK_SIZE << "\n\n";

    Matrix A = createMatrix(MATRIX_ROWS, MATRIX_COLS);
    fillRandom(A);

    std::cout << "--- Part 1: Sum of one matrix ---\n";

    long long ref = 0;
    measureTime("Sequential       ", [&]() { return sequentialSum(A); }, ref);

    long long rowSum = 0;
    measureTime("Parallel by rows ", [&]() { return parallelSumByRows(A, NUM_THREADS); }, rowSum);

    long long blockSum = 0;
    auto blockResult = [&]() -> long long {
        BlockStats bs = parallelSumByBlocks(A, BLOCK_SIZE, NUM_THREADS);
        std::cout << "  [Block stats] Total blocks: " << bs.totalBlocks
                  << " | Processed: " << bs.processedBlocks << "\n";
        return bs.totalSum;
    };
    measureTime("Parallel by block", blockResult, blockSum);

    long long asyncSum = 0;
    measureTime("Async (future)   ", [&]() { return asyncParallelSum(A, NUM_THREADS); }, asyncSum);

    std::cout << "\n--- Verification ---\n";
    std::cout << "Reference sum  : " << ref      << "\n";
    std::cout << "Row-parallel   : " << rowSum   << (rowSum   == ref ? " OK" : " MISMATCH") << "\n";
    std::cout << "Block-parallel : " << blockSum << (blockSum == ref ? " OK" : " MISMATCH") << "\n";
    std::cout << "Async-parallel : " << asyncSum << (asyncSum == ref ? " OK" : " MISMATCH") << "\n";

    std::cout << "\n--- Part 2: Matrix addition A + B -> C ---\n";

    Matrix B = createMatrix(MATRIX_ROWS, MATRIX_COLS);
    fillRandom(B);

    auto addStart = std::chrono::high_resolution_clock::now();
    Matrix C = parallelMatrixAdd(A, B, NUM_THREADS);
    auto addEnd = std::chrono::high_resolution_clock::now();
    auto addMs = std::chrono::duration_cast<std::chrono::milliseconds>(addEnd - addStart).count();

    long long sumC = sequentialSum(C);
    long long sumA = sequentialSum(A);
    long long sumB = sequentialSum(B);

    std::cout << "Sum(A)   = " << sumA << "\n";
    std::cout << "Sum(B)   = " << sumB << "\n";
    std::cout << "Sum(A+B) = " << (sumA + sumB) << "\n";
    std::cout << "Sum(C)   = " << sumC << (sumC == sumA + sumB ? " OK" : " MISMATCH") << "\n";
    std::cout << "Addition time = " << addMs << " ms\n";

    std::cout << "\nSaving result matrix C to \"" << OUTPUT_FILE << "\"...\n";
    saveMatrixToFile(C, OUTPUT_FILE);
    std::cout << "Done.\n";

    return 0;
}
