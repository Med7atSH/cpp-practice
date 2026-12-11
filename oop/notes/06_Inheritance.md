# Third Principle of OOP: Inheritance

In the **clsEmployee** project we had to copy-paste almost the entire **clsPerson** class. What if we also need **clsStudent, clsDoctor or clsCustomer**? Copy-pasting code across classes makes maintenance a nightmare.

Inheritance allows a new class to automatically acquire (inherit) all **public** and **protected** members of an existing class with a single line of code, without copying anything!

### Key Terminology

- **Base Class** (or Super Class / Parent Class): the original class whose members are inherited (`clsPerson`)
- **Derived Class** (or Sub Class / Child Class): the new class that inherits from the Base Class and adds its own specialized members (`clsEmployee`)

### Benefits of Inheritance

- Code Reusability
- Easy Maintenance & Bug Fixing
- Faster Development

### Parameterized Constructor of the Base Class

Use the **Constructor Initializer List** (`: clsPerson(ID, FirstName, ...)`)

```cpp
clsDerived(................) : clsBase(var1, var2, ...)
```

The Derived Class Constructor receives all parameters (both of **clsPerson and clsEmployee**), forwards the Base Class parameters to **clsPerson(...)**, and initializes its own specific fields inside its body.

```cpp
#include <iostream>
using namespace std;

// (Assuming clsPerson from Lesson 19 with only the Parameterized Constructor)

class clsEmployee : public clsPerson
{
private:
    string _Title;
    string _Department;
    float _Salary;

public:
    // Derived Constructor takes 8 parameters and forwards the first 5 to clsPerson's Constructor
    clsEmployee(int ID, string FirstName, string LastName, string Email, string Phone,
                string Title, string Department, float Salary)
        : clsPerson(ID, FirstName, LastName, Email, Phone)
    {
        _Title = Title;
        _Department = Department;
        _Salary = Salary;
    };
}
```

[Project_3 Student inherit Person](Project_3_Student_Inherits_Person.md)

### Function Overriding

```cpp
class clsStudent : public clsPerson
{
    // ... (Private members, Constructor, and Properties from Project_3 Student inherit Person ) ...

public:
    // Function Overriding: Replaces clsPerson::Print() when called on a clsStudent object
    void Print()
    {
        cout << "\nInfo:";
        cout << "\n___________________";
        cout << "\nID        : " << ID();        // Accessed via public Getter of clsPerson
        cout << "\nFirstName : " << FirstName();
        cout << "\nLastName  : " << LastName();
        cout << "\nFull Name : " << FullName();
        cout << "\nEmail     : " << Email();
        cout << "\nPhone     : " << Phone();
        cout << "\nTitle     : " << _Title;      // Direct access to clsEmployee's own private fields
        cout << "\nDepartment: " << _Department;
        cout << "\nSalary    : " << _Salary;
        cout << "\n___________________\n";
    }
};
```

### Multi-Level Inheritance

A Derived Class acts as a Base Class for yet another Derived Class, forming a chain of inheritance:

$$\text{clsPerson (Base)} \longrightarrow \text{clsEmployee (Derived / Base)} \longrightarrow \text{clsDeveloper (Derived)}$$

- **`clsPerson`:** `ID`, `FirstName`, `LastName`, `FullName()`, `Email`, `Phone`, `SendEmail()`, `SendSMS()`, `Print()`
- **`clsEmployee` (inherits `clsPerson`):** Adds `Title`, `Department`, `Salary`, overrides `Print()`
- **`clsDeveloper` (inherits `clsEmployee`):** Adds `MainProgrammingLanguage`, overrides `Print()`

```cpp
#include <iostream>
using namespace std;
class clsC
{
private:
    int _Var1;
    void _Fun1() { cout << "Function 1"; }
protected:
    int Var2;
    void Fun2() { cout << "Function 2"; }
public:
    int Var3;
    void Fun3() { cout << "Function 3"; }
};
class clsD : public clsC
{
public:
    void Func1()
    {
        // Derived class can access Protected and Public members of Base class:
        cout << clsC::Var2;
        clsC::Fun2();
        cout << clsC::Var3;
        clsC::Fun3();
        // Cannot access _Var1 or _Fun1() because they are Private to clsC!
    }
};
```

### Inheritance Visibility Modes

```cpp
class DerivedClassName : <Visibility Mode> BaseClassName
```

| Base Class Member Access | `public` Inheritance (Most Common) | `protected` Inheritance           | `private` Inheritance           |
| ------------------------ | ---------------------------------- | --------------------------------- | ------------------------------- |
| **`private` Members**    | Inaccessible                       | Inaccessible                      | Inaccessible                    |
| **`protected` Members**  | Remain **`protected`** in Derived  | Remain **`protected`** in Derived | Become **`private`** in Derived |
| **`public` Members**     | Remain **`public`** in Derived     | Become **`protected`** in Derived | Become **`private`** in Derived |

## Types of Inheritance

### Standard Inheritance Types (Supported in Almost All OOP Languages)

1. **Single Inheritance:** Class `B` inherits from a single Base Class `A` (A→B).
2. **Multi-Level Inheritance:** Class `C` inherits from `B`, which inherits from `A` (A→B→C).
3. **Hierarchical Inheritance:** Multiple classes (`B`, `C`, `D`) all inherit from a single Base Class `A`.

### C++-Specific Inheritance Types (Not Supported as Classes in Java/C#)

4. **Multiple Inheritance:** A single class `C` inherits from **two or more Base Classes** (`A` and `B`) simultaneously.
5. **Hybrid (Multipath) Inheritance:** A combination of Multiple and Hierarchical inheritance (e.g., `B` and `C` inherit from `A`, and `D` inherits from both `B` and `C`).
    - _Note:_ Modern languages like Java and C# disallow Multiple Class Inheritance because it can cause ambiguity bugs (the "Diamond Problem"), using **Interfaces** instead.
