## Passing Objects to Functions (ByVal vs. ByRef)

Objects can be passed like `int` or `string`:

- Passing by value (`void Fun1(clsA A1)`)
- Passing by Reference (`void Fun1(clsA &A1)`)

```cpp
#include <iostream>
using namespace std;

class clsA
{
public:
    int x;
    void Print() { cout << "The value of x = " << x << endl; }
};

// Passed by Value: Changes only affect the local copy
void Fun1(clsA A1)
{
    A1.x = 100;
}

// Passed by Reference (&): Changes directly modify the original object
void Fun2(clsA &A1)
{
    A1.x = 200;
}

int main()
{
    clsA A1;
    A1.x = 50;
    cout << "A.x before calling Fun1:\n";
    A1.Print(); // 50

    Fun1(A1);
    cout << "\nA.x after calling Fun1 (ByVal):\n";
    A1.Print(); // Still 50

    Fun2(A1);
    cout << "\nA.x after calling Fun2 (ByRef):\n";
    A1.Print(); // Updated to 200!

    return 0;
}
```

---

## Objects and `std::vector`

You can create a `vector` of objects too:

```cpp
#include <iostream>
#include <vector>
using namespace std;

class clsA
{
public:
    int x;

    clsA(int value)
    {
        x = value;
    }

    void Print()
    {
        cout << "The value of x = " << x << endl;
    }
};

int main()
{
    vector<clsA> v1;
    short NumberOfObjects = 5;

    // Instantiating and pushing objects into the vector
    for (int i = 0; i < NumberOfObjects; i++)
    {
        v1.push_back(clsA(i));
    }

    // Printing objects via standard index loop (or ranged loop: for (clsA &A : v1))
    for (int i = 0; i < NumberOfObjects; i++)
    {
        v1[i].Print();
    }

    return 0;
}
```

---

## Objects and Dynamic Arrays (`new` and `delete[]`)

To allocate a dynamic array of objects on the heap using `new clsA[NumberOfObjects]`, **the class MUST have a Default (no-argument) Constructor** because `new clsA[N]` initially constructs N default objects in memory before you loop through to assign parameterized values.

```cpp
#include <iostream>
using namespace std;

class clsA
{
public:
    int x;

    // Dummy Default Constructor (Required when creating an uninitialized array of objects!)
    clsA() {}

    // Parameterized Constructor
    clsA(int value)
    {
        x = value;
    }

    void Print()
    {
        cout << "The value of x = " << x << endl;
    }
};

int main()
{
    short NumberOfObjects = 5;

    // Allocating dynamic array of objects on the heap (calls Default Constructor 5 times)
    clsA* arrA = new clsA[NumberOfObjects];

    // Populating each array element using the Parameterized Constructor
    for (int i = 0; i < NumberOfObjects; i++)
    {
        arrA[i] = clsA(i);
    }

    for (int i = 0; i < NumberOfObjects; i++)
    {
        arrA[i].Print();
    }

    // Always free dynamic arrays with delete[]
    delete[] arrA;

    return 0;
}
```

---

## Static Array Initialization with Parameterized Constructors

If you know the exact elements at compile time, you can initialize a fixed array of objects directly using an initializer list `{ clsA(10), clsA(20), clsA(30) }` without needing a default constructor:

```cpp
#include <iostream>
using namespace std;

class clsA
{
public:
    int x;

    clsA(int value)
    {
        x = value;
    }

    void Print()
    {
        cout << "The value of x = " << x << endl;
    }
};

int main()
{
    // Directly initializing 3 array elements via the Parameterized Constructor
    clsA obj[] = { clsA(10), clsA(20), clsA(30) };

    for (int i = 0; i < 3; i++)
    {
        obj[i].Print();
    }

    return 0;
}
```
