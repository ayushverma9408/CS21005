#include <bits/stdc++.h>
using namespace std;

class Student {
protected:
    int roll;
    string name;
public:
    void inputStudent() {
        cout << "Enter roll number: "; cin >> roll;
        cout << "Enter student name: "; cin >> ws; getline(cin, name);
    }
};

class Examination : public Student {
protected:
    double marks[5];
public:
    void inputMarks() {
        cout << "Enter marks in 5 subjects (out of 100): ";
        for (double &x : marks) cin >> x;
    }
};

class Result : public Examination {
    double total = 0, percentage = 0;
    string grade;
public:
    void input() { inputStudent(); inputMarks(); }
    void calculate() {
        total = accumulate(marks, marks + 5, 0.0);
        percentage = total / 5.0;
        grade = percentage >= 90 ? "A+" : percentage >= 80 ? "A" :
                percentage >= 70 ? "B" : percentage >= 60 ? "C" :
                percentage >= 50 ? "D" : percentage >= 40 ? "E" : "F";
    }
    void display() {
        calculate();
        cout << fixed << setprecision(2) << "\n========== MARKSHEET ==========\n"
             << "Roll number: " << roll << "\nName: " << name << '\n';
        for (int i = 0; i < 5; i++) cout << "Subject " << i + 1 << ": " << marks[i] << "/100\n";
        cout << "Total: " << total << "/500\nPercentage: " << percentage
             << "%\nGrade: " << grade << "\n===============================\n";
    }
};

int main() {
    Result r; r.input(); r.display();
}
