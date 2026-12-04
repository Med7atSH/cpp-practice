#include <cstdlib>
#include <iostream>
#include <string>
#include <limits>
#include <thread>
#include <chrono>
using namespace std;

int readInRange(const string &prompt, int low, int high)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= low && value <= high)
            return value;
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid value, try again\n";
    }
}

int main()
{
    int hrs = readInRange("Enter the hour (1-12) : ", 1, 12);
    int min = readInRange("Enter the minutes (0-59) : ", 0, 59);
    int sec = readInRange("Enter the seconds (0-59) : ", 0, 59);

    while (true)
    {
        if (sec == 60)
        {
            min++;
            sec = 0;
        }
        if (min == 60)
        {
            hrs++;
            min = 0;
        }
        if (hrs == 13)
        {
            hrs = 1;
        }
        cout << "\r";
        cout << (hrs < 10 ? "0" : "") << hrs << " : "
             << (min < 10 ? "0" : "") << min << " : "
             << (sec < 10 ? "0" : "") << sec << flush;
        this_thread::sleep_for(chrono::seconds(1));
        sec++;
    }
}
