/*
Problem Description : Given a sorted and rotated array of integers and a target value
x, find and return the 0-based index of x in the array. Return -1 if x is not found.

for ex.
arr = [6, 7, 8, 9, 0, 1, 2, 3, 4, 5], x = 6

6 is present at index 0

Note : Uses 0-based indexing. Assumes the input array is sorted in ascending order,
rotated 0 or more times, and contains distinct elements. Returns -1 if the array is
empty or x is not present.
*/
#include <iostream>
using namespace std;

void display(vector<int>& arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Modified Binary Search
Intuition : Using binary search, check if arr[mid] equals x. Otherwise, check if the
left half is sorted and whether the element is present in the left half or right half;
else the right half is sorted, so check if the element is present in the right half or
left half.

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Assumes arr is sorted in ascending order, rotated, and contains distinct
elements (can fail when duplicates exist, such as searching for 0 in [1, 0, 1, 1, 1]).
Safely returns -1 for an empty array.
*/
int search(vector<int>& arr, int x)
{
    int n = arr.size();
    int low = 0, high = n-1;

    while(low <= high)
    {
        int mid = (high + (low-high)/2);
        if(arr[mid] == x)
        {
            return mid;
        }

        // Left half is sorted

        if(arr[low] <= arr[mid])
        {
            // element is present in left half
            if(arr[low] <= x && x <= arr[mid])
            {
                high = mid-1;
            }

            // element is not present in left half
            else
            {
                low = mid+1;
            }
        }

        // right half is sorted
        else
        {
            // element is present in right half
            if(arr[mid] <= x && x <= arr[high])
            {
                low = mid+1;
            }

            // element is not present in right half
            else
            {
                high = mid-1;
            }
        }
    }
    return -1;
}

int main()
{
    vector<int> arr = {6,7,8,9,0,1,2,3,4,5};
    display(arr);

    int x = 6;
    int index = search(arr, x);

    if(index >= 0)
    {
        cout << x << " is present at index " << index << endl;
    }

    else
    {
        cout << x << " is not present in array" << endl;
    }

    return 0;
}