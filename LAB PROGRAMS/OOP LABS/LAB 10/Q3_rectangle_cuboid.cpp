#include <bits/stdc++.h>
using namespace std;

class Rectangle {
protected:
    double len, bre;

public:
    Rectangle(double l, double b) : len(l), bre(b) {}
    double area() const { return len * bre; }
    double perimeter() const { return 2 * (len + bre); }
};

class Cuboid : public Rectangle {
    double h;

public:
    Cuboid(double l, double b, double ht) : Rectangle(l, b), h(ht) {}
    double volume() const { return len * bre * h; }
    double totalSurfaceArea() const { return 2 * (len * bre + bre * h + len * h); }
};

int main() {
    double l, b, h;
    cout << "Enter length, breadth and height: ";
    cin >> l >> b >> h;
    if (l < 0 || b < 0 || h < 0) { cout << "Dimensions cannot be negative.\n"; return 0; }
    Cuboid c(l, b, h);
    cout << fixed << setprecision(2)
         << "Rectangle area: " << c.area()
         << "\nRectangle perimeter: " << c.perimeter()
         << "\nCuboid volume: " << c.volume()
         << "\nCuboid total surface area: " << c.totalSurfaceArea() << '\n';
}
