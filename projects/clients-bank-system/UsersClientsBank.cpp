#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <cmath>
using namespace std;

const string USERS_FILE = "UsersData.txt";
const double MAX_MONEY = 1000000000000.0; // biggest single amount accepted (1e12)
struct stClient
{
    size_t UserIND = 0;
    string AccountNum;
    string Name;
    string PhoneNum;
    string PinCode;
    double Balance = 0;
};
struct stUsers
{
    string Name = "";
    string PassWord = "";
    size_t pos = 0;
    string DataFile = "";
    vector<stClient> AllClients;
};
vector<stUsers> AllUsers;
string PadString(string text, int width, char fillChar = ' ')
{
    if ((int)text.length() < width)
        text += string(width - text.length(), fillChar);

    return text;
}
vector<string> split(string s, char c = '|')
{

    size_t pos = 0;
    vector<string> ClientsDetails;
    while ((pos = s.find(c)) != std::string::npos)
    {
        ClientsDetails.push_back(s.substr(0, pos));
        s.erase(0, pos + 1);
    }

    ClientsDetails.push_back(s);
    return ClientsDetails;
}
string trim(const string &s)
{
    const string spaces = " \t\r\n"; // also strips a stray \r from files saved with Windows line endings
    size_t a = s.find_first_not_of(spaces);
    if (a == string::npos)
    {
        return "";
    }
    size_t b = s.find_last_not_of(spaces);
    return s.substr(a, b - a + 1);
}

// ---------- screen + input helpers ----------
void ClearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
// Every input in the program is read as a whole line, so nothing is left in the buffer.
string ReadLine()
{
    string line;
    if (!getline(cin, line))
        exit(0); // input closed (Ctrl+Z / Ctrl+D): stop instead of looping forever
    return line;
}
void PauseScreen()
{
    cout << "Press Enter to continue . . . ";
    ReadLine();
}
int ReadInt(const string &prompt, int lo, int hi)
{
    cout << prompt;
    while (true)
    {
        string line = trim(ReadLine());
        size_t used = 0;
        try
        {
            int v = stoi(line, &used);
            if (used == line.size() && v >= lo && v <= hi)
                return v;
        }
        catch (const exception &)
        {
        }
        cout << "invalid input, enter a number from " << lo << " to " << hi << " : ";
    }
}
string FormatMoney(double value)
{
    ostringstream out;
    out << fixed << setprecision(2) << value;
    return out.str();
}
double Round2(double v)
{
    return round(v * 100.0) / 100.0;
}
double ReadMoney(const string &prompt, double minValue, double maxValue = MAX_MONEY)
{
    if (maxValue > MAX_MONEY)
        maxValue = MAX_MONEY;
    cout << prompt;
    while (true)
    {
        string line = trim(ReadLine());
        size_t used = 0;
        try
        {
            double v = stod(line, &used);
            if (used == line.size() && isfinite(v))
            {
                v = Round2(v);
                if (v >= minValue && v <= maxValue)
                    return v;
            }
        }
        catch (const exception &)
        {
        }
        cout << "invalid input, enter an amount between " << FormatMoney(minValue) << " and " << FormatMoney(maxValue) << " : ";
    }
}
// a text field that is saved in a data file, so it can't contain the separator |
string ReadField(const string &prompt, bool allowEmpty = true)
{
    while (true)
    {
        cout << prompt;
        string s = trim(ReadLine());
        if (s.find('|') != string::npos)
            cout << "the character | is not allowed, pls try again\n";
        else if (s.empty() && !allowEmpty)
            cout << "this field can't be empty, pls try again\n";
        else
            return s;
    }
}
bool Confirm(const string &question)
{
    cout << question << " (y/n) : ";
    while (true)
    {
        string a = trim(ReadLine());
        if (a == "y" || a == "Y")
            return true;
        if (a == "n" || a == "N")
            return false;
        cout << "pls enter y or n : ";
    }
}

