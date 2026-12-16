#include <bits/stdc++.h>
using namespace std;

class Complex {
    double re, im;

public:
    Complex(double r = 0, double i = 0) : re(r), im(i) {}

    Complex operator+(const Complex &c) const {
        return Complex(re + c.re, im + c.im);
    }

    Complex operator-(const Complex &c) const {
        return Complex(re - c.re, im - c.im);
    }

    Complex operator*(const Complex &c) const {
        return Complex(re * c.re - im * c.im,
                       re * c.im + im * c.re);
    }

    friend ostream& operator<<(ostream &out, const Complex &c) {
        out << c.re;
        if (c.im >= 0) out << " + " << c.im << 'i';
        else out << " - " << -c.im << 'i';
        return out;
    }
};

int main() {
    Complex c1(2, 3), c2(4, 5), c3(6, 7);

    Complex c4 = c1 + c2 * c3;
    Complex c5 = (c1 - c2) * (c2 + c3);

    cout << "c1 + c2 * c3 = " << c4 << '\n';
    cout << "(c1 - c2) * (c2 + c3) = " << c5 << '\n';
    return 0;
}
