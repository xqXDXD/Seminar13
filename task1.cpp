#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
using namespace std;

double direct(const vector<double>& a, double x, long long& count) {
    double sum = a[0];
    for (size_t i = 1; i < a.size(); i++) {
        double term = a[i];
        for (size_t j = 0; j < i; j++) {
            term *= x;
            count++;
        }
        sum += term;
    }
    return sum;
}

double horner(const vector<double>& a, double x, long long& count) {
    double sum = a.back();
    for (int i = int(a.size()) - 2; i >= 0; i--) {
        sum = sum * x + a[i];
        count++;
    }
    return sum;
}

int main() {
    int n;
    double x;
    cout << "Введите степень n, коэффициенты от a0 до an и точку x0:\n";
    if (!(cin >> n) || n < 0 || n > 10000) {
        cerr << "Допустимая степень от 0 до 10000\n";
        return 1;
    }
    vector<double> a(n + 1);
    for (double& value : a)
        if (!(cin >> value)) return 1;
    if (!(cin >> x)) return 1;

    long long c1 = 0, c2 = 0;
    double p = direct(a, x, c1);
    double q = horner(a, x, c2);
    cout << setprecision(15);
    cout << "Грубая сила: " << p << ", умножений: " << c1 << '\n';
    cout << "Схема Горнера: " << q << ", умножений: " << c2 << '\n';
    if (!isfinite(p) || !isfinite(q)) cerr << "Переполнение или ошибка вычисления\n";
    return 0;
}