// ---------- users ----------
stUsers strtorecUser(string struser, size_t pos)
{
    vector<string> userinfo = split(struser);
    stUsers user;
    if (userinfo.size() < 3)
        return user; // blank or malformed line: the empty Name tells the caller to skip it
    user.Name = trim(userinfo[0]);
    user.PassWord = trim(userinfo[1]);
    user.DataFile = trim(userinfo[2]);
    user.pos = pos;
    if (user.Name.empty() || user.PassWord.empty() || user.DataFile.empty())
        return stUsers();
    return user;
}
string rectostrUser(stUsers recUser)
{
    string struser = "";
    struser += PadString(recUser.Name, 30) + "|";
    struser += PadString(recUser.PassWord, 20) + "|";
    struser += PadString(recUser.DataFile, 20) + "|";
    struser += PadString(to_string(recUser.pos), 10) + "|";
    return struser;
}
void UpdateUsersFile()
{
    fstream UsersFile;
    UsersFile.open(USERS_FILE, ios::out);
    if (UsersFile.is_open())
    {
        for (auto &&i : AllUsers)
        {
            UsersFile << rectostrUser(i) << endl;
        }
    }
    else
        cout << "Error: could not open " << USERS_FILE << " for writing.\n";
}
stClient strtorecClient(string strclient)
{
    vector<string> clientinfo = split(strclient);
    if (clientinfo.size() < 5)
        return stClient(); // blank or malformed line: the empty AccountNum tells the caller to skip it
    stClient client;
    client.AccountNum = trim(clientinfo[0]);
    client.Name = trim(clientinfo[1]);
    client.PhoneNum = trim(clientinfo[2]);
    client.PinCode = trim(clientinfo[3]);
    string balance = trim(clientinfo[4]);
    try
    {
        size_t used = 0;
        client.Balance = stod(balance, &used);
        if (used != balance.size() || !isfinite(client.Balance))
            return stClient();
    }
    catch (const exception &)
    {
        return stClient();
    }
    return client;
}
// true when a user with this name already exists
bool UserExists(string name)
{
    for (auto &&i : AllUsers)
    {
        if (i.Name == name)
            return true;
    }
    return false;
}
void LoadAllUsers()
{
    AllUsers.clear();
    fstream UserData;
    UserData.open(USERS_FILE, ios::in);
    if (UserData.is_open())
    {
        string line;
        while (getline(UserData, line))
        {
            if (trim(line).empty())
                continue;
            stUsers user = strtorecUser(line, AllUsers.size());
            if (user.Name.empty())
            {
                cout << "Warning: skipped a malformed line in " << USERS_FILE << "\n";
                continue;
            }
            AllUsers.push_back(user);
        }
    }
    else
        cout << "Note: " << USERS_FILE << " not found , starting with and empty list \n";
    UserData.close();
}
int UsersMenu()
{
    cout << "==================================================\n";
    cout << "                      users Menu                  \n";
    cout << "==================================================\n";
    cout << "         [1] Login.             \n";
    cout << "         [2] New User.          \n";
    return ReadInt("pls choose [ 1 to 2 ] : ", 1, 2);
}
stUsers FindUserByName(string name)
{
    for (auto &&i : AllUsers)
    {
        if (i.Name == name)
            return i;
    }
    return stUsers();
}
string GetUserName()
{
    cout << "pls enter a user : ";
    return trim(ReadLine());
}
// user name rule: English letters and numbers only
bool IsValidUserName(const string &name)
{
    if (name.empty())
        return false;
    for (char c : name)
    {
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        if (!ok)
            return false;
    }
    return true;
}
// the password is saved in a | separated file, so no | and no spaces
bool IsValidPassword(const string &pass)
{
    if (pass.empty())
        return false;
    for (char c : pass)
    {
        if (c == '|' || isspace((unsigned char)c))
            return false;
    }
    return true;
}
void CreatUser()
{
    stUsers user;
    int attempts = 3;
    string name;
    while (true)
    {
        name = GetUserName();
        string error = "";
        if (!IsValidUserName(name))
            error = "User name must contain English letters and numbers only";
        else if (UserExists(name))
            error = "User name is unavailable";
        if (error == "")
            break;
        attempts--;
        if (attempts == 0)
        {
            cout << error << " , no more chances left we are sorry:(" << endl;
            return;
        }
        cout << error << " , pls try again :(\n";
        cout << "u still have " << attempts << " chances to try :)\n";
    }

    string pass;
    while (true)
    {
        cout << "creat a new password : ";
        pass = trim(ReadLine());
        if (IsValidPassword(pass))
            break;
        cout << "the password can't be empty and can't contain spaces or the | character\n";
    }
    user.Name = name;
    user.PassWord = pass;
    user.pos = AllUsers.size();
    user.DataFile = user.Name + to_string(user.pos) + "_MD.txt";
    AllUsers.push_back(user);
    UpdateUsersFile();
    cout << "User created successfully :)\n";
}
stUsers LogIn()
{
    stUsers user;
    int attempts = 3;
    string name = GetUserName();
    while (!UserExists(name))
    {
        if (attempts == 0)
        {
            cout << "User name is NOT FOUND no more chances left we are sorry:(" << endl;
            return user;
        }
        attempts--;
        cout << "User\" " << name << "\" NOT FOUND pls try again :(\n";
        cout << "u still have " << attempts << " chances to try :)\n";
        name = GetUserName();
    }
    user = FindUserByName(name);
    int counter = 3;
    string pass;
    cout << "enter the pass word of the user :";
    pass = trim(ReadLine());
    while (pass != user.PassWord)
    {
        if (!counter)
        {
            cout << "we are sorry no more chances left for u :(\n";
            return stUsers();
        }
        counter--;
        cout << "wrong pass word pls try again :( ,u still have " << counter << " chances \n";
        cout << "enter the pass word of the user :";
        pass = trim(ReadLine());
    }
    return user;
}
int ShowMainMenu()
{

    cout << "==================================================\n";
    cout << "                      Main Menu                   \n";
    cout << "==================================================\n";
    cout << "         [1] Show Client list.  \n";
    cout << "         [2] Add New Client.    \n";
    cout << "         [3] Find Client.       \n";
    cout << "         [4] Delete client.     \n";
    cout << "         [5] Update client info.\n";
    cout << "         [6] Transactions.      \n";
    cout << "         [7] Users.             \n";
    cout << "         [8] Logout.            \n";
    cout << "         [9] Exit.              \n";
    cout << "==================================================\n";
    return ReadInt("what do u wanna to do ? [ 1 to 9 ] : ", 1, 9);
}

