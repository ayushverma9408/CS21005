#include <bits/stdc++.h>
using namespace std;

class Employee {
protected:
    int id;
    string name;
    double basic;

public:
    Employee(int i, string n, double b) : id(i), name(n), basic(b) {}
};

class Salary : public Employee {
    double hra, da, pf, gross, net;

public:
    Salary(int i, string n, double b) : Employee(i, n, b) {
        hra = 0.20 * basic;
        da = 0.15 * basic;
        pf = 0.12 * basic;
        gross = basic + hra + da;
        net = gross - pf;
    }

    void displaySlip() const {
        cout << fixed << setprecision(2);
        cout << "\n========== SALARY SLIP ==========\n"
             << "Employee ID : " << id << "\nName        : " << name
             << "\nBasic       : Rs. " << basic << "\nHRA (20%)   : Rs. " << hra
             << "\nDA (15%)    : Rs. " << da << "\nPF (12%)    : Rs. " << pf
             << "\nGross       : Rs. " << gross << "\nNet Salary  : Rs. " << net
             << "\n=================================\n";
    }
};

int main() {
    int id; string name; double basic;
    cout << "Enter employee ID, name and basic salary: ";
    cin >> id >> ws; getline(cin, name); cin >> basic;
    if (basic < 0) { cout << "Basic salary cannot be negative.\n"; return 0; }
    Salary s(id, name, basic);
    s.displaySlip();
}
