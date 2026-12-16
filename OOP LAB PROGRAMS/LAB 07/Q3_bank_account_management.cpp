#include <bits/stdc++.h>
using namespace std;

class BankAccount {
    long long accNo;
    string name;
    double balance;

public:
    BankAccount(long long a, string n, double b)
        : accNo(a), name(n), balance(b) {}

    inline void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful.\n";
        } else {
            cout << "Amount must be positive.\n";
        }
    }

    bool withdraw(const double &amount) {
        if (amount <= 0 || amount > balance) {
            cout << "Invalid amount or insufficient balance.\n";
            return false;
        }

        balance -= amount;
        cout << "Withdrawal successful.\n";
        return true;
    }

    inline void display() const {
        cout << "\nAccount number: " << accNo
             << "\nCustomer name: " << name
             << "\nBalance: " << fixed << setprecision(2) << balance << '\n';
    }

    long long getAccountNumber() const { return accNo; }
};

int main() {
    vector<BankAccount> accounts;
    int n;

    cout << "Enter number of accounts: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        long long no;
        string name;
        double bal;

        cout << "\nAccount number: ";
        cin >> no;
        cout << "Customer name: ";
        getline(cin >> ws, name);
        cout << "Opening balance: ";
        cin >> bal;

        accounts.emplace_back(no, name, bal);
    }

    long long key;
    cout << "\nEnter account number to operate on: ";
    cin >> key;

    auto it = find_if(accounts.begin(), accounts.end(),
                      [key](const BankAccount &a) {
                          return a.getAccountNumber() == key;
                      });

    if (it == accounts.end()) {
        cout << "Account not found.\n";
        return 0;
    }

    int ch;
    cout << "1. Deposit\n2. Withdraw\n3. Display\nChoice: ";
    cin >> ch;

    if (ch == 1) {
        double amt;
        cout << "Enter deposit amount: ";
        cin >> amt;
        it->deposit(amt);
    } else if (ch == 2) {
        double amt;
        cout << "Enter withdrawal amount: ";
        cin >> amt;
        it->withdraw(amt);
    } else if (ch != 3) {
        cout << "Invalid choice.\n";
    }

    it->display();
    return 0;
}
