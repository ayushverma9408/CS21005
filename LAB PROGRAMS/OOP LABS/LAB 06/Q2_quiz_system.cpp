#include <bits/stdc++.h>
using namespace std;

class Question {
public:
    string text;
    vector<string> options;
    char answer;
};

class Quiz {
    vector<Question> questions;

public:
    void addQuestion(string q, vector<string> op, char ans) {
        questions.push_back({q, op, char(toupper(ans))});
    }

    void run() const {
        double score = 0;

        for (int i = 0; i < (int)questions.size(); i++) {
            const Question &q = questions[i];

            cout << "\nQ" << i + 1 << ". " << q.text << '\n';
            for (int j = 0; j < (int)q.options.size(); j++)
                cout << char('A' + j) << ". " << q.options[j] << '\n';

            char choice;
            cout << "Your answer (A-D): ";
            cin >> choice;
            choice = char(toupper(choice));

            if (choice < 'A' || choice >= 'A' + q.options.size()) {
                cout << "Invalid option. Answer counted as incorrect.\n";
                score -= 0.5;
            } else if (choice == q.answer) {
                cout << "Correct! +2 marks\n";
                score += 2;
            } else {
                cout << "Incorrect. -0.5 marks\n";
                score -= 0.5;
            }
        }

        cout << fixed << setprecision(2);
        cout << "\nFinal score: " << score << " / " << 2.0 * questions.size() << '\n';
    }
};

int main() {
    Quiz quiz;

    quiz.addQuestion("Which language is primarily used for this OOP lab?",
                     {"C++", "HTML", "SQL", "CSS"}, 'A');
    quiz.addQuestion("Which feature combines data and methods in one unit?",
                     {"Iteration", "Encapsulation", "Compilation", "Linking"}, 'B');
    quiz.addQuestion("Which container stores key-value pairs in sorted key order?",
                     {"stack", "queue", "map", "vector"}, 'C');
    quiz.addQuestion("Which symbol is used to access a class member through an object?",
                     {".", "::", "->>", "#"}, 'A');
    quiz.addQuestion("Which keyword is used to define a class in C++?",
                     {"object", "structural", "class", "define"}, 'C');

    cout << "========== OOP QUIZ ==========" << '\n';
    quiz.run();

    return 0;
}
