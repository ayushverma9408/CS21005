#include <bits/stdc++.h>
using namespace std;

class Vehicle {
protected:
    string regNo, model;
    int days;

public:
    Vehicle(string r, string m, int d) : regNo(r), model(m), days(d) {}
    virtual double calculateRent() const = 0;

    virtual void display() const {
        cout << "Registration: " << regNo << "\nModel: " << model
             << "\nDays: " << days << '\n';
    }

    virtual ~Vehicle() = default;
};

class Car : public Vehicle {
public:
    using Vehicle::Vehicle;
    double calculateRent() const override {
        double amount = 2000.0 * days;
        return days > 7 ? amount * 0.90 : amount;
    }
};

class Bike : public Vehicle {
public:
    using Vehicle::Vehicle;
    double calculateRent() const override {
        double amount = 500.0 * days;
        return days > 7 ? amount * 0.90 : amount;
    }
};

class Bus : public Vehicle {
public:
    using Vehicle::Vehicle;
    double calculateRent() const override {
        double amount = 5000.0 * days;
        return days > 7 ? amount * 0.90 : amount;
    }
};

int main() {
    try {
        int n;
        cout << "Enter number of rentals (1 to 50): ";
        cin >> n;
        if (n < 1 || n > 50) throw invalid_argument("Invalid number of rentals.");

        vector<Vehicle*> v;
        for (int i = 0; i < n; i++) {
            int type, days;
            string reg, model;
            cout << "\nRental " << i + 1 << " (1-Car, 2-Bike, 3-Bus): ";
            cin >> type;
            cout << "Registration number: ";
            cin >> reg;
            cout << "Model: ";
            cin >> ws;
            getline(cin, model);
            cout << "Rental days: ";
            cin >> days;
            if (days <= 0) throw invalid_argument("Rental duration must be positive.");

            if (type == 1) v.push_back(new Car(reg, model, days));
            else if (type == 2) v.push_back(new Bike(reg, model, days));
            else if (type == 3) v.push_back(new Bus(reg, model, days));
            else throw invalid_argument("Invalid vehicle type.");
        }

        cout << fixed << setprecision(2);
        cout << "\n======= RENTAL SUMMARY =======\n";
        for (Vehicle *p : v) {
            p->display();
            cout << "Rent payable: Rs. " << p->calculateRent() << "\n\n";
        }
        for (Vehicle *p : v) delete p;
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}