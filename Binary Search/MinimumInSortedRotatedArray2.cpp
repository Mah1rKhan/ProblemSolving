/*
Problem Description : Given a sorted array of integers that may contain duplicate
elements and has been rotated some number of times, find and return the minimum
element in the array.

for ex.
arr = [10, 1, 10, 10, 10]

Minimum : 1

Note : Input array is assumed to be sorted in ascending (non-decreasing) order, rotated
0 or more times, non-empty, and may contain duplicate values.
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

/*
Algorithm Used : Modified Binary Search
Intuition : Initialize `mini` as `arr[0]` and binary search using `low` and `high`. At
each `mid`, update `mini` if `arr[mid] < mini`. If `arr[low] <= arr[mid]`, move to the
right half (`low = mid + 1`); otherwise move to the left half (`high = mid - 1`).

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Assumes arr is non-empty (reads arr[0] before the loop). `mid = (high + low) / 2`
may overflow for very large indices, and the function prints `mid` to stdout on every
iteration. Bug in this code: when `arr[low] == arr[mid] == arr[high]` (e.g.,
[10, 1, 10, 10, 10] or [5, 6, 0, 5, 5, 5, 5, 5, 5, 5, 5]), it treats the left half as
sorted and moves `low = mid + 1` without shrinking duplicates or checking `arr[low]`,
which can skip the minimum element.
*/
int findMin(vector<int> &arr)
{
    int n = arr.size();
    int low = 0, high = n - 1;
    int mini = arr[0];

    while (low <= high)
    {
        int mid = (high + low) / 2;
        cout << mid << endl;

        if (arr[mid] < mini)
        {
            mini = arr[mid];
        }

        if (arr[low] <= arr[mid])
        {
            low = mid+1;
        }

        else
        {
            high = mid-1;
        }
    }

    return mini;
}

int main()
{
    // vector<int> arr = {5, 6, 0, 5, 5, 5, 5, 5, 5, 5, 5};
    // vector<int> arr = {2,2,2,0,1};
    // vector<int> arr = {3,3,1};
    vector<int> arr = {10,1,10,10,10};
    display(arr);

    int minimum = findMin(arr);

    cout << "Minimum : " << minimum;

    return 0;
}