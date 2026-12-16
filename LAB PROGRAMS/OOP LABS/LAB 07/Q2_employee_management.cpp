#include <bits/stdc++.h>
using namespace std;

class Employee {
    int id;
    string name;
    double salary;

    static int nextId;

public:
    Employee(string n, double s) : id(nextId++), name(n), salary(s) {}

    int getId() const { return id; }

    void display() const {
        cout << "\nEmployee ID: " << id
             << "\nName: " << name
             << "\nSalary: " << fixed << setprecision(2) << salary << '\n';
    }

    ~Employee() {
        cout << "Employee object " << id << " destroyed.\n";
    }
};

int Employee::nextId = 1001;

int main() {
    vector<Employee> employees;
    int n;

    cout << "Enter number of employees: ";
    cin >> n;

    // Reserve space so vector growth does not move existing objects.
    employees.reserve(n);

    for (int i = 0; i < n; i++) {
        string name;
        double salary;

        cout << "\nEnter employee name: ";
        getline(cin >> ws, name);
        cout << "Enter salary: ";
        cin >> salary;

        employees.emplace_back(name, salary);
    }

    int id;
    cout << "\nEnter employee ID to search: ";
    cin >> id;

    bool found = false;
    for (const auto &e : employees) {
        if (e.getId() == id) {
            e.display();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Employee not found.\n";

    cout << "\nEmployee objects will be destroyed when the vector goes out of scope.\n";
    return 0;
}
