#include <iostream>
using namespace std;

string hourWord(int h) {
    if (h % 100 >= 11 && h % 100 <= 14) return "часов";
    if (h % 10 == 1) return "час";
    if (h % 10 >= 2 && h % 10 <= 4) return "часа";
    return "часов";
}

string minuteWord(int m) {
    if (m % 100 >= 11 && m % 100 <= 14) return "минут";
    if (m % 10 == 1) return "минута";
    if (m % 10 >= 2 && m % 10 <= 4) return "минуты";
    return "минут";
}

int main() {
    int h, m;
    cin >> h >> m;

    if (h < 0 || h > 24 || m < 0 || m > 59 || (h == 24 && m != 0)) {
        cout << "Недопустимое время!";
        return 0;
    }

    if (h == 12 && m == 0) {
        cout << "Полдень";
        return 0;
    }

    if ((h == 0 || h == 24) && m == 0) {
        cout << "Полночь";
        return 0;
    }

    string part;
    if (h >= 5 && h < 12) part = "утра";
    else if ((h == 12 && m > 0) || (h > 12 && h < 18)) part = "дня";
    else if (h >= 18 && h <= 23) part = "вечера";
    else part = "ночи";

    int h_out = h;
    if (h_out > 12) h_out -= 12;

    if (m == 0) {
        cout << h_out << " " << hourWord(h_out) << " " << part << " ровно";
    } else {
        cout << h_out << " " << hourWord(h_out) << " "
             << m << " " << minuteWord(m) << " " << part;
    }

    return 0;
}

