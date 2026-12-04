#include <cstdlib>
#include <iostream>
#include <limits>
#include <thread>
#include <chrono>
using namespace std;

int getMinutes()
{
    int minutes;
    while (true)
    {
        cout << "\nEnter your time in minutes : ";
        if (cin >> minutes && minutes > 0)
            return minutes;
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a positive number";
    }
}

void showTime(int totalSeconds)
{
    int min = totalSeconds / 60;
    int sec = totalSeconds % 60;
    cout << "\r"
         << "Time remaining : " << (min < 10 ? "0" : "") << min << " : "
         << (sec < 10 ? "0" : "") << sec << flush;
}

int main()
{
    cout << " ============ C++ Pomodoro Timer ============  ";
    int totalSeconds = getMinutes() * 60;
    while (true)
    {
        showTime(totalSeconds);
        if (totalSeconds == 0)
            break;
        this_thread::sleep_for(chrono::seconds(1));
        totalSeconds--;
    }
    cout << "\nTime is up!\n";
}
