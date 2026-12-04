#include <iostream>
using namespace std;

int main()
{
    cout << "============ C++ Discount ============ \n";
    double price, discount;
    cout << "Enter your product price : ";
    cin >> price;
    cout << "Enter your product discount offer (0-100) : ";
    cin >> discount;
    while (discount < 0 || discount > 100)
    {
        cout << "Discount must be between 0 and 100 : ";
        cin >> discount;
    }
    cout << "your sale price is : ";
    cout << (1 - discount / 100.0) * price << " . \n";
}
