#include <iostream>
#include <algorithm>
#include <chrono>
#include <random>

using ll = long long;

struct Result {
    ll gcd = 0;
    long long iterations = 0; 
};

Result gcd_euclid(ll m, ll n) {
    Result res;
    while (n != 0) {
        ll r = m % n;
        m = n;
        n = r;
        res.iterations++;
    }
    res.gcd = m;
    return res;
}

Result gcd_sequential(ll m, ll n) {
    Result res;
    ll t = std::min(m, n);
    while (t > 0) {
        res.iterations++;
        if (m % t == 0 && n % t == 0) {
            res.gcd = t;
            return res;
        }
        t--;
    }
    res.gcd = 0; 
    return res;
}

template <class Func>
long long time_ns(Func&& f) {
    auto start = std::chrono::high_resolution_clock::now();
    f();
    auto finish = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(finish - start).count();
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    ll m, n;
    std::cout << "Введите m и n (неотрицательные, не одновременно 0): ";
    if (!(std::cin >> m >> n)) return 0;

    if (m < 0 || n < 0 || (m == 0 && n == 0)) {
        std::cout << "Ошибка: m и n должны быть неотрицательными и не оба 0.\n";
        return 0;
    }

    Result e, s;
    long long t_e = time_ns([&] { e = gcd_euclid(m, n); });
    long long t_s = time_ns([&] { s = gcd_sequential(m, n); });

    std::cout << "\n=== Результаты для m=" << m << ", n=" << n << " ===\n";
    std::cout << "Евклид: gcd=" << e.gcd
              << ", итераций=" << e.iterations
              << ", время=" << t_e << " нс\n";
    std::cout << "Перебор: gcd=" << s.gcd
              << ", итераций=" << s.iterations
              << ", время=" << t_s << " нс\n";

    if (e.gcd != s.gcd) {
        std::cout << "ВНИМАНИЕ: результаты не совпали (что не должно происходить).\n";
    }

    const int TESTS = 1000;
    const ll LIM = 10000;


    std::mt19937_64 rng(123456);
    std::uniform_int_distribution<ll> dist(0, LIM);

    long long sum_it_e = 0, sum_it_s = 0;
    long long total_ns_e = 0, total_ns_s = 0;

    for (int i = 0; i < TESTS; ++i) {
        ll a = dist(rng), b = dist(rng);
        if (a == 0 && b == 0) { b = 1; } 

        Result re, rs;
        total_ns_e += time_ns([&] { re = gcd_euclid(a, b); });
        total_ns_s += time_ns([&] { rs = gcd_sequential(a, b); });

        sum_it_e += re.iterations;
        sum_it_s += rs.iterations;
    }

    std::cout << "\n=== Мини-бенчмарк (" << TESTS << " случайных пар до " << LIM << ") ===\n";
    std::cout << "Евклид: средн. итераций=" << (double)sum_it_e / TESTS
              << ", суммарное время=" << total_ns_e << " нс\n";
    std::cout << "Перебор: средн. итераций=" << (double)sum_it_s / TESTS
              << ", суммарное время=" << total_ns_s << " нс\n";

    return 0;
}
