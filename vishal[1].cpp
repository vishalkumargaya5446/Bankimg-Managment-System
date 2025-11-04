#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Account {
    int accountNumber;
    string name;
    double balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> balance;
        cout << "\n✅ Account Created Successfully!\n";
    }

    void displayAccount() const {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nAccount Holder: " << name;
        cout << "\nBalance: ₹" << balance << endl;
    }

    void deposit(double amount) { balance += amount; }

    void withdraw(double amount) {
        if (amount > balance)
            cout << "\n❌ Insufficient Balance!\n";
        else
            balance -= amount;
    }

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }
};

void writeAccount() {
    Account acc;
    ofstream outFile("bank.dat", ios::binary | ios::app);
    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    outFile.close();
}

void displayAll() {
    Account acc;
    ifstream inFile("bank.dat", ios::binary);
    if (!inFile) {
        cout << "\n❌ File Not Found!\n";
        return;
    }

    cout << "\n===== ACCOUNT LIST =====\n";
    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        acc.displayAccount();
        cout << "-----------------------\n";
    }
    inFile.close();
}

void displayAccount(int num) {
    Account acc;
    ifstream inFile("bank.dat", ios::binary);
    bool found = false;
    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccountNumber() == num) {
            acc.displayAccount();
            found = true;
        }
    }
    inFile.close();
    if (!found)
        cout << "\n❌ Account Not Found!\n";
}

void depositWithdraw(int num, int option) {
    Account acc;
    fstream file;
    bool found = false;

    file.open("bank.dat", ios::binary | ios::in | ios::out);
    while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account)) && !found) {
        if (acc.getAccountNumber() == num) {
            acc.displayAccount();
            double amount;
            if (option == 1) {
                cout << "\nEnter amount to deposit: ";
                cin >> amount;
                acc.deposit(amount);
            } else if (option == 2) {
                cout << "\nEnter amount to withdraw: ";
                cin >> amount;
                acc.withdraw(amount);
            }
            int pos = (-1) * static_cast<int>(sizeof(Account));
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&acc), sizeof(Account));
            cout << "\n✅ Transaction Successful!\n";
            found = true;
        }
    }
    file.close();
    if (!found)
        cout << "\n❌ Account Not Found!\n";
}

void deleteAccount(int num) {
    Account acc;
    ifstream inFile("bank.dat", ios::binary);
    ofstream outFile("temp.dat", ios::binary);

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccountNumber() != num)
            outFile.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    }
    inFile.close();
    outFile.close();
    remove("bank.dat");
    rename("temp.dat", "bank.dat");

    cout << "\n✅ Account Deleted Successfully!\n";
}

int main() {
    int choice, accNum;
    do {
        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";
        cout << "1. Create New Account\n";
        cout << "2. Deposit Amount\n";
        cout << "3. Withdraw Amount\n";
        cout << "4. Balance Enquiry\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Delete Account\n";
        cout << "7. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: writeAccount(); break;
            case 2:
                cout << "\nEnter Account Number: "; cin >> accNum;
                depositWithdraw(accNum, 1); break;
            case 3:
                cout << "\nEnter Account Number: "; cin >> accNum;
                depositWithdraw(accNum, 2); break;
            case 4:
                cout << "\nEnter Account Number: "; cin >> accNum;
                displayAccount(accNum); break;
            case 5: displayAll(); break;
            case 6:
                cout << "\nEnter Account Number to Delete: "; cin >> accNum;
                deleteAccount(accNum); break;
            case 7:
                cout << "\n💡 Exiting... Thank you for using the system!\n";
                break;
            default:
                cout << "\n❌ Invalid Choice! Try Again.\n";
        }
    } while (choice != 7);

    return 0;
}
