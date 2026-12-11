# Objects in Memory

When you create objects from the same class, did you ask yourself how they are stored in RAM?
- **Data Members**: Every object gets its own dedicated space in memory to store its independent data
	- Modifying `Person1.FirstName` does not affect `Person2.FirstName`.
- **Function Members (Methods)**: All Objects of the same class share a **single** copy of the methods in memory
	- There is no need to duplicate function code in RAM for every new object.

```cpp
#include <iostream>
using namespace std;
class clsPerson
{
public:
    string FirstName;
    string LastName;
    string FullName()
    {
        return FirstName + " " + LastName;
    }
};
int main()
{
    // Both objects have separate memory spaces for FirstName and LastName,
    // but share the same FullName() method in memory.
    clsPerson Person1, Person2;
    Person1.FirstName = "Mohammed";
    Person1.LastName = "Abu-Hadhoud";
    Person2.FirstName = "Saeed";
    Person2.LastName = "Omar";
    cout << "Person1: " << Person1.FullName() << endl;
    cout << "Person2: " << Person2.FullName() << endl;
    return 0;
}
```

# Static Members (Variables)

If you create 10 objects of a class, each object gets its own separate copy of data members in memory.
But if you declare a variable with the **static** keyword:
* Only one single copy of that variable is created in memory and shared among all objects of that class.
* It belongs to the Class itself, not to any individual object (in languages like C# or .NET, it is called a *Shared Variable*).
* If one object modifies a **static** variable, all other objects immediately see the updated value because they all point to the same memory address.
* Initialization Rule: A non-const **static** data member must be initialized outside the class definition in the global scope using the scope resolution operator (**::**)

```cpp
#include <iostream>
using namespace std;

class clsA
{
public:
    int var;            // Instance Variable: Each object has its own separate copy
    static int counter; // Static Variable: One shared copy in memory for the entire class

    clsA()
    {
        // Every time a new object is created, increment the shared counter
        counter++;
    }

    void Print()
    {
        cout << "\nvar     = " << var << endl;
        cout << "counter = " << counter << endl;
    }
};

// Static variable initialization outside the class (Global Scope)
int clsA::counter = 0;

int main()
{
    // Creating 3 objects increments 'counter' 3 times (counter = 3)
    clsA A1, A2, A3;

    A1.var = 10;
    A2.var = 20;
    A3.var = 30;

    A1.Print();
    A2.Print();
    A3.Print();

    // Modifying the static variable via A1 changes it for A2 and A3 as well!
    A1.counter = 500;
    cout << "\nAfter changing the static member 'counter' in one object:\n";

    A1.Print();
    A2.Print();
    A3.Print();

    return 0;
}
```

# Static Methods (Functions)

Like Static Variables, you can define Static Methods (functions) inside a class using the **static** keyword.
* **Calling Without an Object:** Static methods can be called **directly at the Class level** using the scope resolution operator (`clsB::Function1();`) without needing to instantiate an object first! (They can also be called via an object like `B1.Function1();`).

* **Crucial Restriction:** A **static** method can only access **static** data members and other **static** methods. It cannot access non-static (instance) members because non-static members require an object to exist in memory first, whereas a static method can be called when no objects exist at all.

```cpp
#include <iostream>
using namespace std;

class clsB
{
public:
    static int Function1()
    {
        return 10;
    }

    int Function2()
    {
        return 20;
    }
};

int main()
{
    // Calling the static method directly via the Class name (No Object needed!)
    cout << clsB::Function1() << endl;

    // You can also call static methods via an Object, alongside normal methods
    clsB B1, B2;
    cout << B1.Function1() << endl;
    cout << B1.Function2() << endl;
    cout << B2.Function1() << endl;

    return 0;
}
```

## Now We Need To Practice, Let's Go

## Person & Employee Exercises

### Exercise 1: `clsPerson` Class

#### Project Requirements

Build a complete `clsPerson` class containing:

- Private data members: `_ID`, `_FirstName`, `_LastName`, `_Email`, `_Phone`.
- Parameterized constructor to initialize all fields.
- Read-Only property for `ID()`, and Read/Write properties (`Set`/`Get`) for all other fields, plus a `FullName()` method.
- Methods: `Print()`, `SendEmail(Subject, Body)`, and `SendSMS(TextMessage)`.

> *Note: Don't worry, your understanding will get better through the two projects*

[Project_1 Person](Project_1_Person_Class.md)

[Project_2 Employee](Project_2_Employee_Class.md)
