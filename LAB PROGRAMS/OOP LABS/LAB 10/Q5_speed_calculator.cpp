#include <bits/stdc++.h>
using namespace std;

class Distance {
protected:
    double km;
public:
    void inputDistance() {
        cout << "Enter distance in kilometres: ";
        cin >> km;
    }
};

class Time {
protected:
    int h, m, s;
public:
    void inputTime() {
        cout << "Enter travel time (hours minutes seconds): ";
        cin >> h >> m >> s;
    }
};

class Speed : public Distance, public Time {
public:
    void calculate() const {
        if (km < 0 || h < 0 || m < 0 || m >= 60 || s < 0 || s >= 60) {
            cout << "Invalid distance or time.\n"; return;
        }
        double hours = h + m / 60.0 + s / 3600.0;
        if (hours == 0) { cout << "Speed is undefined for zero travel time.\n"; return; }
        double kmph = km / hours;
        cout << fixed << setprecision(3) << "Travel time: " << hours
             << " hours\nAverage speed: " << kmph << " km/h\n"
             << "Average speed: " << kmph / 3.6 << " m/s\n";
    }
};

int main() {
    Speed x; x.inputDistance(); x.inputTime(); x.calculate();
}
