#include "mprinter.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

void printMatrix(
    double** matrix,
    std::size_t rows,
    std::size_t cols,
    PrintFormat format,
    int precision
) {
    std::ostringstream oss;
    oss << std::setprecision(precision);
    if (format == FIXED)
        oss << std::fixed;
    else
        oss << std::scientific;

    oss << matrix[0][0];
    std::size_t colWidth = oss.str().length() + 2;
    oss.str("");
    oss.clear();

    std::size_t colsPerBlock = MAX_LINE_WIDTH / colWidth;
    if (colsPerBlock == 0) colsPerBlock = 1;

    for (std::size_t start = 0; start < cols; start += colsPerBlock) {
        std::size_t end = std::min(start + colsPerBlock, cols);

        for (std::size_t i = 0; i < rows; ++i) {
            for (std::size_t j = start; j < end; ++j) {
                std::cout << std::setw(colWidth);
                if (format == FIXED)
                    std::cout << std::fixed;
                else
                    std::cout << std::scientific;

                std::cout << std::setprecision(precision)
                          << matrix[i][j];
            }
            std::cout << '\n';
        }
        std::cout << std::string(MAX_LINE_WIDTH, '-') << '\n';
    }
}
