#include <bits/stdc++.h>
using namespace std;

class Fraction {
    long long num, den;

    void reduce() {
        if (den == 0) throw invalid_argument("Denominator cannot be zero.");
        if (den < 0) { num = -num; den = -den; }
        long long g = gcd(llabs(num), llabs(den));
        if (g != 0) { num /= g; den /= g; }
    }

public:
    Fraction(long long n = 0, long long d = 1) : num(n), den(d) {
        reduce();
    }

    Fraction operator+(const Fraction &f) const {
        return Fraction(num * f.den + f.num * den, den * f.den);
    }

    Fraction operator-(const Fraction &f) const {
        return Fraction(num * f.den - f.num * den, den * f.den);
    }

    Fraction operator*(const Fraction &f) const {
        return Fraction(num * f.num, den * f.den);
    }

    Fraction operator/(const Fraction &f) const {
        if (f.num == 0) throw domain_error("Cannot divide by a zero fraction.");
        return Fraction(num * f.den, den * f.num);
    }

    bool operator==(const Fraction &f) const {
        return num == f.num && den == f.den;
    }

    friend ostream& operator<<(ostream &out, const Fraction &f) {
        out << f.num << '/' << f.den;
        return out;
    }
};

int main() {
    try {
        long long a, b, c, d;
        cout << "Enter numerator and denominator of first fraction: ";
        cin >> a >> b;
        cout << "Enter numerator and denominator of second fraction: ";
        cin >> c >> d;

        Fraction x(a, b), y(c, d);
        cout << "First: " << x << "\nSecond: " << y << '\n';
        cout << "Addition: " << x + y << '\n';
        cout << "Subtraction: " << x - y << '\n';
        cout << "Multiplication: " << x * y << '\n';
        cout << "Division: " << x / y << '\n';
        cout << "Equal? " << (x == y ? "Yes" : "No") << '\n';
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}
