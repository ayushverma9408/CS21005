// Q3: nth Fibonacci number using matrix exponentiation
// CS21005 - Object Oriented Programming Laboratory
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

struct Mat {
    ull a[2][2] = {};
};

Mat multiply(Mat x, Mat y) {
    Mat z;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            for (int k = 0; k < 2; k++)
                z.a[i][j] += x.a[i][k] * y.a[k][j];
    return z;
}

Mat power(Mat base, unsigned int n) {
    Mat ans;
    ans.a[0][0] = ans.a[1][1] = 1; // Identity matrix

    while (n > 0) {
        if (n & 1) ans = multiply(ans, base);
        base = multiply(base, base);
        n >>= 1;
    }
    return ans;
}

int main() {
    unsigned int n;
    cout << "Enter n (0 to 92): ";
    cin >> n;

    // F(93) fits in unsigned long long, but F(94) does not.
    // The full matrix for exponent n contains F(n+1), so n <= 92.
    if (n > 92) {
        cout << "Please enter n from 0 to 92 for 64-bit unsigned output.\n";
        return 0;
    }

    Mat base;
    base.a[0][0] = 1;
    base.a[0][1] = 1;
    base.a[1][0] = 1;
    base.a[1][1] = 0;

    Mat ans = power(base, n);
    cout << "F(" << n << ") = " << ans.a[0][1] << '\n';
    return 0;
}
