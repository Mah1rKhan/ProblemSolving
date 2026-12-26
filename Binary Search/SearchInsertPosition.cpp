/*
Problem Description : Given a sorted array of integers and a target element, find the
index of the target if it is present in the array. If it is not present, return the
lowest index where it can be inserted while keeping the array sorted (i.e., the lowest
index such that arr[index] >= element).

for ex.
arr = [1, 2, 3, 6, 7, 8], element = 5

3  (index where 5 would be inserted before 6)

Note : Uses 0-based indexing and requires the array to be sorted in non-decreasing
order. If duplicates of element exist, the lowest matching index is returned; if
element is greater than all elements (or the array is empty), the array size N is
returned.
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
Algorithm Used : Binary Search (Lower Bound)
Intuition : Since the array is sorted, we can use binary search to check
arr[mid] >= element and update the answer accordingly while narrowing down to the
smallest valid index.

Time Complexity : O(log N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Requires arr to be sorted in non-decreasing order.
*/

int searchInsert(vector<int> &arr, int element)
{
    int n = arr.size();
    int low = 0, high = n-1;
    int ans = n;

    while(low <= high)
    {
        int mid = (high + (low-high)/2);
        
        if(arr[mid] >= element)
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

    int x = 0;

    cout << searchInsert(arr, x) << endl;



    return 0;
}