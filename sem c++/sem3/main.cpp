#include <iostream>
using namespace std;

int main() {

    // 1. Цикл do while 
    cout << "1) do while:\n";
    int i = 1;
    do {
        cout << i << " ";
        i++;
    } while (i <= 5);
    cout << "\n\n";


    // 2. Массивы (пример работы)
    cout << "2) Массив mark:\n";
    int mark[5] = {19, 10, 8, 17, 9};
    mark[3] = 9;

    cout << "mark[0] = " << mark[0] << "\n\n";


    // 3. Вывод массива двумя способами 
    cout << "3) Вывод массива:\n";
    int numbers1[5] = {7, 5, 6, 12, 35};

    cout << "Range-based for: ";
    for (int n : numbers1) {
        cout << n << " ";
    }
    cout << "\n";

    cout << "Обычный for: ";
    for (int i = 0; i < 5; i++) {
        cout << numbers1[i] << " ";
    }
    cout << "\n\n";


    // 4. Только нечетные элементы 
    cout << "4) Нечетные элементы массива:\n";
    int numbers2[] = {7, 5, 6, 12, 35, 27};

    for (int n : numbers2) {
        if (n % 2 != 0) {
            cout << n << " ";
        }
    }
    cout << "\n\n";


    // 5. Сумма и среднее массива
    cout << "5) Сумма и среднее:\n";
    double numbers3[] = {7, 5, 6, 12, 35, 27};
    double sum = 0;
    int count = 0;

    for (double n : numbers3) {
        sum += n;
        count++;
    }

    double average = sum / count;
    cout << "Сумма = " << sum << endl;
    cout << "Среднее = " << average << "\n\n";


    // 6. Двумерный массив 3x3
    cout << "6) Двумерный массив:\n";
    int test1[3][3] = {
        {2, -5, 7},
        {4, 0, 12},
        {9, 1, 5}
    };

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << "test[" << i << "][" << j << "] = " << test1[i][j] << endl;
        }
    }
    cout << "\n";


    // 7. Сумма главной диагонали
    cout << "7) Сумма главной диагонали:\n";
    int test2[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int diagSum = 0;
    for (int i = 0; i < 3; i++) {
        diagSum += test2[i][i];
    }
    cout << "Сумма = " << diagSum << "\n\n";


    // 8. Сумма чисел от 1 до N (while)
    cout << "8) Сумма от 1 до N:\n";
    int N;
    cout << "Введите N: ";
    cin >> N;

    int sumN = 0;
    int k = 1;
    while (k <= N) {
        sumN += k;
        k++;
    }
    cout << "Сумма = " << sumN << "\n\n";


    // 9. Подсчет положительных, отрицательных и нулей
    cout << "9) Подсчет чисел:\n";
    int M, x;
    int pos = 0, neg = 0, zero = 0;

    cout << "Введите количество чисел: ";
    cin >> M;

    for (int i = 0; i < M; i++) {
        cin >> x;
        if (x > 0) pos++;
        else if (x < 0) neg++;
        else zero++;
    }

    cout << "Положительных: " << pos << endl;
    cout << "Отрицательных: " << neg << endl;
    cout << "Нулей: " << zero << "\n\n";


    // 10. Столбец чисел от 11 до 33
    cout << "10) Числа от 11 до 33:\n";
    for (int i = 11; i <= 33; i++) {
        cout << i << endl;
    }
    cout << "\n";


    // 11. Сумма чисел от 1 до 100
    cout << "11) Сумма от 1 до 100:\n";
    int sum100 = 0;
    for (int i = 1; i <= 100; i++) {
        sum100 += i;
    }
    cout << sum100 << endl;

    return 0;
}
