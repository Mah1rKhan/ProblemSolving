/*
Problem Description : Given an array of integers, reverse its elements in-place using
recursion.

for ex.
arr = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9]

9 8 7 6 5 4 3 2 1 0

Note : Modifies the input array in-place. Empty or single-element arrays remain
unchanged (when arr is empty, arr.size() - 1 converts from unsigned size_t to int -1).
*/
#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void reverse(vector<int> &arr, int startInd, int endInd)
{
    if (startInd >= endInd)
    {
        return;
    }
    swap(arr[startInd], arr[endInd]);
    reverse(arr, startInd + 1, endInd - 1);
}

/*
Algorithm Used : Two-Pointer Recursion
Intuition : Use two pointers starting at the first and last indices of the array, swap
the elements at those indices, and recursively move the pointers inward until they
meet or cross.

Time Complexity : O(N)
Where N is the size of the array (performs floor(N / 2) swaps).

Aux. Space Req. : O(N)
For the recursion call stack (depth floor(N / 2) + 1).

Note : Modifies arr in-place. On an empty array, relies on unsigned-to-int wraparound
of arr.size() - 1 to -1 so the base case startInd >= endInd triggers immediately.
*/
void reverseArray(vector<int> &arr)
{
    int startInd = 0, endInd = arr.size() - 1;
    reverse(arr, startInd, endInd);
}

int main()
{
    vector<int> arr = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    display(arr);

    reverseArray(arr);

    display(arr);

    return 0;
}