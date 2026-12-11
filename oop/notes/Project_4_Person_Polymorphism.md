```cpp
#include <iostream>
#include <string>
using namespace std;

class clsPerson
{
private:
    int _ID;
    string _firstName;
    string _lastName;
    string _email;
    string _phone;
public:
    clsPerson(int ID, string FirstName, string LastName, string Email, string Phone)
    {
        _ID = ID;
        _firstName = FirstName;
        _lastName = LastName;
        _email = Email;
        _phone = Phone;
    }
    void SetFirstName(string FirstName)
    {
        _firstName = FirstName;
    }
    string GetFirstName()
    {
        return _firstName;
    }
    void SetlastName(string LastName)
    {
        _lastName = LastName;
    }
    string GetlastName()
    {
        return _lastName;
    }
    string GetFullName()
    {
        return _firstName + " " + _lastName;
    }
    int GetID()
    {
        return _ID;
    }
    void SetPhone(string Phone)
    {
        _phone = Phone;
    }
    sting GetPhone()
    {
        return _phone;
    }
    void SetEmail(string Email)
    {
        _email = Email;
    }
    string GetEmail()
    {
        return _email;
    }
    void SendEmail(string subject, string body)
    {
        cout << "The following message sent successfully to email: " << _email << endl;
        cout << "Subject: " << subject;
        out << "\nBody: " << body << endl;
    }
    void SMS(string sms)
    {
        cout << "The following SMS sent successfully to phone: " << _phone << endl;
        cout << sms << endl;
    }
    virtual void info()
    {
        cout << "___________________________\n"
        cout << "FirstName: " << _firstName << endl;
        cout << "LastName: " << _lastName << endl;
        cout << "Full Name: " << _firstName + " " + _lastName << endl;
        cout << "Phone: " << _phone << endl;
        cout << "Email: " << _email << endl;
        cout << "___________________________\n";
    }
};

class clsEmployee : public clsPerson
{
private:
    string _titel;
    int _salary;
public:

    clsEmployee(int ID, string FirstName, string LastName, string Email, string Phone, string Titel, int Salary) : clsPerson(ID, FirstName, LastName, Email, Phone)
    {
        _titel = Titel;
        _salary = Salary;
    }
    void SetSalary(int Salary)
    {
        _salary = Salary;
    }
    int GetSalary()
    {
        return _salary;
    }
    void SetTitel(string Titel)
    {
        _titel = Titel;
    }
    string GetTitel()
    {
        return _titel;
    }
    // Function Overriding: same name + same parameters as clsPerson::info().
    // It is virtual automatically (inherited from the base).
    void info()
    {
        clsPerson::info(); // reuse the base version, then add the Employee data
        cout << "Titel: " << _titel << endl;
        cout << "Salary: " << _salary << endl;
    }
};

class clsStudent : public clsPerson
{
private:
    string _Grade;
    float _GPA;
public:
    clsStudent(int ID, string FirstName, string LastName, string Email, string Phone, string Grade, float GPA) : clsPerson(ID, FirstName, LastName, Email, Phone)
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
    // Function Overriding: same name + same parameters as clsPerson::info()
    void info()
    {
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
    clsPerson Person1(123, "medhat", "Sharaf", "engmed29@fmal.cwm", "0321321");
    clsEmployee Employee1(123, "medhat", "Sharaf", "engmed29@fmal.cwm", "0321321", "CEO", 5000);
    clsStudent Student1(123, "medhat", "Sharaf", "engmed29@fmal.cwm", "0321321", "second", 3.32);
    // ----- Early (Static) Binding -----
    Person1.info();
    Employee1.info();
    Student1.info();
    // ----- Upcasting + Late (Dynamic) Binding -----
    // A clsPerson* can point to any derived object (Upcasting).
    clsPerson *People[] = {&Person1, &Employee1, &Student1};
    for (clsPerson *p : People)
    {
        p->info();          // Person version, then Employee version, then Student version
    }
    // Experiment: remove "virtual" from info() in clsPerson and run again.
    // The loop will print the clsPerson version for both objects.
}
```
