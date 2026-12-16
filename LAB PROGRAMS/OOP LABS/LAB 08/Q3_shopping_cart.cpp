#include <bits/stdc++.h>
using namespace std;

class Product {
public:
    int id, qty;
    string name;
    double price;

    Product(int i, string n, double p, int q)
        : id(i), qty(q), name(n), price(p) {}

    void display() const {
        cout << "ID: " << id << " | Name: " << name
             << " | Price: " << price << " | Quantity: " << qty
             << " | Amount: " << price * qty << '\n';
    }
};

class ShoppingCart {
    vector<Product> items;

    int findItem(int id) const {
        for (int i = 0; i < (int)items.size(); i++)
            if (items[i].id == id) return i;
        return -1;
    }

public:
    void addItem() {
        int id, q;
        double p;
        string n;
        cout << "Product ID: "; cin >> id;
        if (findItem(id) != -1) {
            cout << "ID already exists. Use update to change quantity or price.\n";
            return;
        }
        cout << "Product name: "; getline(cin >> ws, n);
        cout << "Price: "; cin >> p;
        cout << "Quantity: "; cin >> q;
        if (p < 0 || q <= 0) { cout << "Invalid price or quantity.\n"; return; }
        items.emplace_back(id, n, p, q);
        cout << "Item added.\n";
    }

    void removeItem() {
        int id;
        cout << "Enter ID to remove: "; cin >> id;
        int i = findItem(id);
        if (i == -1) cout << "Item not found.\n";
        else { items.erase(items.begin() + i); cout << "Item removed.\n"; }
    }

    void searchItem() const {
        int id;
        cout << "Enter ID to search: "; cin >> id;
        int i = findItem(id);
        if (i == -1) cout << "Item not found.\n";
        else items[i].display();
    }

    void updateItem() {
        int id, q;
        double p;
        cout << "Enter ID to update: "; cin >> id;
        int i = findItem(id);
        if (i == -1) { cout << "Item not found.\n"; return; }
        cout << "New price: "; cin >> p;
        cout << "New quantity: "; cin >> q;
        if (p < 0 || q <= 0) { cout << "Invalid price or quantity.\n"; return; }
        items[i].price = p;
        items[i].qty = q;
        cout << "Item updated.\n";
    }

    void display() const {
        if (items.empty()) { cout << "Cart is empty.\n"; return; }
        double total = 0;
        for (const auto &x : items) { x.display(); total += x.price * x.qty; }
        cout << "Cart total: " << total << '\n';
    }
};

int main() {
    ShoppingCart cart;
    int ch;
    do {
        cout << "\n1.Add  2.Remove  3.Search  4.Update  5.Display cart  0.Exit\nChoice: ";
        cin >> ch;
        switch (ch) {
            case 1: cart.addItem(); break;
            case 2: cart.removeItem(); break;
            case 3: cart.searchItem(); break;
            case 4: cart.updateItem(); break;
            case 5: cart.display(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
