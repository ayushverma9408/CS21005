#include <bits/stdc++.h>
using namespace std;

class Book {
    int id;
    string title, author;
    double price;
    bool available;
    static int totalBooks;

public:
    Book(int i, string t, string a, double p)
        : id(i), title(t), author(a), price(p), available(true) {
        totalBooks++;
    }

    int getId() const { return id; }
    string getTitle() const { return title; }

    inline void issue() {
        if (available) {
            available = false;
            cout << "Book issued.\n";
        } else cout << "Book is already issued.\n";
    }

    inline void returnBook() {
        if (!available) {
            available = true;
            cout << "Book returned.\n";
        } else cout << "Book was not issued.\n";
    }

    void display() const {
        cout << "\nBook ID: " << id << "\nTitle: " << title
             << "\nAuthor: " << author << "\nPrice: " << price
             << "\nStatus: " << (available ? "Available" : "Issued") << '\n';
    }

    static int getTotalBooks() { return totalBooks; }
};

int Book::totalBooks = 0;

int main() {
    vector<Book> books;
    int n;

    cout << "Enter number of books: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int id;
        string title, author;
        double price;

        cout << "\nBook ID: ";
        cin >> id;
        cout << "Title: ";
        getline(cin >> ws, title);
        cout << "Author: ";
        getline(cin, author);
        cout << "Price: ";
        cin >> price;

        books.emplace_back(id, title, author, price);
    }

    int ch;
    cout << "\nSearch by 1. ID  2. Title: ";
    cin >> ch;

    auto it = books.end();
    if (ch == 1) {
        int id;
        cout << "Enter ID: ";
        cin >> id;
        it = find_if(books.begin(), books.end(),
                     [id](const auto &b) { return b.getId() == id; });
    } else if (ch == 2) {
        string title;
        cout << "Enter title: ";
        getline(cin >> ws, title);
        it = find_if(books.begin(), books.end(),
                     [&title](const auto &b) { return b.getTitle() == title; });
    }

    if (it == books.end()) {
        cout << "Book not found.\n";
        return 0;
    }

    it->display();
    cout << "1. Issue  2. Return  3. No change: ";
    cin >> ch;

    if (ch == 1) it->issue();
    else if (ch == 2) it->returnBook();

    it->display();
    cout << "\nTotal books: " << Book::getTotalBooks() << '\n';
    return 0;
}
