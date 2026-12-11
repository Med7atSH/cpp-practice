Solution:

```cpp
#include <iostream>

using namespace std;

class ClsPerson
{
private:
    string _FirstName, _LastName, _Email, _Phone;
    int _ID;

public:
    ClsPerson(int ID, string FirstName, string LastName, string Email, string Phone)
    {
        _ID = ID;
        _FirstName = FirstName;
        _LastName = LastName;
        _Email = Email;
        _Phone = Phone;
    }

    void SetFirstName(string FirstName)
    {
        _FirstName = FirstName;
    }

    string GetFirstName()
    {
        return _FirstName;
    }

    void SetlastName(string LastName)
    {
        _LastName = LastName;
    }

    string GetlastName()
    {
        return _LastName;
    }

    string GetFullName()
    {
        return _FirstName + " " + _LastName;
    }

    int GetID()
    {
        return _ID;
    }

    void SetPhone(string Phone)
    {
        _Phone = Phone;
    }

    string GetPhone()
    {
        return _Phone;
    }

    void SetEmail(string Email)
    {
        _Email = Email;
    }

    string GetEmail()
    {
        return _Email;
    }

    void print()
    {
        cout << "___________________________\n";
        cout << "FirstName: " << _FirstName << endl;
        cout << "LastName: " << _LastName << endl;
        cout << "Full Name: " << _FirstName + " " + _LastName << endl;
        cout << "Phone: " << _Phone << endl;
        cout << "Email: " << _Email << endl;
        cout << "___________________________\n";
    }

    void SendEmail(string Subject, string Body)
    {
        cout << "The following message sent successfully to email: " << _Email << endl;
        cout << "Subject: " << Subject;
        cout << "\nBody: " << Body << endl;
    }

    void SendSMS(string TextMessage)
    {
        cout << "The following SMS sent successfully to phone: " << _Phone << endl;
        cout << TextMessage << endl;
    }
};

int main()
{
} // namespace std;
```
