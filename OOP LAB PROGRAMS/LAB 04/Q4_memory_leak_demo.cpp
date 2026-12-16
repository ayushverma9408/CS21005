#include <bits/stdc++.h>
using namespace std;

int main() {
    // Allocate memory dynamically.
    int *p = new int[5];

    for (int i = 0; i < 5; i++) {
        p[i] = (i + 1) * 10;
    }

    cout << "Dynamically allocated values: ";
    for (int i = 0; i < 5; i++) {
        cout << p[i] << ' ';
    }
    cout << '\n';

    // DEMONSTRATION ONLY:
    // We intentionally do not call delete[] p here.
    // The allocated block is not released by this program before it exits.
    // In a real program, always release it using delete[] p,
    // or prefer vector<int> so memory is managed automatically.

    cout << "The allocated array was intentionally not released (memory leak demo).\n";

    return 0;
}

/*
A memory leak occurs when dynamically allocated memory is no longer
reachable by the program but has not been released.

Correct cleanup in normal code:
    delete[] p;

This is a tiny, one-time demonstration. The operating system reclaims
the process memory when the program terminates.
*/
