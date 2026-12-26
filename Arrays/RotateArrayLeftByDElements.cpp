/*
Problem Description : Given an array of size N and a non-negative integer D, rotate
the array to the left by D positions in-place.

for ex.
arr = {1, 2, 3, 4, 5}, d = 2

Output :
{3, 4, 5, 1, 2}

Note : Rotating left by D >= N positions is equivalent to rotating left by (D % N)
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
Algorithm Used : Temporary Array Shift (Brute Force)
Intuition : Use another array to store the first D elements, shift the remaining
elements to the left, and append the stored D elements back to the original array.

Time Complexity : O(N)
Where N is the size of the array (specifically O(N + (d % N))).

Aux. Space Req. : O(d % N)
Up to O(N) in the worst case.

Note : Modifies the array in-place. Assumes N > 0 and d >= 0 (empty array causes modulo
by zero). Bug in the shifting loop: iterates i < n instead of i < n - d, causing
out-of-bounds reads (arr[d + i]) when d % N > 0.
*/
void leftRotateByDPlaces1(vector<int> &arr, int d)
{
    int n = arr.size();
    d = d % n;
    if (d == 0)
    {
        return;
    }
    vector<int> temp;
    for (int i = 0; i < d; i++)
    {
        temp.push_back(arr[i]);
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] = arr[d + i];
    }

    for (int i = n - d; i < n; i++)
    {
        arr[i] = temp[i - (n - d)];
    }
}

/*
Algorithm Used : Reversal Algorithm
Intuition : Think of how you can divide the array and reverse the different parts
(first D elements, remaining elements, then the whole array) to get the result. This
can also be solved mathematically (it's lengthy, but that's where this solution comes
from).

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Modifies the array in-place. Assumes N > 0 (empty array causes modulo by zero)
and d >= 0 (negative d yields a negative modulo and invalid iterator offset).
*/
void leftRotateByDPlaces2(vector<int> &arr, int d)
{
    int n = arr.size();
    d = d % n;
    if (d == 0)
    {
        return;
    }
    reverse(arr.begin(), arr.begin() + d);
    reverse(arr.begin() + d, arr.end());
    reverse(arr.begin(), arr.end());
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5};

    cout << "Array before rotation : ";
    display(arr);

    int d = 2;

    leftRotateByDPlaces2(arr, d);

    cout << "Array after left rotation by " << d << " elements : ";
    display(arr);

    return 0;
}