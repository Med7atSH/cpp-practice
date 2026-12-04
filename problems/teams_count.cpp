#include <iostream>
using namespace std;

int main()
{
    cout << "  ====================== The minimum and the maximum number of teams ======================\n";
    int n, mini, maxi;
    cout << "Enter the number of the students : ";
    cin >> n;
    while (n <= 0)
    {
        cout << "Number of students must be positive : ";
        cin >> n;
    }
    cout << "Enter the minimum number of members : ";
    cin >> mini;
    cout << "Enter the maximum number of members : ";
    cin >> maxi;
    while (mini <= 0 || mini > maxi)
    {
        cout << "error please try again : \n";
        cout << "Enter the minimum number of members : ";
        cin >> mini;
        cout << "Enter the maximum number of members : ";
        cin >> maxi;
    }

    int minTeams = (n + maxi - 1) / maxi;
    int maxTeams = n / mini;
    if (minTeams > maxTeams)
    {
        cout << "it is impossible to split " << n << " students into teams of that size" << endl;
        return 0;
    }
    cout << "the minimum number of teams is " << minTeams << endl;
    cout << "the maximum number of teams is " << maxTeams << endl;
}