// ---------- clients ----------
vector<stClient> LoadClientsFromUserDataFile(stUsers user)
{
    vector<stClient> UsersClient;
    fstream ClientData;
    ClientData.open(user.DataFile, ios::in);
    if (ClientData.is_open())
    {
        string line;
        while (getline(ClientData, line))
        {
            if (trim(line).empty())
                continue;
            stClient client = strtorecClient(line);
            if (client.AccountNum.empty())
            {
                cout << "Warning: skipped a malformed line in " << user.DataFile << "\n";
                continue;
            }
            UsersClient.push_back(client);
        }
    }
    return UsersClient;
}
string GetAccountNumber()
{
    return ReadField("pls enter account number : ", false);
}
string ConvertRecordtoString(const stClient &Client)
{

    string strClient = "";
    strClient += PadString(Client.AccountNum, 20) + "|";
    strClient += PadString(Client.Name, 30) + "|";
    strClient += PadString(Client.PhoneNum, 20) + "|";
    strClient += PadString(Client.PinCode, 20) + "|";
    strClient += PadString(FormatMoney(Client.Balance), 20);
    return strClient;
}
void PrintClient(const stClient &Client)
{
    cout << left << setw(20) << "Account Number : " << Client.AccountNum << "\n";
    cout << left << setw(20) << "Client Name : " << Client.Name << "\n";
    cout << left << setw(20) << "Phone Number : " << Client.PhoneNum << "\n";
    cout << left << setw(20) << "Pin code : " << Client.PinCode << "\n";
    cout << left << setw(20) << "Balance : " << FormatMoney(Client.Balance) << "\n";
}

