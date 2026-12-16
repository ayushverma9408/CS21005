#include <bits/stdc++.h>
using namespace std;

class BankAccount {
protected:
    long long accNo;
    string holder;
    double balance;
public:
    BankAccount(long long no, string n, double b) : accNo(no), holder(n), balance(b) {}
    virtual void update(int years) = 0;
    virtual string type() const = 0;
    virtual ~BankAccount() = default;
    void display() const {
        cout << fixed << setprecision(2) << type() << " | Account: " << accNo
             << " | Holder: " << holder << " | Final balance: Rs. " << balance << '\n';
    }
};

class SavingsAccount : public BankAccount {
public:
    using BankAccount::BankAccount;
    void update(int years) override { balance += balance * 0.04 * years; }
    string type() const override { return "Savings"; }
};

class CurrentAccount : public BankAccount {
public:
    using BankAccount::BankAccount;
    void update(int years) override {
        balance = max(0.0, balance - 1000.0 * years);
    }
    string type() const override { return "Current"; }
};

class FixedDepositAccount : public BankAccount {
public:
    using BankAccount::BankAccount;
    void update(int years) override { balance *= pow(1.07, years); }
    string type() const override { return "Fixed Deposit"; }
};

int main() {
    long long no; string name; double principal; int years;
    cout << "Enter account number, holder name, principal and years: ";
    cin >> no >> ws; getline(cin, name); cin >> principal >> years;
    if (principal < 0 || years < 0) { cout << "Invalid principal or years.\n"; return 0; }
    SavingsAccount s(no, name, principal);
    CurrentAccount c(no + 1, name, principal);
    FixedDepositAccount f(no + 2, name, principal);
    s.update(years); c.update(years); f.update(years);
    s.display(); c.display(); f.display();
}
