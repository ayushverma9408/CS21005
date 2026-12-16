#include <bits/stdc++.h>
using namespace std;

class Vehicle {
protected:
    string regNo, manufacturer;
    double price;
public:
    Vehicle(string r, string m, double p) : regNo(r), manufacturer(m), price(p) {}
};

class Car : public Vehicle {
protected:
    int seats;
    double mileage;
public:
    Car(string r, string m, double p, int s, double mil)
        : Vehicle(r, m, p), seats(s), mileage(mil) {}
};

class ElectricCar : public Car {
    double battery, consumption;
public:
    ElectricCar(string r, string m, double p, int s, double mil, double b, double c)
        : Car(r, m, p, s, mil), battery(b), consumption(c) {}
    double range() const { return consumption > 0 ? 100.0 * battery / consumption : -1; }
    void display() const {
        cout << fixed << setprecision(2) << "Registration: " << regNo
             << "\nManufacturer: " << manufacturer << "\nPrice: Rs. " << price
             << "\nSeating capacity: " << seats << "\nMileage: " << mileage
             << "\nBattery capacity: " << battery << " kWh\nConsumption: "
             << consumption << " kWh/100 km\n";
        if (range() < 0) cout << "Estimated range: unavailable (consumption must be positive)\n";
        else cout << "Estimated range: " << range() << " km\n";
    }
};

int main() {
    string reg, maker; double price, mileage, battery, use; int seats;
    cout << "Enter registration, manufacturer, price: ";
    cin >> reg >> ws; getline(cin, maker); cin >> price;
    cout << "Enter seating capacity and mileage: "; cin >> seats >> mileage;
    cout << "Enter battery capacity (kWh) and consumption (kWh/100 km): ";
    cin >> battery >> use;
    if (price < 0 || seats < 0 || mileage < 0 || battery < 0 || use < 0) {
        cout << "Invalid vehicle data.\n"; return 0;
    }
    ElectricCar e(reg, maker, price, seats, mileage, battery, use);
    e.display();
}
