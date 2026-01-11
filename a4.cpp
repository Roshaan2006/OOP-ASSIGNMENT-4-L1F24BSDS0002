#include <iostream>
#include <string>
using namespace std;

class Account {

protected:
    string accountHolder;
    double currentBalance;

public:
    Account(string holder, double amount)
        : accountHolder(holder), currentBalance(amount) {
        cout << "\n[Account constructed for: "
            << accountHolder << "]\n";
    }

    virtual void withdraw(double) = 0;

    virtual ~Account() {
        cout << "[Account destroyed for: "
            << accountHolder << "]\n";
    }
};

class BankAccount : public Account {
public:
    BankAccount(string holder, double amount)
        : Account(holder, amount) {
        cout << "[BankAccount constructed]\n";
        if (amount < 0)
            throw "Negative balance not allowed";
    }

    void withdraw(double withdrawAmount) override {
        cout << "\nAttempting withdrawal for "
            << accountHolder << "...\n";

        if (withdrawAmount > currentBalance)
            throw "Insufficient balance";

        currentBalance -= withdrawAmount;
        cout << "Withdrawal successful for "
            << accountHolder << endl;
        cout << "Remaining Balance: "
            << currentBalance << endl;
    }

    ~BankAccount() {
        cout << "[BankAccount destroyed]\n";
    }
};

int main() {

    cout << " ------- VALID ACCOUNT TEST -------\n";

    try {
        Account* activeAccount =
            new BankAccount("Muhammad Roshaan", 500);
        activeAccount->withdraw(700);
        delete activeAccount;
    }
    catch (const char* errorMessage) {
        cout << "\nException: " << errorMessage << endl;
    }

    cout << "\n------- INVALID ACCOUNT TEST -------\n";

    try {
        Account* rejectedAccount =
            new BankAccount("Muhammad Roshaan", -100);
        delete rejectedAccount;
    }
    catch (const char* errorMessage) {
        cout << "\nException: " << errorMessage << endl;
    }


    return 0;
}
