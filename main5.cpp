#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <limits>
using namespace std;

int readInt(const char* prompt, int minimum);
double readReal(const char* prompt, bool nonnegative, bool positive);
void task1(); // Підрахунок точок
void task2(); // Скінченна сума
void task3(); // Дослідження ряду

int main() {
    int menu;
    try {
        do {
            menu = readInt("1 - Figure, 2 - Series, 3 - Convergence, -1 - Exit: ",
                           numeric_limits<int>::min());
            switch (menu) {
                case 1: task1(); break;
                case 2: task2(); break;
                case 3: task3(); break;
                case -1: break;
                default: cout << "Wrong task!\n";
            }
        } while (menu != -1);
    } catch (const runtime_error&) {
        // Кінець введення.
        cout << "\nInput ended.\n";
    }
    return 0;
}

int readInt(const char* prompt, int minimum) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) throw runtime_error("EOF");
        istringstream input(line);
        int value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= minimum)
            return value;
        cout << "Invalid integer.\n";
    }
}

double readReal(const char* prompt, bool nonnegative, bool positive) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) throw runtime_error("EOF");
        istringstream input(line);
        double value;
        char extra;
        if ((input >> value) && !(input >> extra) && isfinite(value)
            && (!nonnegative || value >= 0) && (!positive || value > 0))
            return value;
        cout << "Invalid real number.\n";
    }
}

void task1() {
    double a = readReal("a > 0: ", false, true);
    int n = readInt("Number of points (n >= 1): ", 1);
    int count = 0;
    for (int i = 0; i < n; ++i) {
        cout << "Point " << i + 1 << '\n';
        double u = readReal("x: ", false, false) / a;
        double w = readReal("y: ", false, false) / a;
        // Межі квадрата і коричневих частин не включаємо.
        if (u > -0.5 && u < 0.5 && w > -1 && w < 0) {
            double q = u*u + (w+0.5)*(w+0.5);
            bool leftCircle = q < 0.25 && u < 0 && w < u-0.5;
            bool leftCorner = q > 0.25 && u < 0 && w < -0.5 && w > u-0.5;
            bool rightCorner = q > 0.25 && u > 0 && w > u-0.5;
            if (leftCircle || leftCorner || rightCorner) ++count;
        }
    }
    cout << "Brown count = " << count << '\n';
}

void task2() {
    double x = readReal("x >= 0: ", true, false);
    int n = readInt("n >= 1: ", 1);
    const double pi = acos(-1.0);
    double t = sqrt(sqrt(x)) - pi / 2.0;
    double term = 1.0, sum = -1.0;
    for (long long k = 0; k <= n; ++k) {
        // Кожен член отримуємо з попереднього без факторіала.
        if (k > 0) term *= -t*t / ((2.0*k-1)*(2.0*k));
        sum += term;
        if (!isfinite(term) || !isfinite(sum)) {
            cout << "Numeric overflow.\n";
            return;
        }
        // k=0 є першим елементом.
        if ((k+1)%4 == 0) cout << "k = " << k << ", term = " << term << '\n';
    }
    cout << setprecision(12) << "S = " << sum << '\n' << setprecision(6);
}

void task3() {
    const double eps = 1e-10, g = 1e2;
    int n = 1;
    double a = 1.0, b = 3.0, u = a-b, sum = u;
    // a = n!/n^n; b = (3/n)^n. Початковий член уже додано.
    while (fabs(u) >= eps && fabs(u) <= g) {
        cout << fixed << setprecision(15) << "n = " << n << ", sum = " << sum << '\n';
        double r = pow(n / (n+1.0), n);
        a *= r;
        b *= r * 3.0 / (n+1.0);
        ++n;
        u = a-b;
        sum += u;
    }
    cout << fixed << setprecision(15) << "Stop n = " << n
         << ", u = " << u << '\n' << "Final sum = " << sum << '\n';
    cout << (fabs(u) < eps ? "Stopped: |u| < eps\n" : "Stopped: |u| > g\n");
    cout << "The series converges absolutely.\n" << defaultfloat << setprecision(6);
}
