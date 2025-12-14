#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using std::cout;
using std::endl;

struct Stats {
    long long comps = 0;
    long long swaps = 0;
};

enum class Order { Asc, Desc };

bool needSwap(int a, int b, Order ord) {
    return (ord == Order::Asc) ? (a > b) : (a < b);
}

void copyArray(const int* src, int* dst, int n) {
    for (int i = 0; i < n; ++i) dst[i] = src[i];
}

void printArray(const int* a, int n) {
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i + 1 < n ? " " : "");
    }
}

Stats selectionSort(int* a, int n, Order ord) {
    Stats st;
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            st.comps++;
            if (needSwap(a[best], a[j], ord)) {
                best = j;
            }
        }
        if (best != i) {
            std::swap(a[i], a[best]);
            st.swaps++;
        }
    }
    return st;
}

Stats bubbleSort(int* a, int n, Order ord) {
    Stats st;
    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            st.comps++;
            if (needSwap(a[j], a[j + 1], ord)) {
                std::swap(a[j], a[j + 1]);
                st.swaps++;
                changed = true;
            }
        }
        if (!changed) break; 
    }
    return st;
}

void printRow(const char* method, const int* result, int n, const Stats& st) {
    cout << std::left
         << std::setw(16) << method
         << std::setw(16);
    printArray(result, n);
    cout << std::setw(16) << " "  
         << std::setw(16) << st.comps;
    cout << st.swaps << endl;
}

void printHeaderBlock(int n, const int* original, const char* orderTitle) {
    cout << "Количество элементов: " << n << ". Заданный массив: ";
    printArray(original, n);
    cout << ". Сортировка " << orderTitle << endl;

    cout << std::left
         << std::setw(16) << "Метод"
         << std::setw(16) << "Результат"
         << std::setw(16) << "Сравнений"
         << "Перестановок" << endl;
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    const int n0 = 5;
    int* base = new int[n0];

    base[0] = 10; base[1] = 1; base[2] = 2; base[3] = 3; base[4] = 4;

    for (Order ord : {Order::Asc, Order::Desc}) {
        const char* orderTitle = (ord == Order::Asc) ? "по возрастанию" : "по убыванию";
        printHeaderBlock(n0, base, orderTitle);

        int* a1 = new int[n0];
        copyArray(base, a1, n0);
        Stats s_sel_n = selectionSort(a1, n0, ord);
        printRow("сравнений (n)", a1, n0, s_sel_n);

        int* a2 = new int[n0];
        copyArray(a1, a2, n0);
        Stats s_sel_o = selectionSort(a2, n0, ord);
        printRow("сравнений (o)", a2, n0, s_sel_o);

        delete[] a2;

        int* b1 = new int[n0];
        copyArray(base, b1, n0);
        Stats s_bub_n = bubbleSort(b1, n0, ord);
        printRow("пузырек (n)", b1, n0, s_bub_n);

        int* b2 = new int[n0];
        copyArray(b1, b2, n0);
        Stats s_bub_o = bubbleSort(b2, n0, ord);
        printRow("пузырек (o)", b2, n0, s_bub_o);

        delete[] a1;
        delete[] b1;
        delete[] b2;

        cout << endl;
    }

    int sizes[] = {5, 50, 500};

    cout << "Метод: сравнений (n). Сортировка по возрастанию" << endl;
    cout << std::left << std::setw(16) << "N"
         << std::setw(16) << "Сравнений"
         << "Перестановок" << endl;

    for (int sz : sizes) {
        int* x = new int[sz];
        for (int i = 0; i < sz; ++i) x[i] = std::rand() % 1000;

        int* xsel = new int[sz];
        copyArray(x, xsel, sz);
        Stats st = selectionSort(xsel, sz, Order::Asc);

        cout << std::left << std::setw(16) << sz
             << std::setw(16) << st.comps
             << st.swaps << endl;

        delete[] x;
        delete[] xsel;
    }

    cout << endl;
    cout << "Метод: пузырек (n). Сортировка по возрастанию" << endl;
    cout << std::left << std::setw(16) << "N"
         << std::setw(16) << "Сравнений"
         << "Перестановок" << endl;

    for (int sz : sizes) {
        int* x = new int[sz];
        for (int i = 0; i < sz; ++i) x[i] = std::rand() % 1000;

        int* xbub = new int[sz];
        copyArray(x, xbub, sz);
        Stats st = bubbleSort(xbub, sz, Order::Asc);

        cout << std::left << std::setw(16) << sz
             << std::setw(16) << st.comps
             << st.swaps << endl;

        delete[] x;
        delete[] xbub;
    }

    delete[] base;
    return 0;
}
