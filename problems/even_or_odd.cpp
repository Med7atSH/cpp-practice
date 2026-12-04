#include <iostream>
using namespace std;

int main()
{
    cout << "============C++ odd or even checker ============\n";
    int num;
    cout << "Enter your number :  ";
    cin >> num;
    if (num % 2 == 0)
        cout << "your number : " << num << " is even . ";
    else
        cout << "your number : " << num << " is odd . ";
}