void showClientList(vector<stClient> &clients)
{

    cout << "Client list (" << clients.size() << ") client(s).\n";
    cout << "________________________________________________________\n";
    cout << left << setw(20) << "Account Number " << "| ";
    cout << left << setw(30) << "Name " << "| ";
    cout << left << setw(20) << "Phone Number  " << "| ";
    cout << left << setw(20) << "PinCode " << "| ";
    cout << left << setw(20) << "balance " << "|\n";
    cout << "________________________________________________________\n";
    for (auto &&i : clients)
    {
        cout << left << setw(20) << i.AccountNum << "| ";
        cout << left << setw(30) << i.Name << "| ";
        cout << left << setw(20) << i.PhoneNum << "| ";
        cout << left << setw(20) << i.PinCode << "| ";
        cout << left << setw(20) << FormatMoney(i.Balance) << "|\n";
    }
}
string FindClientByAccountNumber(string accountnum, vector<stClient> &clients, bool NeedP = false, bool NeedI = false)
{

    string iclient;
    for (size_t i = 0; i < clients.size(); i++)
    {
        if (clients[i].AccountNum == accountnum)
        {
            if (!NeedP && !NeedI)
                return clients[i].AccountNum;
            if (NeedP)
                return to_string(i);
            if (NeedI)
            {
                stClient client = clients[i];
                return ConvertRecordtoString(client);
            }
        }
    }
    return "";
}
// true if another client already uses this account number.
// ignoreIndex = the client being edited, so he is allowed to keep his own number (-1 = nobody)
bool AccountExists(const string &accountnum, const vector<stClient> &clients, int ignoreIndex = -1)
{
    for (size_t i = 0; i < clients.size(); i++)
    {
        if ((int)i != ignoreIndex && clients[i].AccountNum == accountnum)
            return true;
    }
    return false;
}
stClient GetClient(vector<stClient> &clients, int currentIndex = -1)
{
    stClient NewClient;
    string accountnum = GetAccountNumber();
    while (AccountExists(accountnum, clients, currentIndex))
    {
        cout << "account number is already exist ,pls try again  :( \n";
        accountnum = GetAccountNumber();
    }
    NewClient.AccountNum = accountnum;
    NewClient.Name = ReadField("enter ur name :");
    NewClient.PhoneNum = ReadField("enter ur phone number :");
    NewClient.PinCode = ReadField("enter ur pin code :");
    NewClient.Balance = ReadMoney("enter ur balance :", 0);
    return NewClient;
}

void AppendClientToData(stUsers user, vector<stClient> &clients)
{
    stClient NewClient = GetClient(clients);
    clients.push_back(NewClient);
    fstream ClientsData;
    ClientsData.open(user.DataFile, ios::out | ios::app);
    if (!ClientsData.is_open())
    {
        cout << "Error: could not open " << user.DataFile << " for writing.\n";
        return;
    }
    ClientsData << ConvertRecordtoString(NewClient) << endl;
    ClientsData.close();
    if (Confirm("do u wanna to add one more client"))
        AppendClientToData(user, clients);
    else
        return;
}
void UpdateClientsDate(stUsers user, vector<stClient> &clients)
{
    fstream ClientsData;
    ClientsData.open(user.DataFile, ios::out);
    if (!ClientsData.is_open())
    {
        cout << "Error: could not open " << user.DataFile << " for writing.\n";
        return;
    }
    for (auto &&i : clients)
    {
        ClientsData << ConvertRecordtoString(i) << endl;
    }
    ClientsData.close();
}

