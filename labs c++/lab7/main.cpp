#include <iostream>
#include <cstdlib>
#include <ctime>
#include "mprinter.hpp"

double** allocateMatrix(std::size_t N, std::size_t M) {
    double** A = new double*[N];
    for (std::size_t i = 0; i < N; ++i)
        A[i] = new double[M];
    return A;
}

void freeMatrix(double** A, std::size_t N) {
    for (std::size_t i = 0; i < N; ++i)
        delete[] A[i];
    delete[] A;
}

void fillMatrixA(double** A, std::size_t N, std::size_t M) {
    const double x = 1.0;

    double factorial[50];
    factorial[0] = 1.0;
    for (std::size_t j = 1; j < M; ++j)
        factorial[j] = factorial[j - 1] * j;

    for (std::size_t i = 0; i < N; ++i) {
        for (std::size_t j = 0; j < M; ++j) {
            if (i == j) {
                A[i][j] = 1.0;
            } else if (j > i) {
                A[i][j] = pow(x, i + 1) / pow(factorial[j], i + 1);
            } else {
                A[i][j] = pow(-x, i + 1) / pow(factorial[j], i + 1);
            }
        }
    }
}

void fillMatrixB(double B[10][10]) {
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j)
            B[i][j] = i * 10 + j;
}

double** getRowPointers(double B[10][10]) {
    double** ptrs = new double*[10];
    for (int i = 0; i < 10; ++i)
        ptrs[i] = B[i];
    return ptrs;
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::size_t N = 8 + std::rand() % 8;
    std::size_t M = 8 + std::rand() % 8;
    int precision = 3 + std::rand() % 6;

    std::cout << "N = " << N
              << ", M = " << M
              << ", precision = " << precision << "\n\n";

    double** A = allocateMatrix(N, M);
    fillMatrixA(A, N, M);

    std::cout << "Matrix A (scientific):\n";
    printMatrix(A, N, M, SCIENTIFIC, precision);

    double B[10][10];
    fillMatrixB(B);

    double** Bptr = getRowPointers(B);

    std::cout << "\nMatrix B:\n";
    printMatrix(Bptr, 10, 10, FIXED, precision);

    std::cout << "\nPointer expressions:\n";
    std::cout << "B = " << B
              << ", B[0] = " << B[0]
              << ", B[2] = " << B[2] << '\n';

    std::cout << "B[0][0] = " << B[0][0]
              << ", **B = " << **B
              << ", *B[0] = " << *B[0] << '\n';

    std::cout << "*(*(B+1)) = " << *(*(B+1))
              << ", *B[1] = " << *B[1] << '\n';

    std::cout << "*(B[0]+1) = " << *(B[0]+1)
              << ", *(*B+1) = " << *(*B+1) << '\n';

// ВНИМАНИЕ:
// Следующие выражения приведены согласно заданию лабораторной работы
// и используются для демонстрации адресной арифметики.
// Обращение B[0][20] формально выходит за пределы строки массива B[0][10],
// однако фактически эквивалентно обращению B[2][0], так как двумерный
// массив хранится в непрерывной области памяти.
// В реальных программах подобные обращения недопустимы и приводят
// к неопределённому поведению.

    std::cout << "B[0][20] = " << B[0][20]
              << ", *(B[0]+20) = " << *(B[0]+20)
              << ", *B[2] = " << *B[2] << '\n';

    freeMatrix(A, N);
    delete[] Bptr;

    return 0;
}
