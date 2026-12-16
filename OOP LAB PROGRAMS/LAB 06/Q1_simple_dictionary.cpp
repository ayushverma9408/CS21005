#include <bits/stdc++.h>
using namespace std;

class Dictionary {
    map<string, string> words;

public:
    void insertWord() {
        string w, meaning;

        cout << "Enter word: ";
        getline(cin >> ws, w);

        cout << "Enter meaning: ";
        getline(cin, meaning);

        words[w] = meaning;
        cout << "Word inserted/updated successfully.\n";
    }

    void searchWord() const {
        string w;

        cout << "Enter word to search: ";
        getline(cin >> ws, w);

        auto it = words.find(w);

        if (it != words.end())
            cout << "Meaning: " << it->second << '\n';
        else
            cout << "Word not found.\n";
    }

    void displayAll() const {
        if (words.empty()) {
            cout << "Dictionary is empty.\n";
            return;
        }

        cout << "\n--- Dictionary ---\n";
        for (const auto &p : words)
            cout << p.first << " : " << p.second << '\n';
    }
};

int main() {
    Dictionary d;
    int ch;

    do {
        cout << "\n1. Insert word\n2. Search word\n3. Display all\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: d.insertWord(); break;
            case 2: d.searchWord(); break;
            case 3: d.displayAll(); break;
            case 0: cout << "Exiting dictionary.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
