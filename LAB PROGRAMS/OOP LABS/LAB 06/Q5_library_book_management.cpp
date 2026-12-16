#include <bits/stdc++.h>
using namespace std;

class Book {
public:
    int id;
    string title, author;
    double price;

    void input() {
        cout << "Enter book ID: ";
        cin >> id;
        cout << "Enter title: ";
        getline(cin >> ws, title);
        cout << "Enter author: ";
        getline(cin, author);
        cout << "Enter price: ";
        cin >> price;
    }

    void display() const {
        cout << "\nBook ID : " << id
             << "\nTitle   : " << title
             << "\nAuthor  : " << author
             << "\nPrice   : " << fixed << setprecision(2) << price << '\n';
    }
};

class Library {
    vector<Book> books;

public:
    void addBook() {
        Book b;
        b.input();

        for (const Book &x : books) {
            if (x.id == b.id) {
                cout << "This book ID already exists.\n";
                return;
            }
        }

        books.push_back(b);
        cout << "Book record saved.\n";
    }

    void searchBook() const {
        int id;
        cout << "Enter book ID to search: ";
        cin >> id;

        for (const Book &b : books) {
            if (b.id == id) {
                cout << "Book found:";
                b.display();
                return;
            }
        }

        cout << "Book not found.\n";
    }
};

int main() {
    Library lib;
    int ch;

    do {
        cout << "\n1. Add book\n2. Search book\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: lib.addBook(); break;
            case 2: lib.searchBook(); break;
            case 0: cout << "Exiting library system.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
