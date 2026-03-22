#pragma once

#include "matrix.h"

#include <string>

Matrix parallelMatrixAdd(const Matrix& A, const Matrix& B, int numThreads);

void saveMatrixToFile(const Matrix& matrix, const std::string& filename);
