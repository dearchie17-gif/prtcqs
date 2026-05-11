// Q2: BankAccount class with constructor, destructor
// Observe destructor behavior when objects go out of scope

#include <iostream>
#include <string>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    double balance;

public:
    // Constructor
    BankAccount(int accNo, double bal) : accountNumber(accNo), balance(bal) {
        cout << "[Constructor] Account " << accountNumber << " created with balance: " << balance << endl;
    }

    // Destructor
    ~BankAccount() {
        cout << "[Destructor]  Account " << accountNumber << " destroyed." << endl;
    }

    void display() const {
        cout << "Account No: " << accountNumber << ", Balance: " << balance << endl;
    }
};

void createAccounts() {
    cout << "\n--- Inside createAccounts() ---" << endl;
    BankAccount a(101, 5000.0);
    BankAccount b(102, 15000.0);
    a.display();
    b.display();
    cout << "--- Leaving createAccounts() ---\n" << endl;
    // Destructors called here as a and b go out of scope
}

int main() {
    createAccounts();
    cout << "Back in main(). Accounts already destroyed." << endl;

    BankAccount c(103, 25000.0);
    c.display();
    // c's destructor called at end of main
    return 0;
}
