#include <bits/stdc++.h>
using namespace std;

class Student {
public:
    int roll;
    string name;
    double marks;

    void input() {
        cout << "Enter roll number: ";
        cin >> roll;
        cout << "Enter name: ";
        getline(cin >> ws, name);
        cout << "Enter marks: ";
        cin >> marks;
    }

    void display() const {
        cout << "\nRoll number: " << roll
             << "\nName       : " << name
             << "\nMarks      : " << marks << '\n';
    }
};

class StudentSystem {
    vector<Student> students;

public:
    void addStudent() {
        Student s;
        s.input();

        for (const Student &x : students) {
            if (x.roll == s.roll) {
                cout << "This roll number already exists.\n";
                return;
            }
        }

        students.push_back(s);
        cout << "Student record saved.\n";
    }

    void searchStudent() const {
        int r;
        cout << "Enter roll number to search: ";
        cin >> r;

        for (const Student &s : students) {
            if (s.roll == r) {
                cout << "Student found:";
                s.display();
                return;
            }
        }

        cout << "Student not found.\n";
    }
};

int main() {
    StudentSystem system;
    int ch;

    do {
        cout << "\n1. Add student\n2. Search student\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: system.addStudent(); break;
            case 2: system.searchStudent(); break;
            case 0: cout << "Exiting student system.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
