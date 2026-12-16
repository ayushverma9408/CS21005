#include <bits/stdc++.h>
using namespace std;

void populate(int arr[], int n, int mn, int mx) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(mn, mx);

    for (int i = 0; i < n; i++) {
        arr[i] = dist(gen);
    }
}

// Reverse the part of the array from index i to index j (both included).
void rev(int arr[], int n, int i, int j) {
    if (i < 0 || j >= n || i > j) return;

    while (i < j) {
        swap(arr[i], arr[j]);
        i++;
        j--;
    }
}

int main() {
    int n, k, mn, mx;

    cout << "Enter n and k: ";
    cin >> n >> k;

    if (n <= 0 || k <= 0) {
        cout << "n and k must be positive.\n";
        return 0;
    }

    cout << "Enter minimum and maximum random values: ";
    cin >> mn >> mx;

    if (mn > mx) {
        cout << "Minimum cannot be greater than maximum.\n";
        return 0;
    }

    vector<int> a(n);
    populate(a.data(), n, mn, mx);

    cout << "Original array: ";
    for (int x : a) cout << x << ' ';
    cout << '\n';

    // Reverse each group. The last smaller group is also reversed.
    for (int i = 0; i < n; i += k) {
        int j = min(i + k - 1, n - 1);
        rev(a.data(), n, i, j);
    }

    cout << "After reversing groups of " << k << ": ";
    for (int x : a) cout << x << ' ';
    cout << '\n';

    return 0;
}

/*
Example from the lab sheet:
n = 22, k = 5
Input : 1 2 3 4 5 | 6 7 8 9 10 | 11 12 13 14 15 | 16 17 18 19 20 | 21 22
Output: 5 4 3 2 1 | 10 9 8 7 6 | 15 14 13 12 11 | 20 19 18 17 16 | 22 21

Time complexity:
Each element participates in one reversal: O(n).
Space complexity:
O(1) auxiliary space (the array itself uses O(n)).
*/
