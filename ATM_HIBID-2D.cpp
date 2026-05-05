#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Account {
private:
    int id;
    string name;
    int pin;
    double balance;

public:
    Account(int i, string n, int p, double b)
        : id(i), name(n), pin(p), balance(b) {}

    string getName() { return name; }
    int getPin() { return pin; }

    bool login(string n, int p) {
        return name == n && pin == p;
    }

    void checkBalance() {
        cout << "Balance: " << balance << endl;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful!\n";
        } else {
            cout << "Invalid amount!\n";
        }
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance!\n";
        } else if (amount > 0) {
            balance -= amount;
            cout << "Withdrawal successful!\n";
        } else {
            cout << "Invalid amount!\n";
        }
    }

    void changePin(int oldPin, int newPin) {
        if (oldPin == pin) {
            pin = newPin;
            cout << "PIN changed successfully!\n";
        } else {
            cout << "Incorrect old PIN!\n";
        }
    }

    void save(ofstream &file) {
        file << id << " " << name << " " << pin << " " << balance << endl;
    }
};

vector<Account> loadAccounts() {
    vector<Account> accounts;
    ifstream file("accounts.txt");

    int id, pin;
    string name;
    double balance;

    while (file >> id >> name >> pin >> balance) {
        accounts.push_back(Account(id, name, pin, balance));
    }

    return accounts;
}

void saveAccounts(vector<Account> &accounts) {
    ofstream file("accounts.txt");

    for (auto &acc : accounts) {
        acc.save(file);
    }
}

int main() {
    vector<Account> accounts = loadAccounts();

    string name;
    int pin;

    int index = -1;
    int attempts = 0;

    cout << "===== ATM SYSTEM =====\n";

    while (attempts < 3) {
        cout << "Enter Account Name: ";
        cin >> name;
        cout << "Enter PIN: ";
        cin >> pin;

        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].login(name, pin)) {
                index = i;
                break;
            }
        }

        if (index != -1) break;

        cout << "Invalid login!\n";
        attempts++;
    }

    if (index == -1) {
        cout << "Too many failed attempts!\n";
        return 0;
    }

    int choice;
    double amount;
    int oldPin, newPin;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Change PIN\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            accounts[index].checkBalance();
            break;

        case 2:
            cout << "Enter amount: ";
            cin >> amount;
            accounts[index].deposit(amount);
            break;

        case 3:
            cout << "Enter amount: ";
            cin >> amount;
            accounts[index].withdraw(amount);
            break;

        case 4:
            cout << "Enter old PIN: ";
            cin >> oldPin;
            cout << "Enter new PIN: ";
            cin >> newPin;
            accounts[index].changePin(oldPin, newPin);
            break;

        case 5:
            saveAccounts(accounts);
            cout << "Data saved. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}