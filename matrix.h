#pragma once

#include <vector>

using Matrix = std::vector<std::vector<int>>;

Matrix createMatrix(int rows, int cols);
void fillRandom(Matrix& matrix, int minVal = 1, int maxVal = 100);
long long sequentialSum(const Matrix& matrix);
void printMatrix(const Matrix& matrix, int maxRows = 10, int maxCols = 10);
