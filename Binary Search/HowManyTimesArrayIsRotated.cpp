/*
Problem Description : Given a sorted array of distinct integers that has been
right-rotated some number of times, find how many times the array has been rotated
(which equals the 0-based index of the minimum element).

for ex.
arr = [5, 6, 7, 8, 9, 1, 2, 3, 4]

Array is rotated 5 times

Note : Assumes the original array was sorted in ascending order with distinct elements
and rotated to the right (clockwise). Uses 0-based indexing. An unrotated array is
rotated 0 times.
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
Algorithm Used : Binary Search
Intuition : Use binary search to find the index of the minimum element, which equals
the rotation count. Initialize mini to arr[0], update mini and index whenever
arr[mid] < mini, and search the right half if arr[mid] > mini or the left half
otherwise.

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Accesses arr[0] without checking for an empty array. Also initializes
index = -1 and mini = arr[0], so for an unrotated array (0 rotations) or a
single-element array, arr[mid] < mini is never true and it returns -1 instead of 0.
Assumes distinct elements (duplicates can cause wrong results).
*/
int countRotation(vector<int> &arr)
{
    int index = -1;
    int n = arr.size();
    int low = 0, high = n - 1;
    int mini = arr[0];

    while (low <= high)
    {
        int mid = (high + (low - high) / 2);

        if (arr[mid] < mini)
        {
            mini = arr[mid];
            index = mid;
        }

        if (arr[mid] > mini)
        {
            low = mid + 1;
        }

        else
        {
            high = mid - 1;
        }
    }

    return index;
}

int main()
{
    vector<int> arr = {5, 6, 7, 8, 9, 1, 2, 3, 4};
    display(arr);

    int rotationNo = countRotation(arr);
    cout << "Array is rotated " << rotationNo << " times" << endl;

    return 0;
}