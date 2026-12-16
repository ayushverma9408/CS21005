#include <bits/stdc++.h>
using namespace std;

class BankAccount {
protected:
    long long accNo;
    string name;
    double balance;

public:
    BankAccount(long long no, string n, double b) : accNo(no), name(n), balance(b) {
        if (b < 0) throw invalid_argument("Opening balance cannot be negative.");
    }

    void deposit(double amt) {
        if (isfinite(amt) && amt > 0) balance += amt;
        else cout << "Invalid deposit.\n";
    }

    bool withdraw(double amt) {
        if (!isfinite(amt) || amt <= 0 || amt > balance) {
            cout << "Withdrawal rejected.\n";
            return false;
        }
        balance -= amt;
        return true;
    }

    void display() const {
        cout << "Account number: " << accNo << "\nHolder: " << name
             << "\nBalance: Rs. " << fixed << setprecision(2) << balance << '\n';
    }
};

class SavingsAccount : public BankAccount {
    double rate;

public:
    SavingsAccount(long long no, string n, double b, double r)
        : BankAccount(no, n, b), rate(r) {
        if (!isfinite(r) || r < 0) throw invalid_argument("Invalid interest rate.");
    }

    void addAnnualInterest() {
        double interest = balance * rate / 100.0;
        balance += interest;
        cout << "Interest credited: Rs. " << fixed << setprecision(2) << interest << '\n';
    }
};

int main() {
    try {
        SavingsAccount a(1001, "Aman", 10000, 5.0);
        a.deposit(2000);
        a.withdraw(1500);
        a.addAnnualInterest();
        a.display();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << '\n';
    }
}
