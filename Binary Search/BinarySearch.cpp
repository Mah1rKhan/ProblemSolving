/*
Problem Description : Given a sorted array of integers and a target value x, find and
return the 0-based index of x in the array. Return -1 if x is not found.

for ex.
arr = [2, 4, 6, 8, 10, 12], x = 8

Index : 3

Note : Uses 0-based indexing. Input array must be sorted in ascending (non-decreasing)
order. If duplicate elements match x, any matching index may be returned.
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

int bSR(vector<int> &arr, int x, int low, int high)
{
    if (low > high)
    {
        return -1;
    }

    int mid = (low + high) / 2;
    if (arr[mid] == x)
    {
        return mid;
    }

    else if (x < arr[mid])
    {
        return bSR(arr, x, low, mid - 1);
    }

    else
    {
        return bSR(arr, x, mid + 1, high);
    }
}

/*
Algorithm Used : Binary Search (Recursive)
Intuition : Maintain search bounds low and high and check the middle element at mid. If
arr[mid] equals x, return mid; if x < arr[mid], recursively search the left half
[low, mid - 1], otherwise recursively search the right half [mid + 1, high], returning
-1 when low > high.

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(log N)
For the recursion call stack.

Note : Requires arr to be sorted in ascending order. `mid = (low + high) / 2` may
overflow for very large indices. Bug in this code: passes `high = n` instead of
`n - 1` to `bSR`, causing an out-of-bounds read at `arr[n]` when arr is empty or x is
greater than all elements.
*/
int binarySearchRecursive(vector<int> &arr, int x)
{
    int n = arr.size();
    return bSR(arr, x, 0, n);
}

/*
Algorithm Used : Binary Search (Iterative)
Intuition : Start with low = 0 and high = arr.size() - 1, and repeatedly check the
middle element at mid while low <= high. If arr[mid] equals x, return mid; if
x < arr[mid], move high to mid - 1, otherwise move low to mid + 1. Return -1 if x is
not found.

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Requires arr to be sorted in ascending order. Handles an empty array safely by
returning -1. `mid = (low + high) / 2` may overflow for very large indices.
*/
int binarySearchIterative(vector<int> &arr, int x)
{
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (arr[mid] == x)
        {
            return mid;
        }

        else if (x < arr[mid])
        {
            high = mid - 1;
        }

        else
        {
            low = mid + 1;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};

    int x = 0;

    display(arr);

    int index = binarySearchRecursive(arr, x);

    if (index >= 0)
    {
        cout << x << " found at index : " << index << endl;
    }

    else
    {
        cout << x << " not found in array" << endl;
    }

    return 0;
}