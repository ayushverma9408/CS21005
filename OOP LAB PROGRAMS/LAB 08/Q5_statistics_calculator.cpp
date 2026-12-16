#include <bits/stdc++.h>
using namespace std;

class Statistics {
    vector<double> a;

public:
    Statistics(const vector<double> &v) : a(v) {}

    double mean() const {
        return accumulate(a.begin(), a.end(), 0.0) / a.size();
    }

    double median() const {
        vector<double> b = a;
        sort(b.begin(), b.end());
        int n = (int)b.size();
        if (n % 2) return b[n / 2];
        return (b[n / 2 - 1] + b[n / 2]) / 2.0;
    }

    // Population variance: divide the squared-deviation sum by n.
    double variance() const {
        double m = mean(), sum = 0;
        for (double x : a) sum += (x - m) * (x - m);
        return sum / a.size();
    }

    double standardDeviation() const {
        return sqrt(variance());
    }

    double minimum() const {
        return *min_element(a.begin(), a.end());
    }

    double maximum() const {
        return *max_element(a.begin(), a.end());
    }

    void display() const {
        if (a.empty()) { cout << "No data available.\n"; return; }
        cout << fixed << setprecision(2);
        cout << "Mean: " << mean() << '\n';
        cout << "Median: " << median() << '\n';
        cout << "Population variance: " << variance() << '\n';
        cout << "Standard deviation: " << standardDeviation() << '\n';
        cout << "Minimum: " << minimum() << '\n';
        cout << "Maximum: " << maximum() << '\n';
    }
};

int main() {
    int n;
    cout << "How many numbers? ";
    cin >> n;
    if (n <= 0) {
        cout << "Enter at least one number.\n";
        return 0;
    }

    vector<double> v(n);
    cout << "Enter " << n << " numbers: ";
    for (double &x : v) cin >> x;

    Statistics st(v);
    st.display();
    return 0;
}
