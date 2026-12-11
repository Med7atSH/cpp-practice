### Upcasting vs. Downcasting

Casting means converting one datatype into another (like int to double).
In OOP inheritance, casting works with **Pointers** between Base and Derived classes:

#### 1. Upcasting (Allowed & Safe)

- Every `clsEmployee` is a `clsPerson`, so a `clsPerson` pointer can safely point to:

```cpp
clsEmployee Employee1;
clsPerson* Person1 = &Employee1; // Upcasting
```

A `clsPerson` pointer can safely point to `Employee1` and access all the `clsPerson` members inside it.

#### 2. Downcasting (Disallowed / Unsafe)

- **Definition:** Attempting to point a **Derived Class pointer** to a **Base Class object**:

    ```cpp
    clsPerson Person2;
    // clsEmployee* Employee2 = &Person2; // ERROR: Downcasting is not allowed!
    ```

- **Why does it fail?** A `clsPerson` object in memory **does not have** the extra members of `clsEmployee` (`Title`, `Salary`, `Department`). If a `clsEmployee*` pointer tried to access `Employee2->Salary`, that memory wouldn't exist!

### Virtual Functions

Problem 1
- Upcasting without `virtual` in case you have an override function with the **same signature (name, parameters)**

```cpp
#include <iostream>
using namespace std;

class clsPerson
{
public:
    // virtual: the version to run is chosen at runtime, based on the ACTUAL object
    virtual void Print()
    {
        cout << "Hi, i'm a person!\n ";
    }
};

class clsEmployee : public clsPerson
{
public:
    // Override: same name + same parameters as the base function.
    // It is virtual automatically (inherited from the base).
    void Print()
    {
        cout << "Hi, I'm an Employee\n";
    }
};

class clsStudent : public clsPerson
{
public:
    void Print()
    {
        cout << "Hi, I'm a student\n";
    }
};

int main()
{
    clsEmployee Employee1;
    clsStudent Student1;

    Employee1.Print();   // Hi, I'm an Employee
    Student1.Print();    // Hi, I'm a student

    clsPerson* Person1 = &Employee1;   // Upcasting: an Employee is a Person
    clsPerson* Person2 = &Student1;    // Upcasting

    Person1->Print();   // Hi, I'm an Employee  (because Print is virtual)
    Person2->Print();   // Hi, I'm a student    (because Print is virtual)

    system("pause>0");
    return 0;
}
```

**What `virtual` does**
- Without it, `Person1->Print()` is chosen by the **pointer type** (`clsPerson*`) at compile time.
- With it, the call is chosen by the **actual object** at runtime.

**Rules**

1. Write `virtual` in the **base class**. Derived versions become virtual automatically.
2. The derived function needs the **same signature** (name + parameters) to override. A different signature creates a new function, not an override.
3. If the derived class doesn't define the function, the base version runs.
4. Works with references too: `clsPerson& r = Employee1; r.Print();`

**What if we remove `virtual`?**

The last two lines would both print `Hi, i'm a person!`.

**Behind the scenes (short):** a class with virtual functions gets a hidden table (vtable) of function pointers. Each object holds a hidden pointer to its class's table, and a virtual call follows that pointer at runtime.

#### Extra: simple example (Animal)

**Problem: without `virtual`**

```cpp
#include <iostream>
using namespace std;

class Animal
{
public:
    void Speak() { cout << "..." << endl; }
};

class Dog : public Animal
{
public:
    void Speak() { cout << "Woof" << endl; }
};

int main()
{
    Dog d;
    Animal* p = &d;   // allowed: a Dog is an Animal

    d.Speak();    // Woof
    p->Speak();   // ...
}
```

The compiler picks the function based on the **type of the pointer** at compile time, not the type of the object it points to.

**Fix: with `virtual`**

```cpp
#include <iostream>
using namespace std;

class Animal
{
public:
    virtual void Speak() { cout << "..." << endl; }   // virtual added here
};

class Dog : public Animal
{
public:
    void Speak() { cout << "Woof" << endl; }
};

class Cat : public Animal
{
public:
    void Speak() { cout << "Meow" << endl; }
};

int main()
{
    Dog d;
    Cat c;

    Animal* p = &d;
    p->Speak();   // Woof  (was "..." before)

    p = &c;
    p->Speak();   // Meow
}
```

