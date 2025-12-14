#include <iostream>

using namespace std;

int main() {
    int n, m;
    long long sum;
    char check;

    do {
        cout << "Введите количество натуральных чисел n:" << endl;
        cin >> n;

        cout << "Введите значение m:" << endl;
        cin >> m;

        sum = 0;
        for (int i = 1; i <= n; i++) {
            if (i % 5 == 0 && i % m != 0) {
                sum += i;
            }
        }

        cout << "Результат:" << endl;
        cout << sum << endl;

        cout << "Продолжить работу? (y/n)" << endl;
        cin >> check;

    } while (check == 'y' || check == 'Y');

    return 0;
}
