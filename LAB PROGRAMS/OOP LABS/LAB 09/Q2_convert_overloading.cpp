#include <bits/stdc++.h>
using namespace std;

// Binary string -> decimal.
long long convert(const string &bin) {
    if (bin.empty()) throw invalid_argument("Binary string cannot be empty.");
    long long val = 0;
    for (char c : bin) {
        if (c != '0' && c != '1')
            throw invalid_argument("Binary string must contain only 0 and 1.");
        if (val > (LLONG_MAX - (c - '0')) / 2)
            throw overflow_error("Value is too large for long long.");
        val = val * 2 + (c - '0');
    }
    return val;
}

// Binary array (each element 0 or 1) -> hexadecimal string.
string convert(const int bits[], int n) {
    if (n <= 0) throw invalid_argument("Array length must be positive.");
    long long val = 0;
    for (int i = 0; i < n; i++) {
        if (bits[i] != 0 && bits[i] != 1)
            throw invalid_argument("Every array element must be 0 or 1.");
        if (val > (LLONG_MAX - bits[i]) / 2)
            throw overflow_error("Binary array is too large.");
        val = val * 2 + bits[i];
    }
    stringstream ss;
    ss << uppercase << hex << val;
    return ss.str();
}

// Decimal integer -> hexadecimal string.
string convert(int num) {
    stringstream ss;
    ss << uppercase << hex << num;
    return ss.str();
}

int main() {
    try {
        string bin;
        cout << "Enter binary string: ";
        cin >> bin;
        cout << "Decimal: " << convert(bin) << '\n';

        int n;
        cout << "Enter number of bits in binary array: ";
        cin >> n;
        if (n <= 0 || n > 62) {
            cout << "Array length must be from 1 to 62.\n";
            return 0;
        }
        vector<int> bits(n);
        cout << "Enter bits (0 or 1): ";
        for (int &x : bits) cin >> x;
        cout << "Hexadecimal: " << convert(bits.data(), n) << '\n';

        int num;
        cout << "Enter decimal integer: ";
        cin >> num;
        cout << "Hexadecimal: " << convert(num) << '\n';
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}
