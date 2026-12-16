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
        cout << "Enter name: ";
        getline(cin, name);
        cout << "Enter department: ";
        getline(cin, dept);
    }

    void displayStudent() const {
        cout << "Roll number: " << roll << "\nName: " << name
             << "\nDepartment: " << dept << '\n';
    }
};

class Academic : virtual public Student {
protected:
    double academic;

public:
    void inputAcademic() {
        cout << "Enter academic score (0 to 100): ";
        cin >> academic;
        if (academic < 0 || academic > 100)
            throw invalid_argument("Academic score must be from 0 to 100.");
    }
};

class Sports : virtual public Student {
protected:
    double sports;

public:
    void inputSports() {
        cout << "Enter sports score (0 to 100): ";
        cin >> sports;
        if (sports < 0 || sports > 100)
            throw invalid_argument("Sports score must be from 0 to 100.");
    }
};

class Result : public Academic, public Sports {
public:
    void input() {
        inputStudent();
        inputAcademic();
        inputSports();
    }

    double finalScore() const {
        return 0.8 * academic + 0.2 * sports;
    }

    void display() const {
        cout << fixed << setprecision(2);
        cout << "\n===== ACADEMIC PERFORMANCE =====\n";
        displayStudent();
        cout << "Academic score: " << academic << "/100\n";
        cout << "Sports score  : " << sports << "/100\n";
        cout << "Final score   : " << finalScore() << "/100\n";
        cout << "================================\n";
    }
};

int main() {
    try {
        Result r;
        r.input();
        r.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}