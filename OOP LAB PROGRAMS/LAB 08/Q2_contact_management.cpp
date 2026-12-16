#include <bits/stdc++.h>
using namespace std;

class Contact {
public:
    string name, phone, email;

    Contact(string n = "", string p = "", string e = "")
        : name(n), phone(p), email(e) {}

    void display() const {
        cout << "Name: " << name << "\nPhone: " << phone
             << "\nEmail: " << email << "\n";
    }
};

class ContactManager {
    vector<Contact> v;

    int findContact(const string &name) const {
        for (int i = 0; i < (int)v.size(); i++)
            if (v[i].name == name) return i;
        return -1;
    }

public:
    void add() {
        string n, p, e;
        cout << "Name: "; getline(cin >> ws, n);
        cout << "Phone: "; getline(cin, p);
        cout << "Email: "; getline(cin, e);

        if (findContact(n) != -1) {
            cout << "A contact with this name already exists.\n";
            return;
        }
        v.emplace_back(n, p, e);
        cout << "Contact added.\n";
    }

    void search() const {
        string n;
        cout << "Enter name to search: "; getline(cin >> ws, n);
        int i = findContact(n);
        if (i == -1) cout << "Contact not found.\n";
        else v[i].display();
    }

    void update() {
        string n;
        cout << "Enter name to update: "; getline(cin >> ws, n);
        int i = findContact(n);
        if (i == -1) {
            cout << "Contact not found.\n";
            return;
        }
        cout << "New phone: "; getline(cin, v[i].phone);
        cout << "New email: "; getline(cin, v[i].email);
        cout << "Contact updated.\n";
    }

    void remove() {
        string n;
        cout << "Enter name to delete: "; getline(cin >> ws, n);
        int i = findContact(n);
        if (i == -1) cout << "Contact not found.\n";
        else {
            v.erase(v.begin() + i);
            cout << "Contact deleted.\n";
        }
    }

    void sortContacts() {
        sort(v.begin(), v.end(), [](const Contact &a, const Contact &b) {
            return a.name < b.name;
        });
        cout << "Contacts sorted by name.\n";
    }

    void displayAll() const {
        if (v.empty()) { cout << "No contacts stored.\n"; return; }
        for (const auto &c : v) { c.display(); cout << "-----------\n"; }
    }
};

int main() {
    ContactManager cm;
    int ch;
    do {
        cout << "\n1.Add  2.Search  3.Update  4.Delete  5.Sort  6.Display all  0.Exit\nChoice: ";
        cin >> ch;
        switch (ch) {
            case 1: cm.add(); break;
            case 2: cm.search(); break;
            case 3: cm.update(); break;
            case 4: cm.remove(); break;
            case 5: cm.sortContacts(); break;
            case 6: cm.displayAll(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
