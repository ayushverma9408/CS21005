#include <bits/stdc++.h>
using namespace std;

class Student {
protected:
    int roll;
    string name, dept;
    double cgpa;

public:
    void inputStudent() {
        cout << "Enter roll number: ";
        cin >> roll;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter name: ";
        getline(cin, name);
        cout << "Enter department: ";
        getline(cin, dept);
        cout << "Enter CGPA (0 to 10): ";
        cin >> cgpa;
        if (cgpa < 0 || cgpa > 10)
            throw invalid_argument("CGPA must be between 0 and 10.");
    }
};

class ScholarshipStudent : public Student {
    double fee;

public:
    void input() {
        inputStudent();
        cout << "Enter annual tuition fee: Rs. ";
        cin >> fee;
        if (fee < 0)
            throw invalid_argument("Tuition fee cannot be negative.");
    }

    double scholarshipRate() const {
        if (cgpa >= 9.0) return 100;
        if (cgpa >= 8.0) return 50;
        if (cgpa >= 7.0) return 25;
        return 0;
    }

    double scholarshipAmount() const {
        return fee * scholarshipRate() / 100.0;
    }

    double remainingFee() const {
        return fee - scholarshipAmount();
    }

    void display() const {
        cout << fixed << setprecision(2);
        cout << "\n--- SCHOLARSHIP DETAILS ---\n";
        cout << "Roll number       : " << roll << '\n';
        cout << "Name              : " << name << '\n';
        cout << "Department        : " << dept << '\n';
        cout << "CGPA              : " << cgpa << '\n';
        cout << "Annual tuition fee: Rs. " << fee << '\n';
        cout << "Scholarship rate  : " << scholarshipRate() << "%\n";
        cout << "Scholarship amount: Rs. " << scholarshipAmount() << '\n';
        cout << "Remaining fee     : Rs. " << remainingFee() << '\n';
    }
};

int main() {
    try {
        ScholarshipStudent s;
        s.input();
        s.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}