#include <iostream>
#include <string>
using namespace std;

int readNum()
{
    cout << "enter number :";
    int n;
    cin >> n;
    return n;
}

bool isPrime(int num)
{
    if (num < 2)
        return false;
    for (int i = 2; i * i <= num; i++)
    {
        if (num % i == 0)
        {
            return false;
        }
    }
    return true;
}

string allPrimes(int n)
{
    string primeNum;
    for (int i = 2; i <= n; i++)
    {
        if (isPrime(i))
        {
            if (!primeNum.empty())
                primeNum += " ";
            primeNum += to_string(i);
        }
    }
    return primeNum;
}

int main()
{
    cout << allPrimes(readNum());
}
