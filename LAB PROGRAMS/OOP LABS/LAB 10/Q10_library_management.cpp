#include <bits/stdc++.h>
using namespace std;

class LibraryItem {
protected:
    int id, year;
    string title;
public:
    void inputBase() {
        cout << "Item ID: "; cin >> id;
        cout << "Title: "; cin >> ws; getline(cin, title);
        cout << "Publication year: "; cin >> year;
    }
    void displayBase() const {
        cout << "Item ID: " << id << "\nTitle: " << title
             << "\nPublication year: " << year << '\n';
    }
};

class Book : public LibraryItem {
    string author;
    int pages;
public:
    void input() {
        inputBase();
        cout << "Author: "; cin >> ws; getline(cin, author);
        cout << "Number of pages: "; cin >> pages;
    }
    void display() const {
        cout << "\n--- BOOK ---\n"; displayBase();
        cout << "Author: " << author << "\nPages: " << pages << '\n';
    }
};

class Magazine : public LibraryItem {
    int issue;
    string month;
public:
    void input() {
        inputBase();
        cout << "Issue number: "; cin >> issue;
        cout << "Month: "; cin >> ws; getline(cin, month);
    }
    void display() const {
        cout << "\n--- MAGAZINE ---\n"; displayBase();
        cout << "Issue number: " << issue << "\nMonth: " << month << '\n';
    }
};

class ResearchPaper : public LibraryItem {
    string doi, journal;
    int citations;
public:
    void input() {
        inputBase();
        cout << "DOI: "; cin >> ws; getline(cin, doi);
        cout << "Journal name: "; getline(cin, journal);
        cout << "Citation count: "; cin >> citations;
    }
    void display() const {
        cout << "\n--- RESEARCH PAPER ---\n"; displayBase();
        cout << "DOI: " << doi << "\nJournal: " << journal
             << "\nCitations: " << citations << '\n';
    }
};

int main() {
    Book b; Magazine m; ResearchPaper p;
    cout << "Enter book details:\n"; b.input();
    cout << "\nEnter magazine details:\n"; m.input();
    cout << "\nEnter research paper details:\n"; p.input();
    b.display(); m.display(); p.display();
}
