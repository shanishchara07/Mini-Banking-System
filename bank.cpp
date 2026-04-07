#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <iomanip>
using namespace std;

// ================= TRANSACTION CLASS =================
class Transaction {
public:
    int accNo;
    string type;
    double amount;
    string dateTime;

    Transaction(int a, string t, double amt) {
        accNo = a;
        type = t;
        amount = amt;
        dateTime = getCurrentTime();
    }

    static string getCurrentTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        return string(dt);
    }
};

// ================= ACCOUNT CLASS =================
class Account {
private:
    int accNo;
    string name;
    double balance;

public:
    Account(int a, string n, double b) {
        accNo = a;
        name = n;
        balance = b;
    }

    int getAccNo() { return accNo; }
    string getName() { return name; }
    double getBalance() { return balance; }

    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    void display() {
        cout << "\n============================\n";
        cout << "     ACCOUNT DETAILS\n";
        cout << "============================\n";
        cout << "Account Number:\n" << accNo << endl;
        cout << "Name:\n" << name << endl;
        cout << "Balance:\n" << fixed << setprecision(2) << balance << endl;
        cout << "============================\n";
    }

    string toFileString() {
        return to_string(accNo) + "," + name + "," + to_string(balance);
    }
};

// ================= BANK SYSTEM =================
class BankSystem {
private:
    vector<Account> accounts;
    vector<Transaction> transactions;

public:
    // -------- Load Data --------
    void loadAccounts() {
        ifstream file("accounts.txt");
        if (!file) return;

        string line;
        while (getline(file, line)) {
            int acc;
            string name;
            double bal;

            size_t p1 = line.find(",");
            size_t p2 = line.find(",", p1 + 1);

            acc = stoi(line.substr(0, p1));
            name = line.substr(p1 + 1, p2 - p1 - 1);
            bal = stod(line.substr(p2 + 1));

            accounts.push_back(Account(acc, name, bal));
        }
        file.close();
    }

    void loadTransactions() {
        ifstream file("transactions.txt");
        if (!file) return;

        int acc;
        string type, date;
        double amt;

        while (file >> acc >> type >> amt) {
            getline(file, date);
            Transaction t(acc, type, amt);
            t.dateTime = date;
            transactions.push_back(t);
        }
        file.close();
    }

    // -------- Save Data --------
    void saveAccounts() {
        ofstream file("accounts.txt");
        for (auto &acc : accounts) {
            file << acc.toFileString() << endl;
        }
        file.close();
    }

    void saveTransactions() {
        ofstream file("transactions.txt");
        for (auto &t : transactions) {
            file << t.accNo << " " << t.type << " "
                 << t.amount << " " << t.dateTime;
        }
        file.close();
    }

    // -------- Find Account --------
    Account* findAccount(int accNo) {
        for (auto &acc : accounts) {
            if (acc.getAccNo() == accNo)
                return &acc;
        }
        return nullptr;
    }

    // -------- Create Account --------
    void createAccount() {
        int accNo;
        string name;

        cout << "\n========== CREATE ACCOUNT ==========\n";

        cout << "Enter Account Number:\n";
        cin >> accNo;

        if (findAccount(accNo)) {
            cout << "\nAccount already exists!\n";
            return;
        }

        cout << "Enter Name:\n";
        cin >> name;

        accounts.push_back(Account(accNo, name, 0));

        cout << "\nAccount created successfully!\n";
    }

    // -------- Deposit --------
    void deposit() {
        int accNo;
        double amount;

        cout << "\n========== DEPOSIT ==========\n";

        cout << "Enter Account Number:\n";
        cin >> accNo;

        Account* acc = findAccount(accNo);
        if (!acc) {
            cout << "\nAccount not found!\n";
            return;
        }

        cout << "Enter Amount:\n";
        cin >> amount;

        acc->deposit(amount);
        transactions.push_back(Transaction(accNo, "Deposit", amount));

        cout << "\nDeposit successful!\n";
    }