void DeleteClientFromDate(stUsers user, vector<stClient> &clients)
{

    int attempts = 3;
    string strpos = (FindClientByAccountNumber(GetAccountNumber(), clients, true));
    while (strpos == "")
    {
        attempts--;
        if (attempts < 0)
        {
            cout << "Account not found, no more chances left, we are sorry :(" << endl;
            return;
        }
        cout << "Account Number NOT FOUND pls try again \n ";
        strpos = (FindClientByAccountNumber(GetAccountNumber(), clients, true));
    }
    int pos = stoi(strpos);
    cout << "the following client will be deleted : \n";
    PrintClient(clients[pos]);
    if (!Confirm("are u sure u want to delete this client"))
    {
        cout << "Deleting cancelled \n";
        return;
    }
    clients.erase(clients.begin() + pos);
    UpdateClientsDate(user, clients);
    cout << "Deleting done successfully :) \n";

    return;
}
void UpdateClientInfo(stUsers user, vector<stClient> &clients)
{

    int attempts = 3;
    string strpos = (FindClientByAccountNumber(GetAccountNumber(), clients, true));
    while (strpos == "")
    {
        attempts--;
        if (attempts < 0)
        {
            cout << "Account not found, no more chances left, we are sorry :(" << endl;
            return;
        }
        cout << "Account not found, pls try again, u still have " << attempts << " chances\n";
        strpos = FindClientByAccountNumber(GetAccountNumber(), clients, true);
    }
    int pos = stoi(strpos);
    cout << "enter the new data (type the same account number to keep it) : \n";
    clients[pos] = GetClient(clients, pos);
    cout << "Client Update Successfully  :) \n";
    cout << "The new Client : \n";
    PrintClient(clients[pos]);
    UpdateClientsDate(user, clients);
}

int TransactionsOption()
{
    cout << "==================================================\n";
    cout << "              Transactions Menu Screen            \n";
    cout << "==================================================\n";
    cout << "         [1] Deposit.           \n";
    cout << "         [2] Withdraw.          \n";
    cout << "         [3] All Balance.       \n";
    cout << "         [4] Main Menu.         \n";
    cout << "==================================================\n";
    return ReadInt("pls choose [ 1 to 4 ] : ", 1, 4);
}
void Deposit(stUsers user, vector<stClient> &clients)
{
    int attempts = 3;
    string strpos = FindClientByAccountNumber(GetAccountNumber(), clients, true, false);
    while (strpos == "")
    {
        attempts--;
        if (attempts < 0)
        {
            cout << "Account not found, no more chances left, we are sorry :(" << endl;
            return;
        }
        cout << "Account not found, pls try again, u still have " << attempts << " chances\n";
        strpos = FindClientByAccountNumber(GetAccountNumber(), clients, true, false);
    }

    int pos = stoi(strpos);
    stClient &Client = clients[pos];
    cout << "the following are the client details : \n";
    PrintClient(Client);
    cout << "==================================================\n";
    double n = ReadMoney("pls enter deposit amount : ", 0.01);
    Client.Balance = Round2(Client.Balance + n);
    cout << "Deposit done successfully the following are the client new details : \n";
    PrintClient(Client);
    UpdateClientsDate(user, clients);
}
void Withdraw(stUsers user, vector<stClient> &clients)
{
    int attempts = 3;

    string strpos = FindClientByAccountNumber(GetAccountNumber(), clients, true, false);
    while (strpos == "")
    {
        attempts--;
        if (attempts < 0)
        {
            cout << "Account not found, no more chances left, we are sorry :(" << endl;
            return;
        }
        cout << "Account not found, pls try again, u still have " << attempts << " chances\n";
        strpos = FindClientByAccountNumber(GetAccountNumber(), clients, true, false);
    }
    int pos = stoi(strpos);
    stClient &Client = clients[pos];
    cout << "the following are the client details : \n";
    PrintClient(Client);
    cout << "==================================================\n";
    if (Client.Balance < 0.01)
    {
        cout << "this account has no balance to withdraw \n";
        return;
    }
    double n = ReadMoney("pls enter withdraw amount : ", 0.01, Client.Balance);
    Client.Balance = Round2(Client.Balance - n);
    cout << "withdraw done successfully the following are the client new details : \n";
    PrintClient(Client);
    UpdateClientsDate(user, clients);
}
void AllBalance(vector<stClient> &clients)
{
    double TotalBalance = 0;
    cout << left << setw(20) << "Acount Number " << "|" << setw(30) << "Client Name " << "|" << setw(20) << "Balance " << "|" << endl;
    cout << "___________________________________________________________\n";
    for (auto &&i : clients)
    {
        cout << left << setw(20) << i.AccountNum << "|" << setw(30) << i.Name << "|" << setw(20) << FormatMoney(i.Balance) << "|" << endl;
        TotalBalance += i.Balance;
    }
    cout << "___________________________________________________________\n";
    cout << "Total Balance : " << FormatMoney(TotalBalance) << endl;
}
bool Transactions(stUsers user, vector<stClient> &clients)
{
    int Choice = TransactionsOption();
    switch (Choice)
    {
    case 1:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                      Deposit                     \n";
        cout << "==================================================\n";
        Deposit(user, clients);
        PauseScreen();
        break;
    }
    case 2:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                     Withdraw                     \n";
        cout << "==================================================\n";
        Withdraw(user, clients);
        PauseScreen();
        break;
    }
    case 3:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                    All Balance                   \n";
        cout << "==================================================\n";
        AllBalance(clients);
        PauseScreen();
        break;
    }
    case 4:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                   Transactions end               \n";
        cout << "==================================================\n";
        return false;
    }
    break;

    default:
        break;
    }
    return true;
}
void ShowUsers()
{
    cout << left << setw(20) << "User Name" << setw(20) << "User ID" << endl;
    cout << "==================================================\n";
    for (auto &&i : AllUsers)
    {
        cout << left << setw(20) << i.Name << setw(20) << i.pos + 1 << endl;
    }
}

