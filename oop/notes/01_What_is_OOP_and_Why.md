
---

### *(FP) Functional programming VS Object Oriented programming*

In Functional / procedural programming (FP), a program is built as a collection of functions and procedures where each function performs a task and we can call it whenever we need.

***

#### The problem with FP in Large Systems

When building a massive system using FP, you break the project down into thousands of small blocks. In large-scale projects, this creates major challenges:

+ You end up with **thousands of scattered functions**
+ It becomes impossible to remember all existing functions, leading developers to **accidentally rewrite the functions** that already exist
+ Maintaining and scaling the codebase becomes overwhelming

> Note: The problem is not the *massive number* of functions itself, but **how they are organized**

#### How OOP Changes Your Perspective

OOP shifts your thinking to mirror the *real world*. Instead of thinking **bottom-up** in terms of isolated actions (functions), you think **top-down**, _from the whole to the parts_, in terms of real-world Objects.

In a University system, what are the Objects you want to model?

+ Student
+ Course
+ Employee
+ Faculty or Department

Each Object is represented as a **Class** (Class Student...) and all related variables or Functions, whatever their number, are grouped neatly under the relevant class

#### Benefits of OOP

+ Organization
+ Code Reusability
+ Security & Access Control
+ Maintainability

> You Should Know That
>
> Method: Any function or procedure defined inside a class
>
> Members: all variables (Data Members) and functions (Methods) inside a class
