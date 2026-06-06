#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string name;
    double balance;

public:
    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;

        cin.ignore();
        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        saveToFile();

        cout << "\nAccount Created Successfully!\n";
    }

    void deposit()
    {
        int accNo;
        double amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        ifstream inFile("bank.txt");
        ofstream outFile("temp.txt");

        while (inFile >> accountNumber)
        {
            inFile.ignore();
            getline(inFile, name, '|');
            inFile >> balance;

            if (accountNumber == accNo)
            {
                balance += amount;
                found = true;
            }

            outFile << accountNumber << " "
                    << name << "|" << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (found)
            cout << "\nAmount Deposited Successfully!\n";
        else
            cout << "\nAccount Not Found!\n";
    }

    void withdraw()
    {
        int accNo;
        double amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        ifstream inFile("bank.txt");
        ofstream outFile("temp.txt");

        while (inFile >> accountNumber)
        {
            inFile.ignore();
            getline(inFile, name, '|');
            inFile >> balance;

            if (accountNumber == accNo)
            {
                found = true;

                if (balance >= amount)
                {
                    balance -= amount;
                    cout << "\nWithdrawal Successful!\n";
                }
                else
                {
                    cout << "\nInsufficient Balance!\n";
                }
            }

            outFile << accountNumber << " "
                    << name << "|" << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (!found)
            cout << "\nAccount Not Found!\n";
    }

    void checkBalance()
    {
        int accNo;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        ifstream file("bank.txt");

        while (file >> accountNumber)
        {
            file.ignore();
            getline(file, name, '|');
            file >> balance;

            if (accountNumber == accNo)
            {
                cout << "\nAccount Number : " << accountNumber;
                cout << "\nCustomer Name  : " << name;
                cout << "\nBalance        : " << balance << endl;

                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "\nAccount Not Found!\n";
    }

    void saveToFile()
    {
        ofstream file("bank.txt", ios::app);

        file << accountNumber << " "
             << name << "|" << balance << endl;

        file.close();
    }
};

int main()
{
    BankAccount bank;
    int choice;

    do
    {
        cout << "\n================================";
        cout << "\n BANK MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Exit";
        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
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
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}