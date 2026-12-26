/*
Problem Description : Given a sorted array of integers and a target value, find the
upper bound — the lowest index in the array such that arr[index] > target. If no such
element exists, return the size of the array (N).

for ex.
arr = [1, 2, 3, 6, 7, 8, 16, 17, 18, 36, 37, 38], target = 8

6  (arr[6] = 16 is the first element strictly greater than 8)

Note : Uses 0-based indexing and requires the array to be sorted in non-decreasing
order. If target is greater than or equal to all elements (or the array is empty), the
array size N is returned.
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
Algorithm Used : Binary Search (Upper Bound)
Intuition : Since the array is sorted, we can use binary search to check
arr[mid] > target and update the answer accordingly while narrowing down to the
smallest valid index.

Time Complexity : O(log N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Requires arr to be sorted in non-decreasing order.
*/

int upperBound(vector<int> &arr, int target)
{
    // this is the short code with same implementation, just using built in functions
    // return upper_bound(arr.begin(), arr.end(),target)-arr.begin();

    int n = arr.size();
    int low = 0, high = n-1;
    int ans = n;

    while(low <= high)
    {
        int mid = (high+(low-high)/2);
        
        if(arr[mid] > target)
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

    int x = 8;

    cout << arr[upperBound(arr, x)] << endl;


    return 0;
}