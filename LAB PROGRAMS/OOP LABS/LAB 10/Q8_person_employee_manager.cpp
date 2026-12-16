#include <bits/stdc++.h>
using namespace std;

class Person {
protected:
    string name, address;
    int age;
public:
    Person(string n, int a, string ad) : name(n), address(ad), age(a) {}
};

class Employee : public Person {
protected:
    int id;
    string department;
    double basic;
public:
    Employee(string n, int a, string ad, int i, string dep, double b)
        : Person(n, a, ad), id(i), department(dep), basic(b) {}
};

class Manager : public Employee {
    double bonus;
    int supervised;
public:
    Manager(string n, int a, string ad, int i, string dep, double b, double bp, int count)
        : Employee(n, a, ad, i, dep, b), bonus(bp), supervised(count) {}
    double totalSalary() const { return basic * (1 + bonus / 100.0); }
    void display() const {
        cout << fixed << setprecision(2) << "Name: " << name << "\nAge: " << age
             << "\nAddress: " << address << "\nEmployee ID: " << id
             << "\nDepartment: " << department << "\nBasic salary: Rs. " << basic
             << "\nBonus: " << bonus << "%\nEmployees supervised: " << supervised
             << "\nTotal salary: Rs. " << totalSalary() << '\n';
    }
};

int main() {
    string n, ad, dep; int age, id, count; double basic, bp;
    cout << "Enter name: "; getline(cin, n);
    cout << "Enter age and address: "; cin >> age >> ws; getline(cin, ad);
    cout << "Enter employee ID and department: "; cin >> id >> ws; getline(cin, dep);
    cout << "Enter basic salary, bonus percentage and team size: ";
    cin >> basic >> bp >> count;
    if (age < 0 || basic < 0 || bp < 0 || count < 0) {
        cout << "Invalid input.\n"; return 0;
    }
    Manager m(n, age, ad, id, dep, basic, bp, count);
    m.display();
}
