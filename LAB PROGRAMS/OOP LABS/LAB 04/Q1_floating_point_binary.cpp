#include <bits/stdc++.h>
using namespace std;

// Convert a non-negative integer part to binary.
string integerToBinary(unsigned long long x) {
    if (x == 0) return "0";

    string s;
    while (x > 0) {
        s += char('0' + x % 2);
        x /= 2;
    }

    reverse(s.begin(), s.end());
    return s;
}

// Convert a floating-point number to binary.
// Fractional part is printed up to 'bits' binary places.
string decimalToBinary(long double x, int bits = 12) {
    bool neg = x < 0;
    x = fabsl(x);

    unsigned long long whole = (unsigned long long)x;
    long double frac = x - whole;

    string ans = integerToBinary(whole);
    ans += '.';

    for (int i = 0; i < bits; i++) {
        frac *= 2;

        if (frac >= 1) {
            ans += '1';
            frac -= 1;
        } else {
            ans += '0';
        }

        if (frac == 0) break;
    }

    if (neg) ans = "-" + ans;
    return ans;
}

// Convert a binary string such as -101.101 back to decimal.
long double binaryToDecimal(string s) {
    int i = 0;
    bool neg = false;

    if (!s.empty() && s[0] == '-') {
        neg = true;
        i++;
    }

    long double ans = 0;
    long double place = 1;
    bool afterDot = false;

    for (; i < (int)s.size(); i++) {
        if (s[i] == '.') {
            afterDot = true;
            continue;
        }

        if (s[i] != '0' && s[i] != '1') {
            throw invalid_argument("Binary input can contain only 0, 1 and one decimal point.");
        }

        if (!afterDot) {
            ans = ans * 2 + (s[i] - '0');
        } else {
            place /= 2;
            ans += (s[i] - '0') * place;
        }
    }

    return neg ? -ans : ans;
}

int main() {
    cout << "1. Decimal floating-point to binary\n";
    cout << "2. Binary to decimal floating-point\n";
    cout << "Enter choice: ";

    int ch;
    cin >> ch;

    if (ch == 1) {
        long double x;
        cout << "Enter a floating-point number: ";
        cin >> x;

        cout << "Binary representation: " << decimalToBinary(x) << '\n';
        cout << "(Fractional part is shown up to 12 binary places.)\n";
    } else if (ch == 2) {
        string s;
        cout << "Enter a binary number (example: 101.101): ";
        cin >> s;

        try {
            cout << setprecision(15) << "Decimal value: " << binaryToDecimal(s) << '\n';
        } catch (const exception &e) {
            cout << "Invalid input: " << e.what() << '\n';
        }
    } else {
        cout << "Invalid choice.\n";
    }

    return 0;
}
