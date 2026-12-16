#include <bits/stdc++.h>
using namespace std;

class Employee {
protected:
    int id;
    string name;
    double income;

public:
    void input() {
        cout << "Enter employee ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter employee name: ";
        getline(cin, name);
        cout << "Enter annual taxable income (Rs.): ";
        cin >> income;
        if (income < 0)
            throw invalid_argument("Taxable income cannot be negative.");
    }
};

class IncomeTax : public Employee {
public:
    double calculateTax() const {
        const double limit[] = {400000, 800000, 1200000, 1600000,
                                2000000, 2400000};
        const double rate[] = {0.00, 0.05, 0.10, 0.15, 0.20, 0.25, 0.30};

        double tax = 0, lower = 0;
        for (int i = 0; i < 6; i++) {
            double taxableInSlab = max(0.0, min(income, limit[i]) - lower);
            tax += taxableInSlab * rate[i];
            lower = limit[i];
            if (income <= limit[i]) return tax;
        }
        tax += max(0.0, income - lower) * rate[6];
        return tax;
    }

    void display() const {
        cout << fixed << setprecision(2);
        cout << "\n======= INCOME TAX DETAILS =======\n";
        cout << "Employee ID          : " << id << '\n';
        cout << "Employee name        : " << name << '\n';
        cout << "Annual taxable income: Rs. " << income << '\n';
        cout << "Income tax payable   : Rs. " << calculateTax() << '\n';
        cout << "==================================\n";
    }
};

int main() {
    try {
        IncomeTax e;
        e.input();
        e.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}