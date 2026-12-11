## Friend Classes

Normally `private` and `protected` members of `clsA` cannot be accessed by another independent class `clsB`

- By declaring it as a `friend class` inside `clsA`: *looks like a VIP pass*

```cpp
friend class clsB;
```

- **Effect:** Methods inside `clsB` can now access **all `private`, `protected`, and `public` members** of any `clsA` object!
- **Important Rule:** Friendship in C++ is **granted, not taken**, and it is **one-way**. Just because `clsB` is a friend of `clsA` does **not** mean `clsA` can access the private members of `clsB` (unless `clsB` also declares `friend class clsA;`).

```cpp
#include <iostream>
using namespace std;

class clsA
{
private:
    int _Var1;

protected:
    int _Var3;

public:
    int Var2;

    clsA()
    {
        _Var1 = 10;
        Var2 = 20;
        _Var3 = 30;
    }

    // Grants clsB full access to all private and protected members of clsA
    friend class clsB;
};

class clsB
{
public:
    void display(clsA A1)
    {
        // clsB can directly access _Var1 (private) and _Var3 (protected) of A1!
        cout << "\nThe value of Var1 = " << A1._Var1;
        cout << "\nThe value of Var2 = " << A1.Var2;
        cout << "\nThe value of Var3 = " << A1._Var3 << endl;
    }
};

int main()
{
    clsA A1;
    clsB B1;
    B1.display(A1);

    return 0;
}
```

## Friend Functions

Just like a friend class, you can also grant friendship to a **single external function** (a standalone global function or method of another class) using the `friend` keyword:

```cpp
friend int MySum(clsA A1);
```

- Even though `MySum()` is defined outside `clsA` and is **not** a member of `clsA`, it has full permission to access `A1`'s `private` and `protected` members.

```cpp
#include <iostream>
using namespace std;

class clsA
{
private:
    int _Var1;

protected:
    int _Var3;

public:
    int Var2;

    clsA()
    {
        _Var1 = 10;
        Var2 = 20;
        _Var3 = 30;
    }

    // Declaring the external function MySum as a friend of clsA
    friend int MySum(clsA A1);
};

// Normal global function (not a member of any class)
int MySum(clsA A1)
{
    // Can access private _Var1 and protected _Var3 because it is a friend!
    return A1._Var1 + A1.Var2 + A1._Var3;
}

int main()
{
    clsA A1;
    cout << MySum(A1) << endl;

    return 0;
}
```

## Structures Inside Classes

You can define a `struct` inside a class (privately or publicly) and declare variables of that `struct` inside the class

```cpp
#include <iostream>
using namespace std;

class clsPerson
{
    struct stAddress
    {
        string AddressLine1;
        string AddressLine2;
        string City;
        string Country;
    };

public:
    string FullName;
    stAddress Address;

    clsPerson()
    {
        FullName = "Mohammed Abu-Hadhoud";
        Address.AddressLine1 = "Building 10";
        Address.AddressLine2 = "Queen Rania Street";
        Address.City = "Amman";
        Address.Country = "Jordan";
    }

    void setCity(string City) { Address.City = City; }
    string City() { return Address.City; }

    void PrintAddress()
    {
        cout << "\nAddress:\n";
        cout << Address.AddressLine1 << endl;
        cout << Address.AddressLine2 << endl;
        cout << Address.City << endl;
        cout << Address.Country << endl;
    }
};

int main()
{
    clsPerson Person1;
    Person1.PrintAddress();

    Person1.setCity("Madinah");
    cout << "\nUpdated City: " << Person1.City() << endl;
    Person1.PrintAddress();

    return 0;
}
```

## Nested Classes

Instead of a `struct`, you can also define a full class inside the other.
- **Enclosing Class**: The outer class that contains the nested one.
- **Inner (Nested) Class**: the inside one.

The Inner Class is treated as a member of the Enclosing Class and obeys normal access rules (`private`, `protected`, `public`). Meanwhile, the Enclosing Class accesses the Inner Class through its public methods and constructors, just like any other class.

