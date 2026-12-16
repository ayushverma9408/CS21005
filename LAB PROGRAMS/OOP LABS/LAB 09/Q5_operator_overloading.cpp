#include <bits/stdc++.h>
using namespace std;

class Demo {
    int x[5];
    int n;

public:
    Demo() : x{1, 2, 3, 4, 5}, n(5) {}

    // Stream extraction and insertion.
    friend istream& operator>>(istream &in, Demo &d) {
        cout << "Enter five integers: ";
        for (int i = 0; i < d.n; i++) in >> d.x[i];
        return in;
    }

    friend ostream& operator<<(ostream &out, const Demo &d) {
        for (int i = 0; i < d.n; i++) out << d.x[i] << ' ';
        return out;
    }

    // Prefix ++: increment, then return the updated object.
    Demo& operator++() {
        for (int i = 0; i < n; i++) ++x[i];
        return *this;
    }

    // Postfix ++: preserve old value, then increment.
    Demo operator++(int) {
        Demo old = *this;
        for (int i = 0; i < n; i++) ++x[i];
        return old;
    }

    int& operator[](int i) {
        if (i < 0 || i >= n) throw out_of_range("Index out of range.");
        return x[i];
    }

    bool operator!() const {
        for (int i = 0; i < n; i++) if (x[i] != 0) return false;
        return true;
    }

    // Overloaded && is a normal function call; it does not short-circuit.
    bool operator&&(const Demo &d) const {
        bool a = false, b = false;
        for (int i = 0; i < n; i++) if (x[i] != 0) a = true;
        for (int i = 0; i < d.n; i++) if (d.x[i] != 0) b = true;
        return a && b;
    }

    Demo operator~() const {
        Demo d = *this;
        for (int i = 0; i < n; i++) d.x[i] = ~x[i];
        return d;
    }

    Demo operator&(const Demo &d) const {
        Demo ans;
        for (int i = 0; i < n; i++) ans.x[i] = x[i] & d.x[i];
        return ans;
    }
};

int main() {
    Demo a, b;
    cin >> a >> b;
    cout << "A: " << a << "\nB: " << b << '\n';

    cout << "Prefix ++A: " << ++a << '\n';
    cout << "Postfix A++ (old value): " << a++ << '\n';
    cout << "A after postfix: " << a << '\n';

    cout << "A[0]: " << a[0] << '\n';
    a[0] = 10;
    cout << "A after changing A[0]: " << a << '\n';

    cout << "!A: " << (!a) << '\n';
    cout << "A && B: " << (a && b) << '\n';
    cout << "~B: " << ~b << '\n';
    cout << "A & B: " << (a & b) << '\n';
    return 0;
}
