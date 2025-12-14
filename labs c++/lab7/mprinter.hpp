#ifndef MPRINTER_H
#define MPRINTER_H

#include <cstddef>

const std::size_t MAX_LINE_WIDTH = 80;

enum PrintFormat {
    FIXED,
    SCIENTIFIC
};

void printMatrix(
    double** matrix,
    std::size_t rows,
    std::size_t cols,
    PrintFormat format,
    int precision
);

#endif
