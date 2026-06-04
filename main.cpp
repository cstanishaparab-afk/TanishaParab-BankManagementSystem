#include <iostream>
#include <fstream>

using namespace std;

class BankAccount
{
public:
    int accountNumber;
    string name;
    float balance;
};

void createAccount()
{
    BankAccount acc;

    ofstream file("bank.txt", ios::app);

    cout << "\nEnter Account Number: ";
    cin >> acc.accountNumber;

    cout << "Enter Name: ";
    cin >> acc.name;

    cout << "Enter Initial Balance: ";
    cin >> acc.balance;

    file << acc.accountNumber << " "
         << acc.name << " "
         << acc.balance << endl;

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAccounts()
{
    ifstream file("bank.txt");

    BankAccount acc;

    cout << "\n===== ACCOUNT RECORDS =====\n";

    while(file >> acc.accountNumber >> acc.name >> acc.balance)
    {
        cout << "Account No: " << acc.accountNumber
             << "  Name: " << acc.name
             << "  Balance: " << acc.balance << endl;
    }

    file.close();
}

void checkBalance()
{
    int searchAcc;

    cout << "\nEnter Account Number: ";
    cin >> searchAcc;

    ifstream file("bank.txt");

    BankAccount acc;
    bool found = false;

    while(file >> acc.accountNumber >> acc.name >> acc.balance)
    {
        if(acc.accountNumber == searchAcc)
        {
            cout << "\nAccount Found!\n";
            cout << "Name: " << acc.name << endl;
            cout << "Balance: " << acc.balance << endl;

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "\nAccount Not Found!\n";
    }

    file.close();
}

void depositMoney()
{
    int searchAcc;
    float deposit;

    cout << "\nEnter Account Number: ";
    cin >> searchAcc;

    cout << "Enter Amount to Deposit: ";
    cin >> deposit;

    ifstream file("bank.txt");
    ofstream temp("temp.txt");

    BankAccount acc;
    bool found = false;

    while(file >> acc.accountNumber >> acc.name >> acc.balance)
    {
        if(acc.accountNumber == searchAcc)
        {
            acc.balance += deposit;
            found = true;

            cout << "\nAmount Deposited Successfully!\n";
        }

        temp << acc.accountNumber << " "
             << acc.name << " "
             << acc.balance << endl;
    }

    file.close();
    temp.close();

    remove("bank.txt");
    rename("temp.txt", "bank.txt");

    if(!found)
    {
        cout << "\nAccount Not Found!\n";
    }
}

void withdrawMoney()
{
    int searchAcc;
    float withdraw;

    cout << "\nEnter Account Number: ";
    cin >> searchAcc;

    cout << "Enter Amount to Withdraw: ";
    cin >> withdraw;

    ifstream file("bank.txt");
    ofstream temp("temp.txt");

    BankAccount acc;
    bool found = false;

    while(file >> acc.accountNumber >> acc.name >> acc.balance)
    {
        if(acc.accountNumber == searchAcc)
        {
            found = true;

            if(withdraw <= acc.balance)
            {
                acc.balance -= withdraw;

                cout << "\nAmount Withdrawn Successfully!\n";
            }
            else
            {
                cout << "\nInsufficient Balance!\n";
            }
        }

        temp << acc.accountNumber << " "
             << acc.name << " "
             << acc.balance << endl;
    }

    file.close();
    temp.close();

    remove("bank.txt");
    rename("temp.txt", "bank.txt");

    if(!found)
    {
        cout << "\nAccount Not Found!\n";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n==============================";
        cout << "\n   BANK MANAGEMENT SYSTEM";
        cout << "\n==============================";

        cout << "\n1. Create Account";
        cout << "\n2. Deposit";
        cout << "\n3. Withdraw";
        cout << "\n4. Check Balance";
        cout << "\n5. Display Account";
        cout << "\n6. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            
            case 1:
    createAccount();
    break;

            case 2:
    depositMoney();
    break;

            case 3:
    withdrawMoney();
    break;

            case 4:
    checkBalance();
    break;

           case 5:
    displayAccounts();
    break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}