The compiler no longer decides at compile time. It waits until runtime, checks the actual object, and calls that class's version. This is called **dynamic binding**.

### Static-Early Binding vs Dynamic-Late Binding

Same classes as above. Only `main` has comments:

```cpp
int main()
{
    clsEmployee Employee1;
    clsStudent Student1;

    // Early-Static Binding: decided at compile time
    Employee1.Print();
    Student1.Print();

    clsPerson* Person1 = &Employee1;
    clsPerson* Person2 = &Student1;

    // Late-Dynamic Binding: decided at runtime
    Person1->Print();
    Person2->Print();
}
```

| | Early / Static Binding | Late / Dynamic Binding |
|---|---|---|
| Decided at | Compile time | Runtime |
| Based on | The type the compiler sees | The actual object |
| In this code | `Employee1.Print()` | `Person1->Print()` |
| Needs `virtual`? | No | Yes |

- Calling directly on an object: the compiler already knows its exact type, so it's early binding, even if the function is virtual.
- Dynamic binding needs **both**: a `virtual` function **and** a call through a **pointer or reference**.
- Dynamic binding costs a little more (the vtable lookup), which is the price of flexibility.

---

## Fourth Principle **Polymorphism**

The word **Polymorphism** comes from Greek: _Poly_ ("Many") + _Morphism_ ("Forms") = **"Many Forms"**.

- In OOP, Polymorphism allows a single function name, operator, or interface to behave differently depending on the context or the type of object invoking it.

### How Polymorphism is Achieved in C++

1. **Compile-Time Polymorphism:**
    - **Function Overloading:** Multiple functions sharing the same name but taking different parameter types or counts.
    - **Operator Overloading:** An operator like `+` performing integer addition (`5 + 10`) in one context and string concatenation (`"Hello " + "World"`) in another.
2. **Run-Time Polymorphism:**
    - **Function Overriding + Virtual Functions:** A Base Class pointer calling the appropriate Derived Class method at runtime.

## Pure Virtual Functions and Abstract Classes

#### **Pure Virtual Function Syntax:**

A `virtual` function with no body `{}` that ends with `= 0;`:

```cpp
virtual void Dial(string PhoneNumber) = 0;
```

#### **What is an Abstract Class / Interface?**

Any class that contains **at least one Pure Virtual Function** automatically becomes an **Abstract Class**.
- **Rules of an Abstract Class:**
    1. **You CANNOT instantiate an object** directly from an Abstract Class (`clsMobile m1;` gives a compiler error).
    2. It acts strictly as a **Contract** for inheritance.
    3. Any Derived Class that inherits from an Abstract Class **must implement (override) all of its Pure Virtual Functions**; otherwise, the Derived Class also becomes abstract and cannot be instantiated!
    4. A Derived Class is free to add its own extra methods on top of the required contract methods.

```cpp
#include <iostream>
using namespace std;
// Abstract Class / Interface / Contract
class clsMobile
{
public:
    // Pure Virtual Functions (= 0 means no implementation body here)
    virtual void Dial(string PhoneNumber) = 0;
    virtual void SendSMS(string PhoneNumber, string Text) = 0;
    virtual void TakePicture() = 0;
};

class clsiPhone : public clsMobile
{
public:
    // clsiPhone signed the contract with clsMobile, so it MUST implement all 3 methods:
    void Dial(string PhoneNumber)
    {
        // iPhone-specific dialing implementation
    }
    void SendSMS(string PhoneNumber, string Text)
    {
        // iPhone-specific SMS implementation
    }
    void TakePicture()
    {
        // iPhone-specific camera implementation
    }
    // Derived class can also add its own extra methods beyond the contract
    void MyOwnMethod()
    {
    }
};

class clsSamsungNote10 : public clsMobile
{
public:
    void Dial(string PhoneNumber) {}
    void SendSMS(string PhoneNumber, string Text) {}
    void TakePicture() {}
};

int main()
{
    // clsMobile Mobile1; // ERROR: Cannot instantiate an Abstract Class!

    clsiPhone iPhone1;
    clsSamsungNote10 Note10;

    return 0;
}
```

[Project_4 Person_Polymorphism](Project_4_Person_Polymorphism.md)
