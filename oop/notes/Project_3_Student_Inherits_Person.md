Solution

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

class clsStudent : public ClsPerson
{
private:
    string _Grade;
    float _GPA;

public:
    clsStudent(int ID, string FirstName, string LastName, string Email, string Phone, string Grade, float GPA) : ClsPerson(ID, FirstName, LastName, Email, Phone)
    {
        _Grade = Grade;
        _GPA = GPA;
    }

    string GetGrade()
    {
        return _Grade;
    }

    float GetGPA()
    {
        return _GPA;
    }

    void print()
    {
        // error
        //
        // cout << "First Name: " << _firstname() << endl;
        // you can just inherit the public data and methods, not the private

        // cout << "\nInfo:";
        // cout << "\n___________________";
        // cout << "\nID       : " << _ID;
        // cout << "\nFirstName: " << _FirstName;
        // cout << "\nLastName : " << _LastName;
        // cout << "\nFull Name: " << GetFullName();
        // cout << "\nEmail    : " << _Email;
        // cout << "\nPhone    : " << _Phone;
        // cout << "\n___________________\n";

        cout << "\nInfo:";
        cout << "\n___________________";
        cout << "\nID       : " << GetID();
        cout << "\nFirstName: " << GetFirstName();
        cout << "\nLastName : " << GetlastName();
        cout << "\nFull Name: " << GetFullName();
        cout << "\nEmail    : " << GetEmail();
        cout << "\nPhone    : " << GetPhone();
        cout << "\nGrade    : " << _Grade;
        cout << "\nGPA      : " << _GPA;
        cout << "\n___________________\n";
    }
};

int main()
{
    ClsPerson person(123, "medhat", "Sharaf", "engmed29@fmal.cwm", "0321321");
    person.print();
    person.SendEmail("hi", "How are you");
    person.SendSMS("fk u");
    clsStudent Employee1(123, "medhat", "Sharaf", "engmed29@fmal.cwm", "0321321", "CEO", 3.32);
    Employee1.SetEmail("a@a.com");
    Employee1.SendEmail("Hi", "How are you?");
    cout << "GPA is: " << Employee1.GetGPA();
    Employee1.print();
} // namespace std;
```
