#include "matrix_add.h"

#include <fstream>
#include <mutex>
#include <condition_variable>
#include <stdexcept>

#include <boost/thread.hpp>

Matrix parallelMatrixAdd(const Matrix& A, const Matrix& B, int numThreads) {
    int rows = static_cast<int>(A.size());
    if (rows == 0) return {};
    int cols = static_cast<int>(A[0].size());

    if (B.size() != static_cast<size_t>(rows) || B[0].size() != static_cast<size_t>(cols)) {
        throw std::invalid_argument("Matrix dimensions do not match");
    }

    Matrix C = createMatrix(rows, cols);

    int finishedCount = 0;
    std::mutex mtx;
    std::condition_variable cv;

    auto worker = [&](int startRow, int endRow) {
        for (int i = startRow; i < endRow; ++i) {
            for (int j = 0; j < cols; ++j) {
                C[i][j] = A[i][j] + B[i][j];
            }
        }
        {
            std::lock_guard<std::mutex> lock(mtx);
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
    return C;
}

void saveMatrixToFile(const Matrix& matrix, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    for (const auto& row : matrix) {
        for (size_t j = 0; j < row.size(); ++j) {
            file << row[j];
            if (j + 1 < row.size()) file << " ";
        }
        file << "\n";
    }
}
