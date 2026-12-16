#include <bits/stdc++.h>
using namespace std;

class Result {
    int roll;
    string name;
    int marks[5];

public:
    Result(int r, string n, const int m[5]) : roll(r), name(n) {
        for (int i = 0; i < 5; i++) marks[i] = m[i];
    }

    inline int total() const {
        int sum = 0;
        for (int x : marks) sum += x;
        return sum;
    }

    inline double percentage() const {
        return total() / 5.0; // Each subject is assumed to be out of 100.
    }

    inline string grade() const {
        double p = percentage();
        if (p >= 90) return "A+";
        if (p >= 80) return "A";
        if (p >= 70) return "B";
        if (p >= 60) return "C";
        if (p >= 50) return "D";
        if (p >= 40) return "E";
        return "F";
    }

    void display() const {
        cout << "\nRoll: " << roll << "\nName: " << name << "\nMarks: ";
        for (int x : marks) cout << x << ' ';
        cout << "\nTotal: " << total() << "/500"
             << "\nPercentage: " << fixed << setprecision(2) << percentage() << "%"
             << "\nGrade: " << grade() << '\n';
    }

    double getPercentage() const { return percentage(); }
};

int main() {
    vector<Result> results;
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int roll, m[5];
        string name;

        cout << "\nRoll number: ";
        cin >> roll;
        cout << "Name: ";
        getline(cin >> ws, name);
        cout << "Enter marks in 5 subjects (each out of 100): ";
        for (int j = 0; j < 5; j++) cin >> m[j];

        results.emplace_back(roll, name, m);
    }

    if (results.empty()) {
        cout << "No results available.\n";
        return 0;
    }

    const Result *best = &results[0];
    for (const auto &r : results)
        if (r.getPercentage() > best->getPercentage())
            best = &r;

    cout << "\n--- Highest percentage ---\n";
    best->display();
    return 0;
}
