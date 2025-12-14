#include <iostream>
#include <iomanip>
#include <cmath>
#include <stdexcept>
#include <functional>

using std::cout;
using std::endl;

static const int NMAX = 100000;

std::pair<double, double> first_bracket(const std::function<double(double)>& f,
                                        double start = 0.0, double end = 20.0, double step = 0.01) {
    double a = start;
    double fa = f(a);

    for (double b = a + step; b <= end; b += step) {
        double fb = f(b);
        if (fa * fb <= 0.0) return {a, b};
        a = b;
        fa = fb;
    }
    throw std::runtime_error("Не найден интервал со сменой знака. Увеличьте end/уменьшите step.");
}

std::pair<double, int> simple_iteration(const std::function<double(double)>& f,
                                        double x0, double eps, int nmax = NMAX) {
    double x = x0;
    for (int n = 1; n <= nmax; ++n) {
        double x1 = x - f(x);               
        if (std::fabs(x1 - x) < eps) return {x1, n};
        x = x1;
    }
    return {x, nmax};
}

std::pair<double, int> bisection(const std::function<double(double)>& f,
                                 double a, double b, double eps, int nmax = NMAX) {
    double fa = f(a), fb = f(b);

    if (fa == 0.0) return {a, 0};
    if (fb == 0.0) return {b, 0};
    if (fa * fb > 0.0) throw std::runtime_error("Неверный интервал: f(a) и f(b) одного знака.");

    int n = 0;
    while ((b - a) / 2.0 > eps && n < nmax) {
        ++n;
        double m = (a + b) / 2.0;
        double fm = f(m);

        if (fm == 0.0) return {m, n};

        if (fa * fm < 0.0) {
            b = m;
            fb = fm;
        } else {
            a = m;
            fa = fm;
        }
    }
    return {(a + b) / 2.0, n};
}

std::pair<double, int> newton(const std::function<double(double)>& f,
                              const std::function<double(double)>& df,
                              double x0, double eps, int nmax = NMAX) {
    double x = x0;
    for (int n = 1; n <= nmax; ++n) {
        double d = df(x);
        if (d == 0.0) return {x, n - 1};  
        double x1 = x - f(x) / d;
        if (std::fabs(x1 - x) < eps) return {x1, n};
        x = x1;
    }
    return {x, nmax};
}

void print_table(int m1, double x1, int n1,
                 int m2, double x2, int n2,
                 int m3, double x3, int n3) {
    cout << std::left
         << std::setw(16) << "№ метода"
         << std::setw(16) << "x"
         << "N" << endl;

    cout << std::left << std::setw(16) << m1
         << std::setw(16) << std::fixed << std::setprecision(8) << x1
         << n1 << endl;

    cout << std::left << std::setw(16) << m2
         << std::setw(16) << std::fixed << std::setprecision(8) << x2
         << n2 << endl;

    cout << std::left << std::setw(16) << m3
         << std::setw(16) << std::fixed << std::setprecision(8) << x3
         << n3 << endl;
}

void solve_case(double k, double eps) {
    auto f  = [k](double x) { return x - k * std::cos(x); };
    auto df = [k](double x) { return 1.0 + k * std::sin(x); };

    auto [a, b] = first_bracket(f, 0.0, 20.0, 0.01);
    double x0 = (a + b) / 2.0;

    auto [r1, n1] = simple_iteration(f, x0, eps);
    auto [r2, n2] = bisection(f, a, b, eps);
    auto [r3, n3] = newton(f, df, x0, eps);

    cout << "\nУравнение: x - ";
    if (std::fabs(k - 1.0) < 1e-15) cout << "cos(x)";
    else cout << k << " * cos(x)";
    cout << " = 0. Погрешность: " << std::setprecision(10) << eps << endl;

    print_table(1, r1, n1, 2, r2, n2, 3, r3, n3);
}

int main() {
    try {
        solve_case(1.0, 1e-6);
        solve_case(1.0, 1e-8);
        solve_case(5.0, 1e-6);
        solve_case(10.0, 1e-6);

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
