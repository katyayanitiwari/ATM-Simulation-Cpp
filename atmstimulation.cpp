#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

// Bank account class
class Account {
public:
    int accNo;
    string name;
    string pin;
    double balance;

    void input() {
        while (true) {
            cout << "Enter Account Number: ";
            cin >> accNo;
            if(cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter a number.\n";
                continue;
            }
            break;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Account Holder Name: ";
        getline(cin, name);

        cout << "Set 4-digit PIN: ";
        cin >> pin;
        while(pin.length() != 4) {
            cout << "PIN must be 4 digits. Enter again: ";
            cin >> pin;
        }

        while (true) {
            cout << "Enter Initial Balance: ";
            cin >> balance;
            if(cin.fail() || balance < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter positive number.\n";
                continue;
            }
            break;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void display() {
        cout << "Account No: " << accNo << "\nName: " << name << "\nBalance: " << balance << endl;
    }
};

// File name
string filename = "accounts.txt";

// Function prototypes
void createAccount();
void deposit();
void withdraw();
void checkBalance();
bool verifyPIN(int accNo, string &pin);

// Main menu
int main() {
    int choice;
    do {
        cout << "\n--- Bank ATM Simulation ---\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;
        if(cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch(choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 0);

    return 0;
}

// Create account
void createAccount() {
    ofstream fout(filename, ios::app);
    Account a;
    a.input();
    fout << a.accNo << "," << a.name << "," << a.pin << "," << a.balance << endl;
    fout.close();
    cout << "Account created successfully!\n";
}

// Verify PIN
bool verifyPIN(int accNo, string &pin) {
    ifstream fin(filename);
    string line;
    bool verified = false;

    while(getline(fin, line)) {
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);

        int id = stoi(line.substr(0, pos1));
        string storedPIN = line.substr(pos2 + 1, pos3 - pos2 - 1);

        if(id == accNo && storedPIN == pin) {
            verified = true;
            break;
        }
    }
    fin.close();
    return verified;
}

// Deposit money
void deposit() {
    int accNo;
    string pin;
    double amount;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter PIN: ";
    cin >> pin;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if(!verifyPIN(accNo, pin)) {
        cout << "Invalid account number or PIN!\n";
        return;
    }

    cout << "Enter amount to deposit: ";
    cin >> amount;
    if(amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    ifstream fin(filename);
    ofstream fout("temp.txt");
    string line;

    while(getline(fin, line)) {
        size_t pos1 = line.find(',');
        int id = stoi(line.substr(0, pos1));
        if(id == accNo) {
            size_t pos2 = line.find(',', pos1 + 1);
            size_t pos3 = line.find(',', pos2 + 1);
            double bal = stod(line.substr(pos3 + 1));
            bal += amount;
            fout << accNo << "," << line.substr(pos1 + 1, pos3 - pos1 - 1) << "," << bal << endl;
        } else {
            fout << line << endl;
        }
    }

    fin.close();
    fout.close();
    remove(filename.c_str());
    rename("temp.txt", filename.c_str());
    cout << "Amount deposited successfully!\n";
}

// Withdraw money
void withdraw() {
    int accNo;
    string pin;
    double amount;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter PIN: ";
    cin >> pin;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if(!verifyPIN(accNo, pin)) {
        cout << "Invalid account number or PIN!\n";
        return;
    }

    cout << "Enter amount to withdraw: ";
    cin >> amount;
    if(amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    ifstream fin(filename);
    ofstream fout("temp.txt");
    string line;
    bool success = false;

    while(getline(fin, line)) {
        size_t pos1 = line.find(',');
        int id = stoi(line.substr(0, pos1));
        if(id == accNo) {
            size_t pos2 = line.find(',', pos1 + 1);
            size_t pos3 = line.find(',', pos2 + 1);
            double bal = stod(line.substr(pos3 + 1));
            if(amount > bal) {
                cout << "Insufficient balance!\n";
                fout << line << endl;
            } else {
                bal -= amount;
                fout << accNo << "," << line.substr(pos1 + 1, pos3 - pos1 - 1) << "," << bal << endl;
                success = true;
            }
        } else {
            fout << line << endl;
        }
    }

    fin.close();
    fout.close();
    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if(success)
        cout << "Withdrawal successful!\n";
}

// Check balance
void checkBalance() {
    int accNo;
    string pin;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter PIN: ";
    cin >> pin;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream fin(filename);
    string line;
    bool found = false;

    while(getline(fin, line)) {
        size_t pos1 = line.find(',');
        int id = stoi(line.substr(0, pos1));
        if(id == accNo) {
            size_t pos2 = line.find(',', pos1 + 1);
            size_t pos3 = line.find(',', pos2 + 1);
            string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string storedPIN = line.substr(pos2 + 1, pos3 - pos2 - 1);
            double bal = stod(line.substr(pos3 + 1));

            if(storedPIN != pin) {
                cout << "Invalid PIN!\n";
                return;
            }

            cout << "Account Holder: " << name << "\nBalance: " << bal << endl;
            found = true;
            break;
        }
    }

    if(!found) cout << "Account not found!\n";
    fin.close();
}
