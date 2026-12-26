/*
Problem Description : Given a sorted and rotated array of integers (which may contain
duplicate elements) and a target value x, determine whether x is present in the array.
Return true if x exists in the array, or false otherwise.

for ex.
arr = [4, 5, 6, 6, 7, 0, 1, 2, 4, 4], x = 0

0 is present in the array (true)

Note : Assumes the input array is sorted in ascending (non-decreasing) order and
rotated 0 or more times, with duplicate values allowed. Returns false if the array is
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
Intuition : Using binary search, if arr[mid] == x return true; if
arr[low] == arr[mid] == arr[high], shrink the bounds (low++, high--) and continue.
Otherwise, check if the left half is sorted and whether the element is present in the
left half or right half; else the right half is sorted, so check if the element is
present in the right half or left half.

Time Complexity : O(log N)
On average, O(N) worst case (when duplicates cause arr[low] == arr[mid] == arr[high]),
where N = arr.size().

Aux. Space Req. : O(1)

Note : Assumes arr is sorted in ascending (non-decreasing) order and rotated, and
handles duplicate elements by shrinking `low` and `high` when
`arr[low] == arr[mid] == arr[high]`. Safely returns false for an empty array.
*/
bool search(vector<int>& arr, int x)
{
    int n = arr.size();
    int low = 0, high = n-1;

    while(low <= high)
    {
        int mid = (high + (low-high)/2);
        if(arr[mid] == x)
        {
            return true;
        }

        if(arr[low] == arr[mid] && arr[mid] == arr[high])
        {
            low++;
            high--;
            continue;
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
    return false;
}

int main()
{
    vector<int> arr = {4,5,6,6,7,0,1,2,4,4};
    display(arr);

    for(int i=0; i<arr.size(); i++)
    {

        
        int x = arr[i];
        bool result = search(arr, x);

        if(result)
        {
            cout << x << " is present in the array" << endl;
        }

        else
        {
            cout << x << " is NOT present in the array" << endl;
        }
    }
    return 0;
}