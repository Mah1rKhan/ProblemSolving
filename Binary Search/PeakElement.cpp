/*
Problem Description : Given an array of integers, find any peak element and return its
0-based index. An element is a peak if it is strictly greater than its adjacent
neighbors, with imaginary elements outside the array boundaries treated as negative
infinity.

for ex.
arr = [1, 2, 1, 3, 5, 6, 4]

Peak element index : 5 (or 1)

Note : Uses 0-based indexing. Assumes the array is non-empty and no two adjacent
elements are equal. Because out-of-bounds neighbors are treated as negative infinity,
index 0 is a peak if arr[0] > arr[1], index n - 1 is a peak if arr[n - 1] > arr[n - 2],
and a single-element array always has peak index 0. If multiple peaks exist, any peak
index may be returned.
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
Algorithm Used : Binary Search
Intuition : Check single-element and boundary cases (`0` and `n - 1`) first, then
binary search in `[1, n - 2]`. If `arr[mid]` is greater than both neighbors, return
`mid`; if `arr[mid] > arr[mid - 1]`, the slope is rising so a peak lies on the right
(`low = mid + 1`), otherwise search the left half (`high = mid - 1`).

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Assumes arr is non-empty (accesses arr[0] and arr[1] directly when n != 1, so
an empty array causes out-of-bounds access) and that no two adjacent elements are equal
(adjacent duplicates can cause a plateau index to be returned that is not strictly
greater than its neighbors). `(low + high) / 2` may overflow for very large indices.
*/
int peakElement(vector<int>& arr)
{
    int n = arr.size();
    if(n == 1)
    {
        return 0;
    }

    if(arr[0] > arr[1])
    {
        return 0;
    }
    if(arr[n-1] > arr[n-2])
    {
        return n-1;
    }

    int low = 1, high = n-2;

    while(low <= high)
    {
        int mid = (low+high)/2;

        if(arr[mid] > arr[mid-1] && arr[mid] > arr[mid+1])
        {
            return mid;
        }

        else if(arr[mid] > arr[mid-1])
        {
            low = mid+1;
        }
        else
        {
            high = mid-1;
        }

    }
    return low;
}

int main()
{
    vector<int> arr = {1,2,3,4,5,6,7,8,9,1,0,1,0};
    display(arr);

    int index = peakElement(arr);

    cout << index << " : " << arr[index] << endl;


    return 0;
}