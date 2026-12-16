#include <bits/stdc++.h>
using namespace std;

// Fill the array with random integers in the inclusive range [mn, mx].
void populate(int arr[], int n, int mn, int mx) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(mn, mx);

    for (int i = 0; i < n; i++) {
        arr[i] = dist(gen);
    }
}

int main() {
    int n, mn, mx;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "Array size must be positive.\n";
        return 0;
    }

    cout << "Enter minimum and maximum values: ";
    cin >> mn >> mx;

    if (mn > mx) {
        cout << "Minimum cannot be greater than maximum.\n";
        return 0;
    }

    vector<int> a(n);
    populate(a.data(), n, mn, mx);

    cout << "Generated array: ";
    for (int x : a) cout << x << ' ';
    cout << '\n';

    long double sum = 0;
    for (int x : a) sum += x;

    long double mean = sum / n;

    long double sqSum = 0;
    for (int x : a) {
        long double d = x - mean;
        sqSum += d * d;
    }

    long double variance = sqSum / n;
    long double sd = sqrtl(variance);

    cout << fixed << setprecision(4);
    cout << "Mean = " << mean << '\n';
    cout << "Variance = " << variance << '\n';
    cout << "Standard deviation = " << sd << '\n';

    return 0;
}

/*
Time complexity:
- populate(): O(n)
- Mean calculation: O(n)
- Variance calculation: O(n)
- Standard deviation: O(1) for one square-root operation
Overall: O(n)

Space complexity:
- Array stores n elements: O(n)
- A fixed number of variables: O(1)
Overall: O(n), including the array; O(1) auxiliary space.
*/
