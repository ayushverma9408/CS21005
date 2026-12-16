#include <bits/stdc++.h>
using namespace std;

class Product {
protected:
    int id, qty;
    string name;
    double price;

public:
    void inputProduct() {
        cout << "Enter product ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter product name: ";
        getline(cin, name);
        cout << "Enter unit price: ";
        cin >> price;
        cout << "Enter quantity: ";
        cin >> qty;
    }

    double totalPrice() const {
        return price * qty;
    }
};

class DiscountedProduct : public Product {
    double discount;

public:
    void input() {
        inputProduct();
        cout << "Enter discount percentage (0 to 100): ";
        cin >> discount;
        if (price < 0 || qty < 0 || discount < 0 || discount > 100) {
            throw invalid_argument("Invalid price, quantity or discount percentage.");
        }
    }

    double discountAmount() const {
        return totalPrice() * discount / 100.0;
    }

    double finalAmount() const {
        return totalPrice() - discountAmount();
    }

    void display() const {
        cout << fixed << setprecision(2);
        cout << "\n--- PRODUCT BILL ---\n";
        cout << "Product ID       : " << id << '\n';
        cout << "Product name     : " << name << '\n';
        cout << "Unit price       : Rs. " << price << '\n';
        cout << "Quantity         : " << qty << '\n';
        cout << "Total before disc: Rs. " << totalPrice() << '\n';
        cout << "Discount         : Rs. " << discountAmount() << '\n';
        cout << "Final payable    : Rs. " << finalAmount() << '\n';
    }
};

int main() {
    try {
        DiscountedProduct p;
        p.input();
        p.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}