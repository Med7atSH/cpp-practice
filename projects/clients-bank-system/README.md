# Clients Bank System

A console bank management program written in C++. Several users can have their own account, and each user manages a separate list of clients.

## Features

- **Users:** create a user, log in, and list the existing users
- **Clients (per user):** add, update, delete, find, and list clients
- **Transactions:** deposit, withdraw, and show the total balances

## Build and run

The program is a single file: `UsersClientsBank.cpp`. It needs a C++ compiler (tested with `-std=c++17`).

**With g++ (for example MinGW on Windows):**

```
g++ -std=c++17 UsersClientsBank.cpp -o clients-bank
.\clients-bank.exe
```

**With Visual Studio:** create an empty C++ console project, add `UsersClientsBank.cpp` to it, then build and run.

## Data files

The program stores its data in text files, created in the folder you run it from:

- one file for the users
- one file per user for that user's clients

These files are not part of the repository (they are listed in the root `.gitignore`), so the program starts with no users the first time you run it.

## Limitations

- Passwords are stored as plain text. This is a learning project and is not meant for real use.
- It uses `system("cls")` and `system("pause")`, so it targets Windows.
