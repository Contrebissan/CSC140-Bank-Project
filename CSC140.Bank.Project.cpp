#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Function Prototypes
void deposit(double &balance, string transactions[], int &count);
void withdraw(double &balance, string transactions[], int &count);
void showBalance(double balance);
void showTransactions(string transactions[], int count);

int main()
{
    const int MAX_TRANSACTIONS = 20;
    string transactions[MAX_TRANSACTIONS];

    double balance = 0.0;
    int count = 0;

    int pin;
    int attempts = 0;
    const int CORRECT_PIN = 1234;

    // PIN Login
    while (attempts < 3)
    {
        cout << "Enter PIN: ";
        cin >> pin;

        if (pin == CORRECT_PIN)
        {
            cout << "\nAccess Granted!\n";
            break;
        }
        else
        {
            cout << "Incorrect PIN.\n";
            attempts++;
        }
    }

    if (attempts == 3)
    {
        cout << "Too many failed attempts.\n";
        return 0;
    }

    int choice;

    do
    {
        cout << "\n===== BANK ACCOUNT MENU =====\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Check Balance\n";
        cout << "4. Transaction History\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        while (choice < 1 || choice > 5)
        {
            cout << "Invalid choice. Enter 1-5: ";
            cin >> choice;
        }

        switch (choice)
        {
        case 1:
            deposit(balance, transactions, count);
            break;

        case 2:
            withdraw(balance, transactions, count);
            break;

        case 3:
            showBalance(balance);
            break;

        case 4:
            showTransactions(transactions, count);
            break;

        case 5:
            cout << "Thank you for using the Bank Simulator!\n";
            break;
        }

    } while (choice != 5);

    return 0;
}

// Deposit Function
void deposit(double &balance, string transactions[], int &count)
{
    double amount;

    cout << "Enter amount to deposit: $";
    cin >> amount;

    while (amount <= 0)
    {
        cout << "Amount must be positive. Try again: $";
        cin >> amount;
    }

    balance += amount;

    if (count < 20)
    {
        transactions[count] = "Deposited $" + to_string(amount);
        count++;
    }

    cout << "Deposit successful!\n";
}

// Withdraw Function
void withdraw(double &balance, string transactions[], int &count)
{
    double amount;

    cout << "Enter amount to withdraw: $";
    cin >> amount;

    while (amount <= 0)
    {
        cout << "Amount must be positive. Try again: $";
        cin >> amount;
    }

    if (amount > balance)
    {
        cout << "Insufficient funds.\n";
    }
    else
    {
        balance -= amount;

        if (count < 20)
        {
            transactions[count] =
                "Withdrew $" + to_string(amount);
            count++;
        }

        cout << "Withdrawal successful!\n";
    }
}

// Show Balance Function
void showBalance(double balance)
{
    cout << fixed << setprecision(2);
    cout << "Current Balance: $" << balance << endl;
}

// Show Transactions Function
void showTransactions(string transactions[], int count)
{
    if (count == 0)
    {
        cout << "No transactions available.\n";
        return;
    }

    cout << "\nTransaction History\n";

    for (int i = 0; i < count; i++)
    {
        cout << i + 1 << ". "
             << transactions[i] << endl;
    }
}