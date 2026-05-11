// Q8: BankAccount with transaction history (linked list) and multi-account array

#include <iostream>
#include <string>
using namespace std;

struct Transaction {
    string type;
    double amount;
    string date;
    Transaction* next;

    Transaction(const string& t, double a, const string& d)
        : type(t), amount(a), date(d), next(nullptr) {}
};

class BankAccount {
private:
    int accountNo;
    string holderName;
    double balance;
    Transaction* historyHead;

    void addTransaction(const string& type, double amount, const string& date) {
        Transaction* t = new Transaction(type, amount, date);
        t->next = historyHead;
        historyHead = t;
    }

public:
    BankAccount() : accountNo(0), balance(0.0), historyHead(nullptr) {}

    BankAccount(int accNo, const string& name, double initialBalance)
        : accountNo(accNo), holderName(name), balance(initialBalance), historyHead(nullptr) {}

    void deposit(double amount, const string& date) {
        if (amount <= 0) { cout << "Invalid deposit amount." << endl; return; }
        balance += amount;
        addTransaction("DEPOSIT", amount, date);
        cout << "Deposited Rs." << amount << ". New Balance: Rs." << balance << endl;
    }

    void withdraw(double amount, const string& date) {
        if (amount <= 0) { cout << "Invalid amount." << endl; return; }
        if (amount > balance) { cout << "Insufficient funds." << endl; return; }
        balance -= amount;
        addTransaction("WITHDRAW", amount, date);
        cout << "Withdrew Rs." << amount << ". New Balance: Rs." << balance << endl;
    }

    void showBalance() const {
        cout << "Account " << accountNo << " (" << holderName << ") Balance: Rs." << balance << endl;
    }

    void showHistory() const {
        cout << "\n--- Transaction History for Account " << accountNo << " ---" << endl;
        Transaction* curr = historyHead;
        if (!curr) { cout << "No transactions." << endl; return; }
        while (curr) {
            cout << curr->date << "  " << curr->type << "  Rs." << curr->amount << endl;
            curr = curr->next;
        }
        cout << "---------------------------------------------------" << endl;
    }

    int getAccountNo() const { return accountNo; }

    ~BankAccount() {
        Transaction* curr = historyHead;
        while (curr) {
            Transaction* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
};

int main() {
    const int SIZE = 3;
    BankAccount* accounts = new BankAccount[SIZE] {
        BankAccount(101, "Alice", 10000.0),
        BankAccount(102, "Bob",   5000.0),
        BankAccount(103, "Carol", 20000.0)
    };

    accounts[0].deposit(2000, "2025-01-10");
    accounts[0].withdraw(500, "2025-01-12");
    accounts[1].deposit(3000, "2025-01-11");
    accounts[1].withdraw(8000, "2025-01-13");  // insufficient

    // Display all balances
    cout << "\n=== All Accounts ===" << endl;
    for (int i = 0; i < SIZE; i++)
        accounts[i].showBalance();

    // Search by account number
    int search = 102;
    cout << "\n=== Searching for Account " << search << " ===" << endl;
    for (int i = 0; i < SIZE; i++) {
        if (accounts[i].getAccountNo() == search) {
            accounts[i].showHistory();
            break;
        }
    }

    delete[] accounts;
    return 0;
}
