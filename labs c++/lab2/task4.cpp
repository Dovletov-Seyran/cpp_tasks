#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    char check;

    do {
        int n;
        double x, a;
        cout << "Введите n:" << endl;
        cin >> n;
        cout << "Введите x:" << endl;
        cin >> x;
        cout << "Введите значение a:" << endl;
        cin >> a; 
        cout << "Результат:" << endl;
        cout << fixed << setprecision(6);
        double sum = x;
        double term = (n >= 1) ? (x * x / 2.0) : 0.0;
        int termsCount = 1;
        bool printed3 = false, printed5 = false, printed10 = false;

        for (int k = 1; k <= n; ++k) {
            sum += term;
            termsCount = 1 + k; 

            if (!printed3 && termsCount == 3) {
                cout << "Частичная сумма (3): " << sum << endl;
                printed3 = true;
            }
            if (!printed5 && termsCount == 5) {
                cout << "Частичная сумма (5): " << sum << endl;
                printed5 = true;
            }
            if (!printed10 && termsCount == 10) {
                cout << "Частичная сумма (10): " << sum << endl;
                printed10 = true;
            }

            if (k < n) {
                term *= x * k / ((k + 1) * 2.0);
            }
        }

        cout << "y: " << sum << endl;

        cout << "Продолжить работу? (y/n)" << endl;
        cin >> check;

    } while (check == 'y' || check == 'Y');

    return 0;
}
