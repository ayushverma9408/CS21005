#include <bits/stdc++.h>
using namespace std;

// (a) Find string length without strlen().
int myLength(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// (b) Copy source into destination without strcpy().
// Destination must have enough space.
void myCopy(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// (c) Append source to destination without strcat().
// Destination must have enough space for both strings and '\0'.
void myConcat(char dest[], const char src[]) {
    int i = myLength(dest);
    int j = 0;

    while (src[j] != '\0') {
        dest[i++] = src[j++];
    }
    dest[i] = '\0';
}

// (d) Compare two strings without strcmp().
// Returns 0 if equal, negative if a < b, positive if a > b.
int myCompare(const char a[], const char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return (unsigned char)a[i] - (unsigned char)b[i];
        }
        i++;
    }

    return (unsigned char)a[i] - (unsigned char)b[i];
}

int main() {
    char a[500], b[500], copied[500], joined[1000];

    cout << "Enter first string (no spaces): ";
    cin >> a;

    cout << "Enter second string (no spaces): ";
    cin >> b;

    cout << "Length of first string = " << myLength(a) << '\n';

    myCopy(copied, a);
    cout << "Copied string = " << copied << '\n';

    myCopy(joined, a);
    myConcat(joined, b);
    cout << "Concatenated string = " << joined << '\n';

    int cmp = myCompare(a, b);
    if (cmp == 0) cout << "Both strings are equal.\n";
    else if (cmp < 0) cout << "First string is lexicographically smaller.\n";
    else cout << "First string is lexicographically greater.\n";

    return 0;
}

/*
Time complexity:
- Length: O(n)
- Copy: O(n)
- Concatenation: O(n + m)
- Compare: O(min(n, m)) in the common-prefix case; O(max(n, m)) upper bound.

Space complexity: O(1) auxiliary space; destination arrays are fixed buffers.
*/