// returns false when the user chose Logout, true to keep showing the main menu
bool RunBank(stUsers user)
{
    int choice = ShowMainMenu();
    vector<stClient> Clients = LoadClientsFromUserDataFile(user);
    switch (choice)
    {
    case 1:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                      Client List                 \n";
        cout << "==================================================\n";
        showClientList(Clients);
        PauseScreen();
        break;
    }
    case 2:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "               Append Client To DataFile          \n";
        cout << "==================================================\n";
        AppendClientToData(user, Clients);
        Clients = LoadClientsFromUserDataFile(user);
        PauseScreen();
        break;
    }
    case 3:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "             Find Client By Account Number        \n";
        cout << "==================================================\n";
        string accountnum = GetAccountNumber();
        stClient Client = strtorecClient(FindClientByAccountNumber(accountnum, Clients, false, true));
        if (Client.AccountNum == "")
        {
            cout << "we are sorry account not found \n";
            PauseScreen();
            break;
        }

        PrintClient(Client);

        PauseScreen();
        break;
    }
    case 4:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                    Deleting Client               \n";
        cout << "==================================================\n";
        DeleteClientFromDate(user, Clients);
        PauseScreen();
        break;
    }
    case 5:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                  Update Client Info              \n";
        cout << "==================================================\n";
        UpdateClientInfo(user, Clients);
        PauseScreen();
        break;
    }
    case 6:
    {
        while (Transactions(user, Clients))
        {
            // the loop will continue as long as the user want
        }
        break;
    }
    case 7:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                      show users                  \n";
        cout << "==================================================\n";
        ShowUsers();
        PauseScreen();
        break;
    }
    case 8:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                       Logout                     \n";
        cout << "==================================================\n";
        cout << "logged out successfully \n";
        PauseScreen();
        return false;
    }
    case 9:
    {
        ClearScreen();
        cout << "==================================================\n";
        cout << "                      end program                 \n";
        cout << "==================================================\n";
        PauseScreen();
        exit(0);
    }
    break;
    default:
        break;
    }
    return true;
}
void LOGINMENU()
{
    int chose = UsersMenu();
    switch (chose)
    {
    case 1:
    {
        stUsers User = LogIn();
        if (User.Name == "" && User.PassWord == "")
        {
            cout << "login failed pls try again latter \n";
            break;
        }
        while (RunBank(User))
        {
            // stay in the bank until the user logs out
        }
        break;
    }
    case 2:
    {
        CreatUser();
        PauseScreen();
        break;
    }
    default:
        break;
    }
}

int main()
{
    LoadAllUsers();
    while (true)
    {
        LOGINMENU();
    }
}