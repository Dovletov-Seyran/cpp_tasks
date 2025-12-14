#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    const double h = 0.2;
    const double delta = 1e-6;

    cout << setw(15) << "x"
         << setw(15) << "Y(x)"
         << setw(15) << "S(x)"
         << "N" << '\n';

    cout << fixed << setprecision(6);

    for (int step = 0; step <= 5; ++step) {
        double x = step * h;

        if (x >= 1.0) break;

        double y = log((1.0 + x) / (1.0 - x));

        double s = 0.0;
        int N = 0;

        if (x == 0.0) {
            s = 0.0;
            N = 1;
        } else {
            double term = 2.0 * x; 
            int k = 0;

            while (fabs(term) >= delta) {
                s += term;
                ++N;
                ++k;
                term *= (x * x) * (2.0 * k - 1.0) / (2.0 * k + 1.0);
            }
        }

        cout << setw(15) << x
             << setw(15) << y
             << setw(15) << s
             << N << '\n';
    }

    return 0;
}
