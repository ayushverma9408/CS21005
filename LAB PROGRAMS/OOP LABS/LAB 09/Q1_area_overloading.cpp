#include <bits/stdc++.h>
using namespace std;

const double PI = acos(-1.0);

double area(int side) {
    return 1.0 * side * side;
}

long long area(int length, int breadth) {
    return 1LL * length * breadth;
}

double area(double radius) {
    return PI * radius * radius;
}

double area(double base, double height) {
    return 0.5 * base * height;
}

int main() {
    int side, length, breadth;
    double radius, base, height;

    cout << "Enter square side: ";
    cin >> side;
    cout << "Enter rectangle length and breadth: ";
    cin >> length >> breadth;
    cout << "Enter circle radius: ";
    cin >> radius;
    cout << "Enter triangle base and height: ";
    cin >> base >> height;

    if (side < 0 || length < 0 || breadth < 0 || radius < 0 ||
        base < 0 || height < 0) {
        cout << "Dimensions cannot be negative.\n";
        return 0;
    }

    cout << fixed << setprecision(2);
    cout << "Square area: " << area(side) << '\n';
    cout << "Rectangle area: " << area(length, breadth) << '\n';
    cout << "Circle area: " << area(radius) << '\n';
    cout << "Triangle area: " << area(base, height) << '\n';
    return 0;
}
