#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <stdexcept>

using std::vector;

static const double EPS = 1e-12;

void printMatrix(const vector<vector<double>>& M, const std::string& title = "") {
    if (!title.empty()) std::cout << title << "\n";
    std::cout << std::fixed << std::setprecision(6);
    for (const auto& row : M) {
        for (double x : row) {
            std::cout << std::setw(12) << x << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

vector<vector<double>> multiply(const vector<vector<double>>& A, const vector<vector<double>>& B) {
    int n = (int)A.size();
    int m = (int)A[0].size();
    int p = (int)B[0].size();
    if ((int)B.size() != m) throw std::runtime_error("Несовместимые размеры для умножения матриц.");

    vector<vector<double>> C(n, vector<double>(p, 0.0));
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < m; k++) {
            double aik = A[i][k];
            for (int j = 0; j < p; j++) {
                C[i][j] += aik * B[k][j];
            }
        }
    }
    return C;
}

vector<double> multiplyMatVec(const vector<vector<double>>& A, const vector<double>& b) {
    int n = (int)A.size();
    int m = (int)A[0].size();
    if ((int)b.size() != m) throw std::runtime_error("Несовместимые размеры для умножения матрицы на вектор.");
    vector<double> x(n, 0.0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) x[i] += A[i][j] * b[j];
    }
    return x;
}

bool inverseGaussJordan(const vector<vector<double>>& A,
                        vector<vector<double>>& invA,
                        bool showSteps = true) {
    int n = (int)A.size();
    if (n == 0 || (int)A[0].size() != n) throw std::runtime_error("A должна быть квадратной матрицей.");

    vector<vector<double>> aug(n, vector<double>(2 * n, 0.0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) aug[i][j] = A[i][j];
        aug[i][n + i] = 1.0;
    }

    if (showSteps) printMatrix(aug, "Стартовая расширенная матрица [A | I]:");

    for (int col = 0; col < n; col++) {
        int pivotRow = col;
        double best = std::fabs(aug[col][col]);
        for (int r = col + 1; r < n; r++) {
            double val = std::fabs(aug[r][col]);
            if (val > best) { best = val; pivotRow = r; }
        }

        if (best < EPS) {
            return false;
        }

        if (pivotRow != col) std::swap(aug[pivotRow], aug[col]);

        double pivot = aug[col][col];
        for (int j = 0; j < 2 * n; j++) aug[col][j] /= pivot;

        for (int r = col + 1; r < n; r++) {
            double factor = aug[r][col];
            if (std::fabs(factor) < EPS) continue;
            for (int j = 0; j < 2 * n; j++) aug[r][j] -= factor * aug[col][j];
        }
    }

    if (showSteps) printMatrix(aug, "После прямого хода (левая часть верхнетреугольная):");

    for (int col = n - 1; col >= 0; col--) {
        for (int r = col - 1; r >= 0; r--) {
            double factor = aug[r][col];
            if (std::fabs(factor) < EPS) continue;
            for (int j = 0; j < 2 * n; j++) aug[r][j] -= factor * aug[col][j];
        }
    }

    if (showSteps) printMatrix(aug, "После обратного хода (левая часть = I, правая часть = A^{-1}):");

    invA.assign(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            invA[i][j] = aug[i][n + j];

    return true;
}

int main() {
    vector<vector<double>> A = {
        {2, 5, 7},
        {3, 9, 15},
        {5, 16, 20}
    };

    printMatrix(A, "Исходная матрица A:");

    vector<vector<double>> invA;
    bool ok = inverseGaussJordan(A, invA, /*showSteps=*/true);

    if (!ok) {
        std::cout << "Обратная матрица не существует (матрица вырождена).\n";
        return 0;
    }

    printMatrix(invA, "Обратная матрица A^{-1}:");

    auto Iapprox = multiply(A, invA);
    printMatrix(Iapprox, "Проверка: A * A^{-1} (должна быть единичная):");

    double maxErr = 0.0;
    for (int i = 0; i < (int)A.size(); i++) {
        for (int j = 0; j < (int)A.size(); j++) {
            double target = (i == j) ? 1.0 : 0.0;
            maxErr = std::max(maxErr, std::fabs(Iapprox[i][j] - target));
        }
    }
    std::cout << "Максимальная ошибка относительно I: " << std::scientific << maxErr << "\n\n";

    vector<double> b = {1, 2, 3};
    auto x = multiplyMatVec(invA, b);

    std::cout << "Решение СЛАУ Ax=b для b=[1,2,3]^T:\n";
    std::cout << std::fixed << std::setprecision(6);
    for (double xi : x) std::cout << xi << "\n";

    auto b2 = multiplyMatVec(A, x);
    std::cout << "\nПроверка A*x:\n";
    for (double bi : b2) std::cout << bi << "\n";

    return 0;
}
