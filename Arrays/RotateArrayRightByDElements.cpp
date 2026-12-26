/*
Problem Description : Given an array of size N and a non-negative integer D, rotate
the array to the right by D positions in-place.

for ex.
arr = {1, 2, 3, 4, 5}, d = 2

Output :
{4, 5, 1, 2, 3}

Note : Rotating right by D >= N positions is equivalent to rotating right by (D % N)
positions. Modifies the array in-place. Assumes N > 0 and D >= 0 (an empty array causes
division/modulo by zero).
*/

#include <iostream>
using namespace std;

void display(vector<int> &v)
{
    for (auto x : v)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Reversal Algorithm
Intuition : Think of how you can divide the array and reverse the different parts
(first N - D elements, last D elements, then the whole array) to get the result. This
can also be solved mathematically (it's lengthy, but that's where this solution comes
from).

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Modifies the array in-place. Assumes N > 0 (empty array causes modulo by zero)
and d >= 0 (negative d yields a negative modulo, causing n - d > n and out-of-bounds
iterator arithmetic).
*/
void rightRotateByDPlaces(vector<int> &arr, int d)
{
    int n = arr.size();
    d = d % n;
    if (d == 0)
    {
        return;
    }
    reverse(arr.begin(), arr.begin() + n - d);
    reverse(arr.begin() + n - d, arr.end());
    reverse(arr.begin(), arr.end());
}

int main()
{

    vector<int> arr = {1, 2, 3, 4, 5};

    cout << "Array before rotation : ";
    display(arr);

    int d = 2;

    rightRotateByDPlaces(arr, d);

    cout << "Array after right rotation by " << d << " elements : ";
    display(arr);

    return 0;
}