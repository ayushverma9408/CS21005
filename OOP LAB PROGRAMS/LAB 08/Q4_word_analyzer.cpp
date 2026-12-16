#include <bits/stdc++.h>
using namespace std;

class WordAnalyzer {
    string s;

public:
    WordAnalyzer(const string &str) : s(str) {}

    int countWords() const {
        stringstream ss(s);
        string w;
        int cnt = 0;
        while (ss >> w) cnt++;
        return cnt;
    }

    int countVowels() const {
        int cnt = 0;
        for (unsigned char c : s) {
            c = (unsigned char)tolower(c);
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') cnt++;
        }
        return cnt;
    }

    int countConsonants() const {
        int cnt = 0;
        for (unsigned char c : s) {
            if (isalpha(c)) {
                c = (unsigned char)tolower(c);
                if (c != 'a' && c != 'e' && c != 'i' && c != 'o' && c != 'u') cnt++;
            }
        }
        return cnt;
    }

    int countDigits() const {
        int cnt = 0;
        for (unsigned char c : s) if (isdigit(c)) cnt++;
        return cnt;
    }

    int countSpaces() const {
        return (int)count(s.begin(), s.end(), ' ');
    }

    void showFrequency() const {
        map<char, int> f;
        for (unsigned char c : s) f[(char)c]++;
        cout << "Character frequencies (case-sensitive):\n";
        for (auto [c, n] : f) {
            if (c == ' ') cout << "[space]";
            else if (c == '\t') cout << "[tab]";
            else cout << c;
            cout << " : " << n << '\n';
        }
    }

    void analyze() const {
        cout << "Words: " << countWords() << '\n';
        cout << "Vowels: " << countVowels() << '\n';
        cout << "Consonants: " << countConsonants() << '\n';
        cout << "Digits: " << countDigits() << '\n';
        cout << "Spaces: " << countSpaces() << '\n';
        showFrequency();
    }
};

int main() {
    string s;
    cout << "Enter a sentence: ";
    getline(cin, s);

    WordAnalyzer w(s);
    w.analyze();
    return 0;
}
