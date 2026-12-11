Previously, we modified public variables directly (`Person1.FirstName = "Mohammed"`)
but in professional design, exposing variables as public is bad practice.

> **Golden Rule of OOP:** Never expose Data Members as `public`. Keep all Data Members `private`, and provide controlled access to them through public functions called **Properties** (**Setters** and **Getters**).

```cpp
#include <iostream>
using namespace std;

class clsPerson
{
private:
    // Private Data Members: hidden from direct external modification
    string _FirstName;
    string _LastName;

public:
    // Property Set: Updates _FirstName (you can add validation rules here)
    void SetFirstName(string FirstName)
    {
        _FirstName = FirstName;
    }

    // Property Get: Retrieves _FirstName
    string GetFirstName()
    {
        return _FirstName;
    }

    // Property Set
    void SetLastName(string LastName)
    {
        _LastName = LastName;
    }

    // Property Get
    string GetLastName()
    {
        return _LastName;
    }

    string FullName()
    {
        return _FirstName + " " + _LastName;
    }
};

int main()
{
    clsPerson Person1;

    // Updating private variables safely via Setter methods
    Person1.SetFirstName("Mohammed");
    Person1.SetLastName("Abu-Hadhoud");

    // Reading private variables via Getter methods
    cout << "First Name: " << Person1.GetFirstName() << endl;
    cout << "Last Name : " << Person1.GetLastName() << endl;
    cout << "Full Name : " << Person1.FullName() << endl;

    return 0;
}
```

## Properties Set and Get using `=`

You can use a special declaration `(__declspec(property(...)))` so developers can use and read properties using `=` just like a normal variable.

**Syntax**

```cpp
__declspec(property( get = GetFunctionName , put = SetFunctionName )) DataType PropertyName
```

- `Person1.FirstName = "Medhat"`, the compiler automatically calls `SetFirstName("Medhat")`.
- `cout<<Person1.FirstName`, the compiler automatically calls `GetFirstName()`.

```cpp
#include <iostream>
using namespace std;

class clsPerson
{
private:
    string _FirstName;
public:
    void SetFirstName(string FirstName)
    {
        _FirstName = FirstName;
    }
    string GetFirstName()
    {
        return _FirstName;
    }
    __declspec(property(get = GetFirstName, put = SetFirstName)) string FirstName;
};

int main()
{
    clsPerson Person1;
    Person1.FirstName = "Mohammed";
    cout << Person1.FirstName << endl;

    return 0;
}
```
