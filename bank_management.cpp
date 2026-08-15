/*
    Bank Management Application
    ----------------------------
    A C++ console application that simulates core banking operations
    (create account, deposit, withdraw, balance check, view all accounts,
    delete account) using Object-Oriented Programming and file handling
    for persistent storage.
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

const string DATA_FILE = "accounts.txt";

// Account class: represents a single bank customer account

class Account {
private:
    int accountNumber;
    string holderName;
    string pin;          // simple 4-digit PIN stored as string
    double balance;

public:
    Account() : accountNumber(0), holderName(""), pin(""), balance(0.0) {}

    Account(int accNo, const string& name, const string& pinCode, double bal)
        : accountNumber(accNo), holderName(name), pin(pinCode), balance(bal) {}

    // Getters
    int getAccountNumber() const { return accountNumber; }
    string getHolderName() const { return holderName; }
    string getPin() const { return pin; }
    double getBalance() const { return balance; }

    // Setters
    void setBalance(double newBalance) { balance = newBalance; }

    // Banking operations
    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            return false; // insufficient funds
        }
        balance -= amount;
        return true;
    }

    void display() const {
        cout << left << setw(12) << accountNumber
             << setw(20) << holderName
             << setw(15) << fixed << setprecision(2) << balance << "\n";
    }

    // Serialize account to a single line for file storage
    // Format: accountNumber|holderName|pin|balance
    string toFileString() const {
        stringstream ss;
        ss << accountNumber << "|" << holderName << "|" << pin << "|" << fixed << setprecision(2) << balance;
        return ss.str();
    }

    // Build an Account object from a stored line
    static Account fromFileString(const string& line) {
        stringstream ss(line);
        string accNoStr, name, pinCode, balStr;

        getline(ss, accNoStr, '|');
        getline(ss, name, '|');
        getline(ss, pinCode, '|');
        getline(ss, balStr, '|');

        int accNo = stoi(accNoStr);
        double bal = stod(balStr);
        return Account(accNo, name, pinCode, bal);
    }
};

// Bank class: manages the collection of accounts and file I/O

class Bank {
private:
    vector<Account> accounts;

    // Load all accounts from the data file into memory
    void loadFromFile() {
        accounts.clear();
        ifstream inFile(DATA_FILE);
        if (!inFile.is_open()) {
            return; // file doesn't exist yet - that's fine on first run
        }
        string line;
        while (getline(inFile, line)) {
            if (!line.empty()) {
                accounts.push_back(Account::fromFileString(line));
            }
        }
        inFile.close();
    }

    // Save all in-memory accounts back to the data file (overwrite)
    void saveToFile() {
        ofstream outFile(DATA_FILE, ios::trunc);
        for (const auto& acc : accounts) {
            outFile << acc.toFileString() << "\n";
        }
        outFile.close();
    }

    // Generate the next available account number
    int generateAccountNumber() {
        int maxNo = 1000; // accounts start at 1001
        for (const auto& acc : accounts) {
            if (acc.getAccountNumber() > maxNo) {
                maxNo = acc.getAccountNumber();
            }
        }
        return maxNo + 1;
    }

    // Find index of an account by account number, or -1 if not found
    int findAccountIndex(int accNo) {
        for (size_t i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNo) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    Bank() {
        loadFromFile();
    }

    // Create a brand-new account
    void createAccount() {
        string name, pin;
        double initialDeposit;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\n--- Create New Account ---\n";
        cout << "Enter holder name: ";
        getline(cin, name);

        cout << "Set a 4-digit PIN: ";
        cin >> pin;

        cout << "Enter initial deposit amount: ";
        while (!(cin >> initialDeposit) || initialDeposit < 0) {
            cout << "Invalid amount. Enter a non-negative number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        int newAccNo = generateAccountNumber();
        Account newAcc(newAccNo, name, pin, initialDeposit);
        accounts.push_back(newAcc);
        saveToFile();

        cout << "\nAccount created successfully!\n";
        cout << "Your account number is: " << newAccNo << "\n";
        cout << "Please save this number - you will need it for future transactions.\n";
    }

    // Verify PIN for a given account number; returns true if valid
    bool verifyPin(int accNo, const string& pin) {
        int idx = findAccountIndex(accNo);
        if (idx == -1) return false;
        return accounts[idx].getPin() == pin;
    }

    void depositMoney() {
        int accNo;
        string pin;
        double amount;

        cout << "\n--- Deposit ---\n";
        cout << "Enter account number: ";
        cin >> accNo;

        int idx = findAccountIndex(accNo);
        if (idx == -1) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter PIN: ";
        cin >> pin;
        if (!verifyPin(accNo, pin)) {
            cout << "Incorrect PIN. Transaction denied.\n";
            return;
        }

        cout << "Enter amount to deposit: ";
        while (!(cin >> amount) || amount <= 0) {
            cout << "Invalid amount. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        accounts[idx].deposit(amount);
        saveToFile();

        cout << fixed << setprecision(2);
        cout << "Deposit successful. New balance: " << accounts[idx].getBalance() << "\n";
    }

    void withdrawMoney() {
        int accNo;
        string pin;
        double amount;

        cout << "\n--- Withdraw ---\n";
        cout << "Enter account number: ";
        cin >> accNo;

        int idx = findAccountIndex(accNo);
        if (idx == -1) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter PIN: ";
        cin >> pin;
        if (!verifyPin(accNo, pin)) {
            cout << "Incorrect PIN. Transaction denied.\n";
            return;
        }

        cout << "Enter amount to withdraw: ";
        while (!(cin >> amount) || amount <= 0) {
            cout << "Invalid amount. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (accounts[idx].withdraw(amount)) {
            saveToFile();
            cout << fixed << setprecision(2);
            cout << "Withdrawal successful. New balance: " << accounts[idx].getBalance() << "\n";
        } else {
            cout << "Insufficient balance.\n";
        }
    }

    void checkBalance() {
        int accNo;
        string pin;

        cout << "\n--- Balance Enquiry ---\n";
        cout << "Enter account number: ";
        cin >> accNo;

        int idx = findAccountIndex(accNo);
        if (idx == -1) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter PIN: ";
        cin >> pin;
        if (!verifyPin(accNo, pin)) {
            cout << "Incorrect PIN. Access denied.\n";
            return;
        }

        cout << fixed << setprecision(2);
        cout << "Account Holder: " << accounts[idx].getHolderName() << "\n";
        cout << "Current Balance: " << accounts[idx].getBalance() << "\n";
    }

    void displayAllAccounts() {
        cout << "\n--- All Accounts ---\n";
        if (accounts.empty()) {
            cout << "No accounts found.\n";
            return;
        }
        cout << left << setw(12) << "AccNo"
             << setw(20) << "Name"
             << setw(15) << "Balance" << "\n";
        cout << string(47, '-') << "\n";
        for (const auto& acc : accounts) {
            acc.display();
        }
    }

    void deleteAccount() {
        int accNo;
        string pin;

        cout << "\n--- Delete Account ---\n";
        cout << "Enter account number: ";
        cin >> accNo;

        int idx = findAccountIndex(accNo);
        if (idx == -1) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter PIN to confirm deletion: ";
        cin >> pin;
        if (!verifyPin(accNo, pin)) {
            cout << "Incorrect PIN. Deletion denied.\n";
            return;
        }

        accounts.erase(accounts.begin() + idx);
        saveToFile();
        cout << "Account deleted successfully.\n";
    }
};

// Menu-driven main function

void showMenu() {
    cout << "\n=====\n";
    cout << "      BANK MANAGEMENT APPLICATION\n";
    cout << "=====\n";
    cout << "1. Create New Account\n";
    cout << "2. Deposit Money\n";
    cout << "3. Withdraw Money\n";
    cout << "4. Check Balance\n";
    cout << "5. View All Accounts\n";
    cout << "6. Delete Account\n";
    cout << "7. Exit\n";
    cout << "=====\n";
    cout << "Enter your choice: ";
}

int main() {
    Bank bank;
    int choice;

    cout << "Welcome to the Bank Management System!\n";

    do {
        showMenu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                bank.createAccount();
                break;
            case 2:
                bank.depositMoney();
                break;
            case 3:
                bank.withdrawMoney();
                break;
            case 4:
                bank.checkBalance();
                break;
            case 5:
                bank.displayAllAccounts();
                break;
            case 6:
                bank.deleteAccount();
                break;
            case 7:
                cout << "\nThank you for using the Bank Management System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select a valid option (1-7).\n";
        }

    } while (choice != 7);

    return 0;
}
