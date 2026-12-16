#include <bits/stdc++.h>
using namespace std;

class Student {
    int roll;
    string name;
    double marks;

    static int totalStudents;

public:
    Student(int r, string n, double m) : roll(r), name(n), marks(m) {
        totalStudents++;
    }

    inline double percentage() const {
        return marks; // Marks are assumed to be out of 100.
    }

    void display() const {
        cout << "Roll: " << roll << "\nName: " << name
             << "\nMarks: " << marks
             << "\nPercentage: " << percentage() << "%\n";
    }

    static int getTotalStudents() {
        return totalStudents;
    }
};

int Student::totalStudents = 0;

int main() {
    vector<Student> students;
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int r;
        double m;
        string name;

        cout << "\nStudent " << i + 1 << '\n';
        cout << "Enter roll number: ";
        cin >> r;
        cout << "Enter name: ";
        getline(cin >> ws, name);
        cout << "Enter marks (out of 100): ";
        cin >> m;

        students.emplace_back(r, name, m);
    }

    if (students.empty()) {
        cout << "No student records.\n";
        return 0;
    }

    const Student *best = &students[0];
    for (const auto &s : students) {
        if (s.percentage() > best->percentage())
            best = &s;
    }

    cout << "\n--- Student with highest percentage ---\n";
    best->display();
    cout << "Total students: " << Student::getTotalStudents() << '\n';

    return 0;
}