```cpp
#include <iostream>
using namespace std;

// Enclosing Class
class clsPerson
{
private:
    string _FullName;

    // Inner (Nested) Class
    class clsAddress
    {
    private:
        string _AddressLine1;
        string _AddressLine2;
        string _City;
        string _Country;

    public:
        clsAddress(string AddressLine1, string AddressLine2, string City, string Country)
        {
            _AddressLine1 = AddressLine1;
            _AddressLine2 = AddressLine2;
            _City = City;
            _Country = Country;
        }

        void setAddressLine1(string AddressLine1) { _AddressLine1 = AddressLine1; }
        string AddressLine1() { return _AddressLine1; }

        void setAddressLine2(string AddressLine2) { _AddressLine2 = AddressLine2; }
        string AddressLine2() { return _AddressLine2; }

        void setCity(string City) { _City = City; }
        string City() { return _City; }

        void setCountry(string Country) { _Country = Country; }
        string Country() { return _Country; }

        void Print()
        {
            cout << "\nAddress:\n";
            cout << _AddressLine1 << endl;
            cout << _AddressLine2 << endl;
            cout << _City << endl;
            cout << _Country << endl;
        }
    };

public:
    void setFullName(string FullName) { _FullName = FullName; }
    string FullName() { return _FullName; }

    // Object of the Inner Class exposed as a public member of clsPerson
    clsAddress Address = clsAddress("", "", "", "");

    clsPerson(string FullName, string AddressLine1, string AddressLine2, string City, string Country)
    {
        _FullName = FullName;
        Address = clsAddress(AddressLine1, AddressLine2, City, Country);
    }

    void PrintInfo()
    {
        cout << "\nInfo:";
        cout << "\n=============================";
        cout << "\nFull Name    : " << _FullName;
        cout << "\nAddress Line1: " << Address.AddressLine1();
        cout << "\nAddress Line2: " << Address.AddressLine2();
        cout << "\nCity         : " << Address.City();
        cout << "\nCountry      : " << Address.Country();
        cout << "\n=============================" << endl;
    }
};

int main()
{
    clsPerson Person1("Mohammed Abu-Hadhoud", "Building 10", "Queen Rania Street", "Amman", "Jordan");
    Person1.Address.Print();
    Person1.PrintInfo();

    return 0;
}
```

## The `this` Pointer

Every object in C++ has access to its own memory address through an implicit pointer called **`this`**.

- Whenever an instance method is called on an object, the compiler secretly passes the **`this` pointer** pointing to the current invoking object.
- **Note:** `friend` functions and `static` methods **do not have a `this` pointer** because they are not tied to a specific object instance.

### Two Primary Use Cases for `this`

1. **Resolving Naming Collisions:** When a method/constructor parameter has the **exact same name** as a class member variable (e.g., `ID = ID;` is ambiguous, whereas `this->ID = ID;` clearly tells the compiler: _"assign parameter `ID` to this object's member `this->ID`"_).
2. **Passing the Current Object as an Argument:** You can dereference `this` using `*this` to pass the entire current object to another function or `static` method!

```cpp
#include <iostream>
using namespace std;

class clsEmployee
{
public:
    int ID;
    string Name;
    float Salary;

    clsEmployee(int ID, string Name, float Salary)
    {
        // Using 'this->' to distinguish the class member from the constructor parameter
        this->ID = ID;
        this->Name = Name;
        this->Salary = Salary;
    }

    static void Func1(clsEmployee Employee)
    {
        Employee.Print();
    }

    void Func2()
    {
        // Passing the current object (*this) to a static method
        Func1(*this);
    }

    void Print()
    {
        cout << ID << "  " << Name << "  " << Salary << endl;
    }
};

int main()
{
    clsEmployee Employee1(101, "Ali", 5000);
    Employee1.Print();
    Employee1.Func2();

    return 0;
}
```

## Separating Classes into Libraries

In real-world projects, you never put dozens of classes inside main.cpp.
Instead, every Class is placed in its own separate Header File (.h).

### Steps to Create a Class Header File in VS Code

(The course uses Visual Studio: Solution Explorer → Add → New Item → Header File)

1. Open the project folder: File → Open Folder.
2. Open Explorer (Ctrl+Shift+E).
3. Right-click in the empty area → New File.
4. Name it after the class WITH the extension (e.g., clsPerson.h, clsEmployee.h).
5. Write the class code inside the file manually.

### Essential Rules for Class Libraries

- Always include `#pragma once` at the very top of every .h file ...
- Self-contained includes ...
- Use double quotes `"clsEmployee.h"` for my own files, `< >` for standard libraries.
