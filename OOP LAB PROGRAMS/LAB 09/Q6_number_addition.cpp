#include <bits/stdc++.h>
using namespace std;

class Number {
    int val;

public:
    Number(int x = 0) : val(x) {}

    Number operator+(const Number &n) const {
        return Number(val + n.val);
    }

    Number operator+(int x) const {
        return Number(val + x);
    }

    friend Number operator+(int x, const Number &n) {
        return Number(x + n.val);
    }

    friend ostream& operator<<(ostream &out, const Number &n) {
        out << n.val;
        return out;
    }
};

int main() {
    Number a(10), b(20), c(30);
    Number d = a + b + c;
    Number e = a + 5;
    Number f = 5 + a;

    cout << "d = " << d << '\n';
    cout << "e = " << e << '\n';
    cout << "f = " << f << '\n';
    return 0;
}
