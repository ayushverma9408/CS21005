#include <bits/stdc++.h>
using namespace std;

class BankAccount {
    long long accNo;
    double balance;

    static bool validAmount(double x) {
        return isfinite(x) && x > 0;
    }

public:
    BankAccount(long long no, double bal) : accNo(no), balance(bal) {
        if (!isfinite(bal) || bal < 0)
            throw invalid_argument("Opening balance must be non-negative.");
    }

    // Deposit one integer amount.
    bool deposit(int amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    // Deposit one floating-point amount.
    bool deposit(double amount) {
        if (!validAmount(amount)) return false;
        balance += amount;
        return true;
    }

    // Deposit all values in a transaction array.
    bool deposit(const double amounts[], int n) {
        if (n <= 0) return false;
        double total = 0;
        for (int i = 0; i < n; i++) {
            if (!validAmount(amounts[i])) return false;
            total += amounts[i];
        }
        balance += total; // Apply only if every transaction is valid.
        return true;
    }

    // Addition credits the account and returns the updated account.
    BankAccount operator+(double amount) const {
        if (!validAmount(amount)) throw invalid_argument("Invalid credit amount.");
        BankAccount temp = *this;
        temp.balance += amount;
        return temp;
    }

    // Subtraction debits the account, rejecting overdrafts.
    BankAccount operator-(double amount) const {
        if (!validAmount(amount)) throw invalid_argument("Invalid debit amount.");
        if (amount > balance) throw domain_error("Insufficient balance.");
        BankAccount temp = *this;
        temp.balance -= amount;
        return temp;
    }

    void display() const {
        cout << fixed << setprecision(2)
             << "Account: " << accNo << " | Balance: " << balance << '\n';
    }
};

int main() {
    try {
        BankAccount acc(1001, 5000.0);
        acc.display();

        cout << "Integer deposit: "
             << (acc.deposit(500) ? "Accepted" : "Rejected") << '\n';
        cout << "Floating deposit: "
             << (acc.deposit(250.75) ? "Accepted" : "Rejected") << '\n';

        double tx[] = {100.0, 200.0, 50.0};
        cout << "Array deposit: "
             << (acc.deposit(tx, 3) ? "Accepted" : "Rejected") << '\n';
        acc.display();

        acc = acc + 1000.0;
        cout << "After acc + 1000: ";
        acc.display();

        acc = acc - 750.0;
        cout << "After acc - 750: ";
        acc.display();

        cout << "Invalid deposit: "
             << (acc.deposit(-100) ? "Accepted" : "Rejected") << '\n';
        acc.display();
    } catch (const exception &e) {
        cout << "Transaction error: " << e.what() << '\n';
    }
    return 0;
}
