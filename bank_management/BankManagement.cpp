
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Bank {
private:
    int accountNumber;
    string name;
    double balance;

public:
    Bank() {
        accountNumber = 0;
        name = "";
        balance = 0;
    }

    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit: ";
        cin >> balance;

        if (balance < 0) {
            cout << "Invalid initial deposit!\n";
            return;
        }

        saveAccount();
        cout << "\nAccount Created Successfully!\n";
    }

    void saveAccount() {
        ofstream file("bank.txt", ios::app);

        file << accountNumber << endl;
        file << name << endl;
        file << balance << endl;

        file.close();
    }

    bool findAccount(int accNo) {
        ifstream file("bank.txt");

        while (file >> accountNumber) {
            file.ignore();
            getline(file, name);
            file >> balance;

            if (accountNumber == accNo) {
                file.close();
                return true;
            }
        }

        file.close();
        return false;
    }

    void deposit() {
        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        if (findAccount(accNo)) {
            cout << "Customer Name: " << name << endl;
            cout << "Enter Deposit Amount: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "Invalid Amount!\n";
                return;
            }

            balance += amount;
            updateAccount(accNo);

            cout << "Deposit Successful!\n";
            cout << "New Balance: Rs. " << balance << endl;
        }
        else {
            cout << "Account Not Found!\n";
        }
    }

    void withdraw() {
        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        if (findAccount(accNo)) {
            cout << "Customer Name: " << name << endl;
            cout << "Current Balance: Rs. " << balance << endl;

            cout << "Enter Withdrawal Amount: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "Invalid Amount!\n";
                return;
            }

            if (amount > balance) {
                cout << "Insufficient Balance!\n";
                return;
            }

            balance -= amount;
            updateAccount(accNo);

            cout << "Withdrawal Successful!\n";
            cout << "Remaining Balance: Rs. " << balance << endl;
        }
        else {
            cout << "Account Not Found!\n";
        }
    }

    void checkBalance() {
        int accNo;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        if (findAccount(accNo)) {
            cout << "\nAccount Details\n";
            cout << "----------------------\n";
            cout << "Account Number: " << accountNumber << endl;
            cout << "Customer Name: " << name << endl;
            cout << "Balance: Rs. " << fixed
                 << setprecision(2) << balance << endl;
        }
        else {
            cout << "Account Not Found!\n";
        }
    }

    void updateAccount(int accNo) {
        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        int acc;
        string customer;
        double amount;

        while (file >> acc) {
            file.ignore();
            getline(file, customer);
            file >> amount;

            if (acc == accNo) {
                amount = balance;
            }

            temp << acc << endl;
            temp << customer << endl;
            temp << amount << endl;
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");
    }

    void displayAllAccounts() {
        ifstream file("bank.txt");

        int acc;
        string customer;
        double amount;

        cout << "\n========== ALL BANK ACCOUNTS ==========\n";

        cout << left << setw(15) << "Account No"
             << setw(25) << "Customer Name"
             << "Balance\n";

        cout << "-----------------------------------------------\n";

        bool found = false;

        while (file >> acc) {
            file.ignore();
            getline(file, customer);
            file >> amount;

            cout << left << setw(15) << acc
                 << setw(25) << customer
                 << "Rs. " << fixed << setprecision(2)
                 << amount << endl;

            found = true;
        }

        if (!found) {
            cout << "No Accounts Found!\n";
        }

        file.close();
    }
};

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n================================\n";
        cout << "       BANK MANAGEMENT SYSTEM   \n";
        cout << "================================\n";
        cout << "1. Create New Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Account Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "================================\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.deposit();
            break;

        case 3:
            bank.withdraw();
            break;

        case 4:
            bank.checkBalance();
            break;

        case 5:
            bank.displayAllAccounts();
            break;

        case 6:
            cout << "\nThank You for Using Our Bank!\n";
            break;

        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}
