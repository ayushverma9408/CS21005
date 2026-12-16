#include <bits/stdc++.h>
using namespace std;

unsigned long long compute(int n) {
    if (n < 0 || n > 20)
        throw out_of_range("Factorial is supported for integers from 0 to 20.");
    unsigned long long ans = 1;
    for (int i = 2; i <= n; i++) ans *= i;
    return ans;
}

double compute(double x) {
    if (x < 0) throw domain_error("Square root of a negative number is not real.");
    return sqrt(x);
}

bool compute(char c) {
    c = (char)tolower((unsigned char)c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

bool compute(const string &s) {
    string t;
    for (unsigned char c : s)
        if (isalnum(c)) t += (char)tolower(c);
    string rev = t;
    reverse(rev.begin(), rev.end());
    return t == rev;
}

int main() {
    int n;
    double x;
    char c;
    string s;

    cout << "Enter integer for factorial (0 to 20): ";
    cin >> n;
    cout << "Factorial: " << compute(n) << '\n';

    cout << "Enter floating-point number for square root: ";
    cin >> x;
    try {
        cout << "Square root: " << compute(x) << '\n';
    } catch (const exception &e) {
        cout << e.what() << '\n';
    }

    cout << "Enter a character: ";
    cin >> c;
    cout << (compute(c) ? "Vowel" : "Not a vowel") << '\n';

    cout << "Enter a string: ";
    getline(cin >> ws, s);
    cout << (compute(s) ? "Palindrome" : "Not a palindrome") << '\n';
    return 0;
}
