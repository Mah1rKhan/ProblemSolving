/*
Problem Description : Given a sorted array of integers and a target value, find the
lowest 0-based index in the array such that `arr[index] >= target`. If no such element
exists in the array, return `arr.size()`.

for ex.
arr = [1, 2, 3, 6, 7, 8, 16, 17, 18, 36, 37, 38], target = 9

Lower bound index : 6 (arr[6] = 16)

Note : Uses 0-based indexing. Input array must be sorted in ascending (non-decreasing)
order. If duplicate elements satisfy `arr[index] >= target`, the first (smallest)
qualifying index is returned. Returns `arr.size()` when the array is empty or all
elements are smaller than `target`.
*/

#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Binary Search
Intuition : Since the array is sorted, we can use binary search to check
arr[mid] >= target and update the answer accordingly while narrowing down to the
smallest valid index.

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Requires `arr` to be sorted in ascending (non-decreasing) order. Returns
`arr.size()` when `arr` is empty or all elements are smaller than `target` (note that
`main()` accesses `arr[lowerBound(arr, x)]` directly, which would be out of bounds in
that case).
*/
int lowerBound(vector<int> &arr, int target)
{
    // this is the short code with same implementation, just using built in functions
    // return lower_bound(arr.begin(), arr.end(),target)-arr.begin();

    int n = arr.size();
    int low = 0, high = n-1;
    int ans = n;

    while(low <= high)
    {
        int mid = (high+(low-high)/2);
        
        if(arr[mid] >= target)
        {
            ans = mid;
            high = mid-1;
        }
        else
        {
            low = mid+1;
        }

    }

    return ans;
}

int main()
{
    vector<int> arr = {1,2,3,6,7,8,16,17,18,36,37,38};
    display(arr);

    int x = 9;

    cout << arr[lowerBound(arr, x)] << endl;


    return 0;
}