#include <bits/stdc++.h>
using namespace std;

class Order {
protected:
    int orderId;
    double productAmount, deliveryCharge;

public:
    void inputOrder() {
        cout << "Enter order ID: ";
        cin >> orderId;
        cout << "Enter product amount: Rs. ";
        cin >> productAmount;
        cout << "Enter delivery charge: Rs. ";
        cin >> deliveryCharge;
        if (productAmount < 0 || deliveryCharge < 0)
            throw invalid_argument("Amounts cannot be negative.");
    }
};

class Payment {
protected:
    string mode, status;

public:
    void inputPayment() {
        cout << "Payment mode (Prepaid/COD): ";
        cin >> mode;
        transform(mode.begin(), mode.end(), mode.begin(), ::tolower);
        if (mode != "prepaid" && mode != "cod")
            throw invalid_argument("Payment mode must be Prepaid or COD.");
        cout << "Payment status (Paid/Pending): ";
        cin >> status;
    }
};

class Invoice : public Order, public Payment {
    double discount = 0;

public:
    void input() {
        inputOrder();
        inputPayment();
        if (mode == "prepaid" && productAmount > 5000)
            discount = productAmount * 0.05;
    }

    void display() const {
        double finalAmount = productAmount - discount + deliveryCharge;
        cout << fixed << setprecision(2);
        cout << "\n=========== INVOICE ===========\n";
        cout << "Order ID        : " << orderId << '\n';
        cout << "Product amount  : Rs. " << productAmount << '\n';
        cout << "Discount        : Rs. " << discount << '\n';
        cout << "Delivery charge : Rs. " << deliveryCharge << '\n';
        cout << "Payment mode    : " << mode << '\n';
        cout << "Payment status  : " << status << '\n';
        cout << "Final payable   : Rs. " << finalAmount << '\n';
        cout << "===============================\n";
    }
};

int main() {
    try {
        Invoice x;
        x.input();
        x.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}