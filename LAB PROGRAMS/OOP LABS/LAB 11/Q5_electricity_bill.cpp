#include <bits/stdc++.h>
using namespace std;

class MeterReading {
protected:
    int previousReading, currentReading;

public:
    void inputReadings() {
        cout << "Enter previous meter reading: ";
        cin >> previousReading;
        cout << "Enter current meter reading: ";
        cin >> currentReading;
        if (previousReading < 0 || currentReading < previousReading)
            throw invalid_argument("Invalid meter readings.");
    }

    int unitsConsumed() const {
        return currentReading - previousReading;
    }
};

class Tariff {
protected:
    string category;
    double flatRate = 0;

public:
    void inputTariff() {
        cout << "Enter customer category (Domestic/Other): ";
        cin >> category;
        transform(category.begin(), category.end(), category.begin(), ::tolower);
        if (category != "domestic" && category != "other")
            throw invalid_argument("Choose Domestic or Other.");
        if (category == "other") {
            cout << "Enter flat tariff per unit for this category: Rs. ";
            cin >> flatRate;
            if (flatRate < 0)
                throw invalid_argument("Tariff cannot be negative.");
        }
    }
};

class ElectricityBill : public MeterReading, public Tariff {
    const double meterCharge = 50.0;

public:
    void input() {
        inputReadings();
        inputTariff();
    }

    double energyCharge() const {
        int u = unitsConsumed();
        if (category == "other") return u * flatRate;

        double cost = 0;
        int first = min(u, 100);
        cost += first * 3;
        int second = min(max(u - 100, 0), 100);
        cost += second * 5;
        int third = max(u - 200, 0);
        cost += third * 8;
        return cost;
    }

    void display() const {
        cout << fixed << setprecision(2);
        cout << "\n======= ELECTRICITY BILL =======\n";
        cout << "Category         : " << category << '\n';
        cout << "Previous reading : " << previousReading << '\n';
        cout << "Current reading  : " << currentReading << '\n';
        cout << "Units consumed   : " << unitsConsumed() << '\n';
        cout << "Energy charge    : Rs. " << energyCharge() << '\n';
        cout << "Meter charge     : Rs. " << meterCharge << '\n';
        cout << "Total bill       : Rs. " << energyCharge() + meterCharge << '\n';
        cout << "================================\n";
    }
};

int main() {
    try {
        ElectricityBill b;
        b.input();
        b.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}