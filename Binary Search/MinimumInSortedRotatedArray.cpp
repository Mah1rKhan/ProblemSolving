/*
Problem Description : Given a sorted array of distinct integers that has been rotated
some number of times, find and return the minimum element in the array.

for ex.
arr = [2, 3, 4, 5, 6, 7, 8, 9, 0, 1]

Minimum : 0

Note : Input array is assumed to be sorted in ascending order, rotated 0 or more
times, non-empty, and contain distinct elements.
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
Intuition : Initialize `mini` as `arr[0]` and run binary search on the array. At each
`mid`, update `mini` if `arr[mid]` is smaller. If `arr[mid] > mini`, search the right
half (`low = mid + 1`); otherwise search the left half (`high = mid - 1`).

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Assumes arr is sorted in ascending order, rotated, non-empty, and contains
distinct elements. Reads arr[0] before the loop, so an empty array causes an
out-of-bounds access. May fail if duplicate elements equal to arr[0] appear in both
halves (e.g., [2, 2, 2, 0, 1]).
*/
int findMin(vector<int>& arr)
{
    int n = arr.size();
    int low = 0, high = n-1;
    int mini = arr[0];

    while(low <= high)
    {
        int mid = (high + (low-high)/2);

        if(arr[mid] < mini)
        {
            mini = arr[mid];
        }
        
        if(arr[mid] > mini)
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
    vector<int> arr = {2, 3, 4, 5, 6, 7, 8, 9, 0, 1};
    display(arr);

    cout << findMin(arr);

    return 0;
}