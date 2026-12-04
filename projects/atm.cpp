#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

int balance = 1000;
const int PASSWORD = 1234;

bool readInt(int &value)
{
    if (cin >> value)
        return true;
    if (cin.eof())
        exit(0);
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

bool login()
{
    int attempts = 0;
    while (attempts < 3)
    {
        cout << "=============== ATM CODE X ===============";
        cout << "\nEnter your password : ";
        int pass;
        if (readInt(pass) && pass == PASSWORD)
            return true;
        attempts++;
        cout << "Wrong password, you have 3 chances " << attempts << "/3\n";
    }
    cout << "We are sorry please try again later\n";
    return false;
}

void menu()
{
    cout << "=============== ATM CODE X ===============";
    cout << "\n            =======menu=====" << endl;
    cout << "              1 : Balance  " << endl;
    cout << "              2 : Deposit  " << endl;
    cout << "              3 : Withdraw " << endl;
    cout << "              4 : Exit " << endl;
    cout << "            ================" << endl;
}

void footer()
{
    cout << " 0 : Menu " << endl;
    cout << " 4 : Exit " << endl;
    cout << "============================\n";
}

void showBalance()
{
    cout << "Your balance is  : " << balance << endl;
    footer();
}

void deposit()
{
    int amount;
    while (true)
    {
        cout << "How much do you want to deposit : ";
        if (readInt(amount) && amount > 0)
            break;
        cout << "Error please enter a correct value\n";
    }
    balance += amount;
    cout << "Done\n"
         << endl;
    footer();
}

void withdraw()
{
    int amount;
    while (true)
    {
        cout << "How much do you want to withdraw : ";
        if (readInt(amount) && amount > 0 && amount <= balance)
            break;
        cout << "Error please enter a correct value\n";
    }
    balance -= amount;
    cout << "Done\n"
         << endl;
    footer();
}

int main()
{
    if (!login())
        return 0;
    menu();
    while (true)
    {
        int choice;
        if (!readInt(choice))
        {
            cout << "Please enter a correct value \n";
            menu();
        }
        else if (choice == 0)
            menu();
        else if (choice == 1)
            showBalance();
        else if (choice == 2)
            deposit();
        else if (choice == 3)
            withdraw();
        else if (choice == 4)
            return 0;
        else
        {
            cout << "Please enter a correct value \n";
            menu();
        }
    }
}
