#include <bits/stdc++.h>
using namespace std;

class Employee {
public:
    int id;
    string name, designation;
    double salary;

    void input() {
        cout << "Enter employee ID: ";
        cin >> id;
        cout << "Enter name: ";
        getline(cin >> ws, name);
        cout << "Enter designation: ";
        getline(cin, designation);
        cout << "Enter salary: ";
        cin >> salary;
    }

    void display() const {
        cout << "\nEmployee ID : " << id
             << "\nName        : " << name
             << "\nDesignation : " << designation
             << "\nSalary      : " << fixed << setprecision(2) << salary << '\n';
    }
};

class EmployeeSystem {
    vector<Employee> employees;

public:
    void addEmployee() {
        Employee e;
        e.input();

        for (const Employee &x : employees) {
            if (x.id == e.id) {
                cout << "This employee ID already exists.\n";
                return;
            }
        }

        employees.push_back(e);
        cout << "Employee record saved.\n";
    }

    void searchEmployee() const {
        int id;
        cout << "Enter employee ID to search: ";
        cin >> id;

        for (const Employee &e : employees) {
            if (e.id == id) {
                cout << "Employee found:";
                e.display();
                return;
            }
        }

        cout << "Employee not found.\n";
    }
};

int main() {
    EmployeeSystem system;
    int ch;

    do {
        cout << "\n1. Add employee\n2. Search employee\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: system.addEmployee(); break;
            case 2: system.searchEmployee(); break;
            case 0: cout << "Exiting employee system.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
