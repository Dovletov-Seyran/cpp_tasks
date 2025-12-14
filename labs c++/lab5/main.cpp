#include <iostream>
#include <iomanip>
#include <cmath>
#include <random>
#include <vector>
#include <string>

using std::cout;
using std::endl;

typedef double (*TPF)(double);

struct I_print {
    const char* fname;  
    double exact;      
    double approx;       
    int n;               
};

void PrintTabl(I_print i_prn[], int k) {
    const int Wf = 14;
    const int Wd = 16;
    const int Wn = 8;

    auto line = [&]() {
        cout << '+'
             << std::string(Wf, '-') << '+'
             << std::string(Wd, '-') << '+'
             << std::string(Wd, '-') << '+'
             << std::string(Wn, '-') << "+\n";
    };

    line();
    cout << '|' << std::setw(Wf) << " Function"
         << '|' << std::setw(Wd) << " Integral"
         << '|' << std::setw(Wd) << " IntSum"
         << '|' << std::setw(Wn) << " N"
         << "|\n";
    line();

    cout << std::fixed << std::setprecision(10);
    for (int i = 0; i < k; ++i) {
        cout << '|'
             << std::setw(Wf) << i_prn[i].fname
             << '|' << std::setw(Wd) << i_prn[i].exact
             << '|' << std::setw(Wd) << i_prn[i].approx
             << '|' << std::setw(Wn) << i_prn[i].n
             << "|\n";
        line();
    }
}

double f1(double x) { return x; }
double f2(double x) { return std::sin(22.0 * x); }
double f3(double x) { return x * x * x * x; }
double f4(double x) { return std::atan(x); }

double exact1(double a, double b) {
    return (b * b - a * a) / 2.0;
}
double exact2(double a, double b) {
    return (std::cos(a * 22.0) - std::cos(b * 22.0)) / 22.0;
}
double exact3(double a, double b) {
    return (std::pow(b, 5) - std::pow(a, 5)) / 5.0;
}
double exact4(double a, double b) {
    return b * std::atan(b) - a * std::atan(a)
         - (std::log(b * b + 1.0) - std::log(a * a + 1.0)) / 2.0;
}

double RectMid(TPF f, double a, double b, int n) {
    double h = (b - a) / n;
    double s = 0.0;
    for (int i = 0; i < n; ++i) {
        double x = a + (i + 0.5) * h;
        s += f(x);
    }
    return s * h;
}

double Trap(TPF f, double a, double b, int n) {
    double h = (b - a) / n;
    double s = 0.5 * (f(a) + f(b));
    for (int i = 1; i < n; ++i) {
        s += f(a + i * h);
    }
    return s * h;
}

double IntRect(TPF f, double a, double b, double eps, int* n) {
    const int NMAX = 100000;

    int n1 = 1;
    double I1 = RectMid(f, a, b, n1);

    while (true) {
        int n2 = n1 * 2;
        if (n2 >= NMAX) { 
            *n = 0;      
            return RectMid(f, a, b, n1); 
        }

        double I2 = RectMid(f, a, b, n2);
        double runge = std::fabs(I2 - I1) / 3.0;

        if (runge < eps) {
            *n = n2;
            return I2;
        }

        n1 = n2;
        I1 = I2;
    }
}

double IntTrap(TPF f, double a, double b, double eps, int* n) {
    const int NMAX = 100000;

    int n1 = 1;
    double I1 = Trap(f, a, b, n1);

    while (true) {
        int n2 = n1 * 2;
        if (n2 >= NMAX) { 
            *n = 0;      
            return Trap(f, a, b, n1);
        }

        double I2 = Trap(f, a, b, n2);
        double runge = std::fabs(I2 - I1) / 3.0;

        if (runge < eps) {
            *n = n2;
            return I2;
        }

        n1 = n2;
        I1 = I2;
    }
}

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> da(0, 1);
    std::uniform_int_distribution<int> db(2, 3);

    int a_int = da(gen);
    int b_int = db(gen);
    double a = static_cast<double>(a_int);
    double b = static_cast<double>(b_int);

    cout << "Значение a: " << a_int << "\n";
    cout << "Значение b: " << b_int << "\n\n";

    const double eps_list[5] = { 1e-2, 1e-3, 1e-4, 1e-5, 1e-6 };

    struct FItem {
        const char* name;
        TPF f;
        double (*exact)(double, double);
    };

    FItem funcs[4] = {
        {"y=x",         f1, exact1},
        {"y=sin(22x)",  f2, exact2},
        {"y=x^4",       f3, exact3},
        {"y=arctg(x)",  f4, exact4}
    };

    for (double eps : eps_list) {
        cout << "Метод прямоугольников (средних). eps = " << eps << ".\n";
        I_print табл[4];

        for (int i = 0; i < 4; ++i) {
            int n = 0;
            double approx = IntRect(funcs[i].f, a, b, eps, &n);
            double exact = funcs[i].exact(a, b);

            табл[i] = { funcs[i].name, exact, approx, n };
        }

        PrintTabl(табл, 4);
        cout << "\n";
    }

    for (double eps : eps_list) {
        cout << "Метод трапеций. eps = " << eps << ".\n";
        I_print табл[4];

        for (int i = 0; i < 4; ++i) {
            int n = 0;
            double approx = IntTrap(funcs[i].f, a, b, eps, &n);
            double exact = funcs[i].exact(a, b);

            табл[i] = { funcs[i].name, exact, approx, n };
        }

        PrintTabl(табл, 4);
        cout << "\n";
    }

    return 0;
}
