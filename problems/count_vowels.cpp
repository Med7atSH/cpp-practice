#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    int num = 0;
    string text;
    getline(cin, text);
    for (char c : text)
    {
        char lower = tolower(static_cast<unsigned char>(c));
        if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u')
        {
            num++;
        }
    }
    cout << num;
}
