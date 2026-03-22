#include "matrix.h"

#include <iostream>
#include <random>

Matrix createMatrix(int rows, int cols) {
    return Matrix(rows, std::vector<int>(cols, 0));
}

void fillRandom(Matrix& matrix, int minVal, int maxVal) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(minVal, maxVal);

    for (auto& row : matrix) {
        for (auto& el : row) {
            el = dist(rng);
        }
    }
}

long long sequentialSum(const Matrix& matrix) {
    long long total = 0;
    for (const auto& row : matrix) {
        for (int val : row) {
            total += val;
        }
    }
    return total;
}

void printMatrix(const Matrix& matrix, int maxRows, int maxCols) {
    int rows = static_cast<int>(matrix.size());
    int cols = rows > 0 ? static_cast<int>(matrix[0].size()) : 0;

    int showRows = std::min(rows, maxRows);
    int showCols = std::min(cols, maxCols);

    for (int i = 0; i < showRows; ++i) {
        for (int j = 0; j < showCols; ++j) {
            std::cout << matrix[i][j];
            if (j < showCols - 1) std::cout << "\t";
        }
        if (showCols < cols) std::cout << " ...";
        std::cout << "\n";
    }
    if (showRows < rows) std::cout << "...\n";
}
