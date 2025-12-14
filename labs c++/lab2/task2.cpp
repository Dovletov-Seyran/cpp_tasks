#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    double a;
    cout << "Введите значение a:" << endl;
    cin >> a;

    double S;

    if (a >= 0) {
        long long prod = 1;
        for (int i = 2; i <= 8; i += 2) {
            prod *= 1LL * i * i;   // i^2
        }
        S = static_cast<double>(prod) - a;
    } else {
        long long prod = 1;
        for (int i = 3; i <= 9; i += 3) {
            prod *= (i - 2);
        }
        S = static_cast<double>(prod);
    }

    cout << "Результат:" << endl;
    cout << setprecision(7) << S << endl;

    return 0;
}
