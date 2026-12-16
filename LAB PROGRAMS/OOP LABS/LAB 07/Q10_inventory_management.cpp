#include <bits/stdc++.h>
using namespace std;

class Item {
    int code, quantity;
    string name;
    double price;
    static int totalItems;

public:
    Item(int c, string n, int q, double p)
        : code(c), name(n), quantity(q), price(p) {
        totalItems++;
    }

    int getCode() const { return code; }
    void update(int q, double p) { quantity = q; price = p; }

    void display() const {
        cout << left << setw(10) << code << setw(22) << name
             << setw(12) << quantity << fixed << setprecision(2) << price << '\n';
    }

    static void decreaseCount() { totalItems--; }
    static int getTotalItems() { return totalItems; }
};

int Item::totalItems = 0;

void showAll(const vector<Item> &items) {
    if (items.empty()) {
        cout << "Inventory is empty.\n";
        return;
    }
    cout << left << setw(10) << "Code" << setw(22) << "Name"
         << setw(12) << "Quantity" << "Price\n";
    for (const auto &x : items) x.display();
}

int main() {
    vector<Item> items;
    int ch;

    do {
        cout << "\n1. Add\n2. Update\n3. Delete\n4. Search\n5. Sort by code\n6. Display all\n0. Exit\nChoice: ";
        cin >> ch;

        if (ch == 1) {
            int code, q;
            string name;
            double price;
            cout << "Item code: ";
            cin >> code;

            auto it = find_if(items.begin(), items.end(),
                              [code](const auto &x) { return x.getCode() == code; });
            if (it != items.end()) {
                cout << "Item code already exists.\n";
                continue;
            }

            cout << "Item name: ";
            getline(cin >> ws, name);
            cout << "Quantity: ";
            cin >> q;
            cout << "Price: ";
            cin >> price;
            items.emplace_back(code, name, q, price);
            cout << "Item added.\n";
        } else if (ch == 2 || ch == 3 || ch == 4) {
            int code;
            cout << "Enter item code: ";
            cin >> code;

            auto it = find_if(items.begin(), items.end(),
                              [code](const auto &x) { return x.getCode() == code; });

            if (it == items.end()) {
                cout << "Item not found.\n";
            } else if (ch == 2) {
                int q;
                double p;
                cout << "New quantity: ";
                cin >> q;
                cout << "New price: ";
                cin >> p;
                it->update(q, p);
                cout << "Item updated.\n";
            } else if (ch == 3) {
                items.erase(it);
                Item::decreaseCount();
                cout << "Item deleted.\n";
            } else {
                it->display();
            }
        } else if (ch == 5) {
            sort(items.begin(), items.end(),
                 [](const auto &a, const auto &b) {
                     return a.getCode() < b.getCode();
                 });
            cout << "Items sorted by code.\n";
        } else if (ch == 6) {
            showAll(items);
            cout << "Total items: " << Item::getTotalItems() << '\n';
        } else if (ch != 0) {
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    return 0;
}
