#include <bits/stdc++.h>
using namespace std;

// Add two non-negative integers represented as digit strings.
string addLargeNumbers(string a, string b) {
    int i = (int)a.size() - 1;
    int j = (int)b.size() - 1;
    int carry = 0;

    string ans;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;

        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';

        ans += char('0' + sum % 10);
        carry = sum / 10;
    }

    reverse(ans.begin(), ans.end());

    // Remove leading zeroes, but keep one zero for the value zero.
    int pos = 0;
    while (pos + 1 < (int)ans.size() && ans[pos] == '0') pos++;
    return ans.substr(pos);
}

bool isDigits(const string &s) {
    if (s.empty()) return false;

    for (char c : s) {
        if (!isdigit((unsigned char)c)) return false;
    }

    return true;
}

int main() {
    string a, b;

    cout << "Enter first large non-negative integer: ";
    cin >> a;

    cout << "Enter second large non-negative integer: ";
    cin >> b;

    if (!isDigits(a) || !isDigits(b)) {
        cout << "Please enter digits only.\n";
        return 0;
    }

    cout << "Sum = " << addLargeNumbers(a, b) << '\n';
    return 0;
}

/*
Time complexity: O(max(m, n)), where m and n are input lengths.
Space complexity: O(max(m, n)) for the result string.
*/
