#include <bits/stdc++.h>
using namespace std;

class Question {
    string text;
    array<string, 4> options;
    char correct;
    static int totalQuestions;

public:
    Question(string q, array<string, 4> op, char ans)
        : text(q), options(op), correct(char(toupper(ans))) {
        totalQuestions++;
    }

    inline bool checkAnswer(char ans) const {
        return char(toupper(ans)) == correct;
    }

    void display(int no) const {
        cout << "\nQ" << no << ". " << text << '\n';
        for (int i = 0; i < 4; i++)
            cout << char('A' + i) << ". " << options[i] << '\n';
    }

    static int getTotalQuestions() { return totalQuestions; }
};

int Question::totalQuestions = 0;

int main() {
    vector<Question> quiz;

    quiz.emplace_back("Which feature binds data and functions together?",
        array<string, 4>{"Inheritance", "Encapsulation", "Polymorphism", "Recursion"}, 'B');
    quiz.emplace_back("Which keyword creates an object dynamically?",
        array<string, 4>{"new", "make", "alloc", "create"}, 'A');
    quiz.emplace_back("Which container provides dynamic array functionality?",
        array<string, 4>{"stack", "queue", "vector", "map"}, 'C');
    quiz.emplace_back("Which function is called automatically when an object is destroyed?",
        array<string, 4>{"Constructor", "Destructor", "Main", "Friend"}, 'B');
    quiz.emplace_back("Which access specifier makes members private by default in a class?",
        array<string, 4>{"public", "protected", "private", "static"}, 'C');

    double score = 0;
    cout << "========== QUIZ ==========" << '\n';

    for (int i = 0; i < (int)quiz.size(); i++) {
        quiz[i].display(i + 1);
        char ans;
        cout << "Your answer (A-D): ";
        cin >> ans;

        if (quiz[i].checkAnswer(ans)) {
            score += 2;
            cout << "Correct! +2\n";
        } else {
            score -= 0.5;
            cout << "Incorrect! -0.5\n";
        }
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal questions: " << Question::getTotalQuestions()
         << "\nFinal score: " << score << " / " << 2.0 * quiz.size() << '\n';

    return 0;
}
