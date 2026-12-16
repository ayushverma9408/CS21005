#include <bits/stdc++.h>
using namespace std;

class User {
protected:
    int userId;
    string name, contact;

public:
    void inputUser() {
        cout << "Enter user ID: ";
        cin >> userId;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter name: ";
        getline(cin, name);
        cout << "Enter contact number: ";
        getline(cin, contact);
    }

    void displayUser() const {
        cout << "User ID: " << userId << "\nName: " << name
             << "\nContact: " << contact << '\n';
    }
};

class Customer : public User {
protected:
    string address;
    double orderAmount;

public:
    void inputCustomer() {
        inputUser();
        cout << "Enter delivery address: ";
        getline(cin, address);
        cout << "Enter food order amount: Rs. ";
        cin >> orderAmount;
        if (orderAmount < 0)
            throw invalid_argument("Order amount cannot be negative.");
    }

    virtual double deliveryCharge() const {
        return 40.0;
    }

    double finalAmount() const {
        return orderAmount + deliveryCharge();
    }

    void displayCustomer() const {
        displayUser();
        cout << "Delivery address: " << address << '\n';
        cout << "Order amount: Rs. " << orderAmount << '\n';
    }
};

class DeliveryPartner : public User {
    string vehicleNo;
    double earnings;

public:
    void inputPartner() {
        inputUser();
        cout << "Enter vehicle number: ";
        getline(cin, vehicleNo);
        cout << "Enter delivery earnings: Rs. ";
        cin >> earnings;
        if (earnings < 0)
            throw invalid_argument("Earnings cannot be negative.");
    }

    void displayPartner() const {
        cout << "\n--- DELIVERY PARTNER ---\n";
        displayUser();
        cout << "Vehicle number: " << vehicleNo
             << "\nDelivery earnings: Rs. " << earnings << '\n';
    }
};

class PremiumCustomer : public Customer {
public:
    double deliveryCharge() const override {
        return orderAmount > 499 ? 0.0 : 40.0;
    }

    void displayBill() const {
        cout << fixed << setprecision(2);
        cout << "\n======= PREMIUM CUSTOMER BILL =======\n";
        displayCustomer();
        cout << "Delivery charge: Rs. " << deliveryCharge() << '\n';
        cout << "Delivery benefit: "
             << (deliveryCharge() == 0 ? "Free delivery" : "Not eligible") << '\n';
        cout << "Final amount: Rs. " << finalAmount() << '\n';
        cout << "=====================================\n";
    }
};

int main() {
    try {
        PremiumCustomer c;
        cout << "--- PREMIUM CUSTOMER DETAILS ---\n";
        c.inputCustomer();
        c.displayBill();

        // DeliveryPartner is a separate User-derived role in this hierarchy.
        cout << "\nWould you like to enter delivery-partner details? (1/0): ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            DeliveryPartner d;
            d.inputPartner();
            d.displayPartner();
        }
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
    return 0;
}