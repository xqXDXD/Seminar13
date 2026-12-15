#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double simplePower(double a, int n, int& count) {
    double result = a;
    for (int i = 1; i < n; i++) {
        result *= a;
        count++;
    }
    return result;
}

double fastPower(double a, int n, int& count) {
    if (n == 1) return a;
    double half = fastPower(a, n / 2, count);
    double result = half * half;
    count++;
    if (n % 2 == 1) {
        result *= a;
        count++;
    }
    return result;
}

int main() {
    double a;
    int n;
    cout << "Введите a > 0 и натуральное n >= 1:\n";
    if (!(cin >> a >> n) || a <= 0 || n < 1) return 1;
    int c1 = 0, c2 = 0;
    double x = simplePower(a, n, c1);
    double y = fastPower(a, n, c2);
    cout << setprecision(15);
    cout << "Грубая сила: " << x << ", умножений: " << c1 << '\n';
    cout << "Декомпозиция: " << y << ", умножений: " << c2 << '\n';
    if (!isfinite(x) || !isfinite(y) || x == 0 || y == 0)
        cerr << "Результат вне диапазона double\n";
    return 0;
}
