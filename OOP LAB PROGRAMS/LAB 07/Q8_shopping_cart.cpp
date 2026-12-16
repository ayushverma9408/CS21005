#include <bits/stdc++.h>
using namespace std;

class Product {
    int id, quantity;
    string name;
    double price;

public:
    Product(int i, string n, double p, int q)
        : id(i), name(n), price(p), quantity(q) {}

    inline double cost() const {
        return price * quantity;
    }

    double getPrice() const { return price; }

    void display() const {
        cout << left << setw(8) << id << setw(22) << name
             << setw(12) << price << setw(10) << quantity
             << cost() << '\n';
    }
};

int main() {
    vector<Product> cart;
    int n;

    cout << "Enter number of products: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int id, q;
        string name;
        double price;

        cout << "\nProduct ID: ";
        cin >> id;
        cout << "Product name: ";
        getline(cin >> ws, name);
        cout << "Price: ";
        cin >> price;
        cout << "Quantity: ";
        cin >> q;

        cart.emplace_back(id, name, price, q);
    }

    if (cart.empty()) {
        cout << "Cart is empty.\n";
        return 0;
    }

    double total = 0;
    cout << "\nID      Product               Price       Qty       Cost\n";
    for (const auto &p : cart) {
        p.display();
        total += p.cost();
    }

    // Reference identifies the most expensive product by unit price.
    const Product &expensive = *max_element(
        cart.begin(), cart.end(),
        [](const Product &a, const Product &b) {
            return a.getPrice() < b.getPrice();
        });

    cout << "\nTotal bill: " << fixed << setprecision(2) << total << '\n';
    cout << "Most expensive product (highest unit price):\n";
    expensive.display();

    return 0;
}
