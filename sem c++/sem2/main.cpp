#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    double a, b, c;
    cout << "Введите коэффициенты a, b, c: ";
    cin >> a >> b >> c;

    if (a == 0)
    {
        cout << "Это не квадратное уравнение." << endl;
        return 0;
    }

    double D = b * b - 4 * a * c;

    if (D < 0)
    {
        cout << "Вещественных корней нет." << endl;
    }
    else if (D == 0)
    {
        double x = -b / (2 * a);
        cout << "Один вещественный корень: x = " << x << endl;
    }
    else
    {
        double x1 = (-b + sqrt(D)) / (2 * a);
        double x2 = (-b - sqrt(D)) / (2 * a);
        cout << "Два вещественных корня:" << endl;
        cout << "x1 = " << x1 << endl;
        cout << "x2 = " << x2 << endl;
    }

    return 0;
}
