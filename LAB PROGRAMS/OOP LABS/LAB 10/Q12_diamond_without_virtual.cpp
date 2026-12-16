#include <bits/stdc++.h>
using namespace std;

class Person {
protected:
    string name;
    int age;
public:
    Person(string n = "", int a = 0) : name(n), age(a) {}
};

class Student : public Person {
    int roll;
public:
    Student(string n, int a, int r) : Person(n, a), roll(r) {}
    void showStudentPerson() const {
        cout << "Student path -> Name: " << name << ", Age: " << age
             << ", Roll: " << roll << '\n';
    }
};

class Employee : public Person {
    int empId;
public:
    Employee(string n, int a, int id) : Person(n, a), empId(id) {}
    void showEmployeePerson() const {
        cout << "Employee path -> Name: " << name << ", Age: " << age
             << ", Employee ID: " << empId << '\n';
    }
};

class TeachingAssistant : public Student, public Employee {
    int hours;
public:
    TeachingAssistant(string sn, int sa, int r,
                      string en, int ea, int id, int h)
        : Student(sn, sa, r), Employee(en, ea, id), hours(h) {}

    void display() const {
        // Both paths contain their own independent Person subobject.
        Student::showStudentPerson();
        Employee::showEmployeePerson();
        cout << "Teaching hours: " << hours << '\n';
    }

    void demonstrateAmbiguityResolution() const {
        cout << "Qualified Student name: " << Student::name << '\n';
        cout << "Qualified Employee name: " << Employee::name << '\n';
    }
};

int main() {
    TeachingAssistant ta("Asha", 21, 42, "Rahul", 35, 9001, 8);
    ta.display();
    cout << "\nQualified access resolves the duplicate Person members:\n";
    ta.demonstrateAmbiguityResolution();
}
