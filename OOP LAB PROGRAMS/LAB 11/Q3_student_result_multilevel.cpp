#include <bits/stdc++.h>
using namespace std;

class Student {
protected:
    int roll;
    string name, dept;

public:
    void inputStudent() {
        cout << "Enter roll number: ";
        cin >> roll;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter student name: ";
        getline(cin, name);
        cout << "Enter department: ";
        getline(cin, dept);
    }
};

class Examination : public Student {
protected:
    double marks[5];

public:
    void inputMarks() {
        inputStudent();
        cout << "Enter marks in five subjects (each out of 100):\n";
        for (int i = 0; i < 5; i++) {
            cout << "Subject " << i + 1 << ": ";
            cin >> marks[i];
            if (marks[i] < 0 || marks[i] > 100)
                throw invalid_argument("Each mark must be between 0 and 100.");
        }
    }
};

class Result : public Examination {
    double total = 0, percentage = 0;
    bool passed = true;
    string grade;

public:
    void calculate() {
        total = 0;
        passed = true;
        for (double x : marks) {
            total += x;
            if (x < 40) passed = false;
        }
        percentage = total / 5.0;

        if (!passed) grade = "F";
        else if (percentage >= 90) grade = "A+";
        else if (percentage >= 80) grade = "A";
        else if (percentage >= 70) grade = "B";
        else if (percentage >= 60) grade = "C";
        else if (percentage >= 40) grade = "D";
        else grade = "F";
    }

    void display() const {
        cout << fixed << setprecision(2);
        cout << "\n========== MARKSHEET ==========\n";
        cout << "Roll number : " << roll << '\n';
        cout << "Name        : " << name << '\n';
        cout << "Department  : " << dept << '\n';
        for (int i = 0; i < 5; i++)
            cout << "Subject " << i + 1 << "  : " << marks[i] << "/100\n";
        cout << "Total       : " << total << "/500\n";
        cout << "Percentage  : " << percentage << "%\n";
        cout << "Grade       : " << grade << '\n';
        cout << "Status      : " << (passed ? "PASS" : "FAIL") << '\n';
        cout << "===============================\n";
    }
};

int main() {
    try {
        Result r;
        r.inputMarks();
        r.calculate();
        r.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}