# Understanding Classes vs Objects

Before you can create an **Object**, you must first define its blueprint: a **class**

+ The word class comes from *classification*, because you classify and group related code together

> **Example:** In C++, `string` is actually a built-in class!
> Every time you declare `string S1;`, you are creating an **Object** (`S1`) of the `string` class.

```cpp
#include <iostream>
using namespace std;

class ClsPerson
{
    // Everything inside a class is PRIVATE by default
    // it means for internal use only.
    // Even if you omit the 'private:' keyword here, 'x' is still private.

private:
    int x;

public:
    string FirstName;
    string LastName:

    string FullName()
    {
        return FirstName + " " + LastName
    }

}

int main()
{
    // Person1 is an Object of clsPerson
    clsPerson Person1;
    Person1.FirstName = "Medhat";
    Person1.LastName = "Sharaf";
    cout << Person1.FullName() << endl;

}
```

## A **class** is a template that groups related **Members**.

Class `Members` are divided into two categories:

1. **Data Members (Attributes):** Any variable declared inside the class to hold data. They act like global variables *within the scope of that class*.

2. **Function Members (Methods):** Any function or procedure declared inside the class to perform operations on the data.

```cpp
class clsPerson
{
private:
    int x; // Private Data Member

public:
    // Public Data Members (accessible across all methods inside the class)
    string FirstName;
    string LastName;

    // Function Member (Method)
    string FullName()
    {
        return FirstName + " " + LastName;
    }
};
```

## **Access Specifiers** control who can use the data and functions inside a class.

### There Are Three Access Modifiers

1. **`private`:** Accessible **only within the class itself**. Used for internal helper variables/functions and to protect data from unauthorized external changes.
2. **`protected`:** Accessible **within the class itself AND inside any class that inherits from it**. Cannot be accessed externally via an object.
3. **`public`:** Accessible **from anywhere**—inside the class, inside derived classes, and externally via objects.

```cpp
#include <iostream>
using namespace std;

class clsPerson
{
private:
    // Only accessible inside clsPerson (for internal preparation and security)
    int Variable1 = 5;
    int Function1()
    {
        return 40;
    }

protected:
    // Accessible inside clsPerson and any class that inherits from clsPerson
    int Variable2 = 100;
    int Function2()
    {
        return 50;
    }

public:
    // Accessible everywhere (inside, inherited classes, and outside via Objects)
    string FirstName;
    string LastName;

    string FullName()
    {
        return FirstName + " " + LastName;
    }

    float Function3()
    {
        // Inside the class, we can freely access private and protected members!
        return Function1() * Variable1 * Variable2;
    }
};

int main()
{
    clsPerson Person1;
    Person1.FirstName = "Mohammed";
    Person1.LastName = "Abu-Hadhoud";

    cout << "Person1: " << Person1.FullName() << endl;
    cout << Person1.Function3() << endl;

    return 0;
}
```
