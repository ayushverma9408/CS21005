#include <bits/stdc++.h>
using namespace std;

// Reverse the characters from index i to j (both included).
void rev(string &s, int i, int j) {
    while (i < j) {
        swap(s[i], s[j]);
        i++;
        j--;
    }
}

// Reverse word order by reversing the complete sentence,
// then reversing each word separately.
void reverseWords(string &s) {
    int n = (int)s.size();

    rev(s, 0, n - 1);

    int i = 0;
    while (i < n) {
        // Skip spaces.
        while (i < n && s[i] == ' ') i++;

        int j = i;
        while (j < n && s[j] != ' ') j++;

        rev(s, i, j - 1);
        i = j;
    }
}

int main() {
    string s;

    cout << "Enter a sentence: ";
    getline(cin, s);

    cout << "Enter i and j to reverse a part of the sentence: ";
    int i, j;
    cin >> i >> j;

    if (i >= 0 && j < (int)s.size() && i <= j) {
        string part = s;
        rev(part, i, j);
        cout << "After reversing indices " << i << " to " << j << ": " << part << '\n';
    } else {
        cout << "Invalid indices.\n";
    }

    reverseWords(s);
    cout << "After reversing word order: " << s << '\n';

    return 0;
}

/*
Example:
Input sentence: practice makes perfect
Output word order: perfect makes practice

Time complexity:
- Reversing the full sentence: O(n)
- Reversing each word: total O(n)
Overall: O(n)

Space complexity:
- Reversal operation: O(1) auxiliary
- The string is modified in place.
*/