    // -------- Withdraw --------
    void withdraw() {
        int accNo;
        double amount;

        cout << "\n========== WITHDRAW ==========\n";

        cout << "Enter Account Number:\n";
        cin >> accNo;

        Account* acc = findAccount(accNo);
        if (!acc) {
            cout << "\nAccount not found!\n";
            return;
        }

        cout << "Enter Amount:\n";
        cin >> amount;

        if (acc->withdraw(amount)) {
            transactions.push_back(Transaction(accNo, "Withdraw", amount));
            cout << "\nWithdrawal successful!\n";
        } else {
            cout << "\nInsufficient balance!\n";
        }
    }

    // -------- Balance --------
    void checkBalance() {
        int accNo;

        cout << "\n========== CHECK BALANCE ==========\n";

        cout << "Enter Account Number:\n";
        cin >> accNo;

        Account* acc = findAccount(accNo);
        if (!acc) {
            cout << "\nAccount not found!\n";
            return;
        }

        acc->display();
    }

    // -------- Last 5 Transactions --------
    void lastFiveTransactions() {
        int accNo;

        cout << "\n========== LAST 5 TRANSACTIONS ==========\n";

        cout << "Enter Account Number:\n";
        cin >> accNo;

        int count = 0;

        for (int i = transactions.size() - 1; i >= 0 && count < 5; i--) {
            if (transactions[i].accNo == accNo) {
                cout << "\nTransaction Type:\n" << transactions[i].type << endl;
                cout << "Amount:\n" << transactions[i].amount << endl;
                cout << "Date & Time:\n" << transactions[i].dateTime;
                cout << "--------------------------------------\n";
                count++;
            }
        }

        if (count == 0) {
            cout << "\nNo transactions found.\n";
        }
    }

    // -------- Total Money --------
    void totalMoney() {
        double total = 0;

        cout << "\n========== TOTAL MONEY ==========\n";

        for (auto &acc : accounts) {
            total += acc.getBalance();
        }

        cout << "Total Money in Bank:\n" << fixed << setprecision(2) << total << endl;
    }

    // -------- Low Balance --------
    void lowBalance(double threshold) {
        cout << "\n========== LOW BALANCE ACCOUNTS ==========\n";

        for (auto &acc : accounts) {
            if (acc.getBalance() < threshold) {
                acc.display();
            }
        }
    }

    // -------- Delete Account --------
    void deleteAccount() {
        int accNo;

        cout << "\n========== DELETE ACCOUNT ==========\n";

        cout << "Enter Account Number:\n";
        cin >> accNo;

        bool found = false;

        // Remove account
        for (auto it = accounts.begin(); it != accounts.end(); it++) {
            if (it->getAccNo() == accNo) {
                accounts.erase(it);
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "\nAccount not found!\n";
            return;
        }

        // Remove related transactions
        for (auto it = transactions.begin(); it != transactions.end();) {
            if (it->accNo == accNo) {
                it = transactions.erase(it);
            } else {
                ++it;
            }
        }

        cout << "\nAccount deleted successfully!\n";
    }
};

// ================= MAIN =================
int main() {
    BankSystem bank;
    bank.loadAccounts();
    bank.loadTransactions();

    int choice;

    do {
        cout << "\n=====================================\n";
        cout << "           BANK MENU\n";
        cout << "=====================================\n";

        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Check Balance\n";
        cout << "5. Last 5 Transactions\n";
        cout << "6. Total Money\n";
        cout << "7. Low Balance Accounts\n";
        cout << "8. Delete Account\n";
        cout << "9. Exit\n";

        cout << "-------------------------------------\n";
        cout << "Enter your choice:\n";

        cin >> choice;

        switch (choice) {
        case 1: bank.createAccount(); break;
        case 2: bank.deposit(); break;
        case 3: bank.withdraw(); break;
        case 4: bank.checkBalance(); break;
        case 5: bank.lastFiveTransactions(); break;
        case 6: bank.totalMoney(); break;
        case 7: bank.lowBalance(500); break;
        case 8: bank.deleteAccount(); break;
        case 9:
            bank.saveAccounts();
            bank.saveTransactions();
            cout << "\nData saved successfully. Exiting...\n";
            break;
        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 9);

    return 0;
}