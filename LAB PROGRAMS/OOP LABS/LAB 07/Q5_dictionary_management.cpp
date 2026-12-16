#include <bits/stdc++.h>
using namespace std;

class DictionaryEntry {
    string word, meaning, pos;
    static int totalWords;

public:
    DictionaryEntry(string w, string m, string p)
        : word(w), meaning(m), pos(p) {
        totalWords++;
    }

    string getWord() const { return word; }

    void update(string m, string p) {
        meaning = m;
        pos = p;
    }

    void display() const {
        cout << "\nWord: " << word
             << "\nMeaning: " << meaning
             << "\nPart of speech: " << pos << '\n';
    }

    static void decreaseCount() { totalWords--; }
    static int getTotalWords() { return totalWords; }
};

int DictionaryEntry::totalWords = 0;

int main() {
    vector<DictionaryEntry> dict;
    int ch;

    do {
        cout << "\n1. Add\n2. Search\n3. Update\n4. Delete\n5. Display all\n0. Exit\nChoice: ";
        cin >> ch;

        if (ch == 1) {
            string w, m, p;
            cout << "Word: ";
            getline(cin >> ws, w);

            auto it = find_if(dict.begin(), dict.end(),
                              [&w](const auto &e) { return e.getWord() == w; });

            if (it != dict.end()) {
                cout << "Word already exists. Use Update instead.\n";
            } else {
                cout << "Meaning: ";
                getline(cin, m);
                cout << "Part of speech: ";
                getline(cin, p);
                dict.emplace_back(w, m, p);
                cout << "Word added.\n";
            }
        } else if (ch == 2 || ch == 3 || ch == 4) {
            string w;
            cout << "Enter word: ";
            getline(cin >> ws, w);

            auto it = find_if(dict.begin(), dict.end(),
                              [&w](const auto &e) { return e.getWord() == w; });

            if (it == dict.end()) {
                cout << "Word not found.\n";
            } else if (ch == 2) {
                it->display();
            } else if (ch == 3) {
                string m, p;
                cout << "New meaning: ";
                getline(cin >> ws, m);
                cout << "New part of speech: ";
                getline(cin, p);
                it->update(m, p);
                cout << "Word updated.\n";
            } else {
                dict.erase(it);
                DictionaryEntry::decreaseCount();
                cout << "Word deleted.\n";
            }
        } else if (ch == 5) {
            if (dict.empty()) cout << "Dictionary is empty.\n";
            for (const auto &e : dict) e.display();
            cout << "Total words: " << DictionaryEntry::getTotalWords() << '\n';
        } else if (ch != 0) {
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
