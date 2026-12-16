#include <bits/stdc++.h>
using namespace std;

class Academic {
protected:
    double marks[3];

public:
    void inputAcademic() {
        cout << "Enter marks in 3 academic subjects (out of 100): ";
        for (double &x : marks) cin >> x;
    }
    double academicTotal() const { return marks[0] + marks[1] + marks[2]; }
};

class Sports {
protected:
    double sportsMarks;

public:
    void inputSports() {
        cout << "Enter sports marks (out of 100): ";
        cin >> sportsMarks;
    }
};

class FinalResult : public Academic, public Sports {
public:
    void input() {
        inputAcademic(); inputSports();
    }
    void display() const {
        double total = academicTotal() + sportsMarks;
        double per = total / 4.0;
        string grade = per >= 90 ? "A+" : per >= 80 ? "A" :
                       per >= 70 ? "B" : per >= 60 ? "C" :
                       per >= 50 ? "D" : per >= 40 ? "E" : "F";
        cout << fixed << setprecision(2) << "Combined total: " << total << "/400"
             << "\nPercentage: " << per << "%\nGrade: " << grade << '\n';
    }
};

int main() {
    FinalResult r; r.input();
    r.display();
}
