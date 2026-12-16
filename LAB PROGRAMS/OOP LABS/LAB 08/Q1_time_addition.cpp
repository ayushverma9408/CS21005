#include <bits/stdc++.h>
using namespace std;

class Time {
    int h, m, s;

public:
    Time(int hh = 0, int mm = 0, int ss = 0) {
        h = hh;
        m = mm;
        s = ss;
    }

    Time add(Time t) const {
        int sec = s + t.s;
        int min = m + t.m + sec / 60;
        int hour = h + t.h + min / 60;

        sec %= 60;
        min %= 60;

        return Time(hour, min, sec);
    }

    void display() const {
        cout << setfill('0') << setw(2) << h << ":"
             << setw(2) << m << ":" << setw(2) << s
             << setfill(' ') << '\n';
    }
};

int main() {
    int h1, m1, s1, h2, m2, s2;

    cout << "Enter first time (hours minutes seconds): ";
    cin >> h1 >> m1 >> s1;
    cout << "Enter second time (hours minutes seconds): ";
    cin >> h2 >> m2 >> s2;

    if (h1 < 0 || h2 < 0 || m1 < 0 || m1 >= 60 ||
        m2 < 0 || m2 >= 60 || s1 < 0 || s1 >= 60 ||
        s2 < 0 || s2 >= 60) {
        cout << "Invalid time. Minutes and seconds must be from 0 to 59.\n";
        return 0;
    }

    Time a(h1, m1, s1), b(h2, m2, s2);
    Time c = a.add(b);

    cout << "Sum of times: ";
    c.display();

    return 0;
}
