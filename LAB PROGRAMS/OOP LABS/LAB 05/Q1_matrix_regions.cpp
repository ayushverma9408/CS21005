// Q1: Matrix diagonals and triangular regions
// CS21005 - Object Oriented Programming Laboratory
#include <bits/stdc++.h>
using namespace std;

void printRegion(const vector<vector<int>>& a, string name,
                 function<bool(int, int)> inside) {
    int m = (int)a.size(), n = (int)a[0].size();
    cout << "\n" << name << ":\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (inside(i, j)) cout << setw(5) << a[i][j];
            else cout << setw(5) << ".";
        }
        cout << '\n';
    }
}

int main() {
    int m, n;
    cout << "Enter rows and columns: ";
    cin >> m >> n;

    if (m <= 0 || n <= 0) {
        cout << "Invalid matrix dimensions.\n";
        return 0;
    }

    vector<vector<int>> a(m, vector<int>(n));
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];

    cout << "\nPrincipal diagonal (i == j): ";
    for (int i = 0; i < min(m, n); i++)
        cout << a[i][i] << " ";

    cout << "\nSecondary diagonal (i + j == n - 1): ";
    bool found = false;
    for (int i = 0; i < m; i++) {
        int j = n - 1 - i;
        if (j >= 0 && j < n) {
            cout << a[i][j] << " ";
            found = true;
        }
    }
    if (!found) cout << "No elements";
    cout << '\n';

    // Region conventions:
    // Left-upper  : on/above the secondary diagonal (i + j <= n - 1)
    // Right-upper : on/above the principal diagonal (i <= j)
    // Left-lower  : on/below the principal diagonal (i >= j)
    // Right-lower : on/below the secondary diagonal (i + j >= n - 1)
    // Diagonal boundary elements appear in both adjoining regions.
    printRegion(a, "Left-upper triangular region",
                [n](int i, int j) { return i + j <= n - 1; });

    printRegion(a, "Right-upper triangular region",
                [](int i, int j) { return i <= j; });

    printRegion(a, "Left-lower triangular region",
                [](int i, int j) { return i >= j; });

    printRegion(a, "Right-lower triangular region",
                [n](int i, int j) { return i + j >= n - 1; });

    return 0;
}
