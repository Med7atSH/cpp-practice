#include <iostream>
#include <string>
using namespace std;

int main()
{
    cout << " ======================welcome in C++ login program ======================\n";
    int age;
    cout << "Enter your name : ";
    string name;
    cin >> name;
    cout << "Enter your age : ";
    cin >> age;
    if (age < 16)
    {
        cout << "We are sorry, your age is under the age limit\nyour age must be +16 .";
        return 0;
    }
    string password;
    cout << "Your password must be at least 8 characters \nEnter your password : ";
    cin >> password;
    while (password.size() < 8)
    {
        cout << "Try again \nYour password must be at least 8 characters :  ";
        cin >> password;
    }
    cout << "welcome " << name << " .";

    return 0;
}
