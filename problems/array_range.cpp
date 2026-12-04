#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n, l, k;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    cin >> l >> k;
    if (l < 1 || k > n || l > k)
    {
        cout << "Invalid range";
        return 0;
    }
    for (int i = l - 1; i < k; i++)
    {
        cout << a[i] << endl;
    }
}
