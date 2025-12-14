#include <iostream>
#include <vector>
using namespace std;

long long idc = 1;
vector<vector<long long>> a;

void solve(int top, int left, int size, int mr, int mc) {
    if (size == 2) {
        long long id = idc++;
        for (int r = top; r < top + 2; r++)
            for (int c = left; c < left + 2; c++)
                if (!(r == mr && c == mc)) a[r][c] = id;
        return;
    }

    int half = size / 2;
    int midr = top + half;
    int midc = left + half;

    int q = (mr < midr ? 0 : 2) + (mc < midc ? 0 : 1);

    long long id = idc++;

    if (q != 0) a[midr - 1][midc - 1] = id;
    if (q != 1) a[midr - 1][midc]     = id;
    if (q != 2) a[midr][midc - 1]     = id;
    if (q != 3) a[midr][midc]         = id;

    solve(top, left, half, (q == 0 ? mr : midr - 1), (q == 0 ? mc : midc - 1));
    solve(top, left + half, half, (q == 1 ? mr : midr - 1), (q == 1 ? mc : midc));
    solve(top + half, left, half, (q == 2 ? mr : midr), (q == 2 ? mc : midc - 1));
    solve(top + half, left + half, half, (q == 3 ? mr : midr), (q == 3 ? mc : midc));
}

int main() {
    int n, x, y;
    cin >> n >> x >> y;

    int N = 1 << n;
    a.assign(N, vector<long long>(N, 0));

    int mr = x - 1, mc = y - 1;
    a[mr][mc] = -1;

    solve(0, 0, N, mr, mc);

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            cout << a[r][c] << " ";
        }
        cout << "\n";
    }
}
