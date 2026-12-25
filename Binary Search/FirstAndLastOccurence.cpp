/*
Problem Description : Given a sorted array of integers and a target value, find the 0-based indices of the first and last occurrence of the target in the array. Return [-1, -1] if the target does not exist in the array.

for ex.
arr = [1, 2, 4, 4, 4, 7], target = 4

First and last occurrence : [2, 4]

Note : Uses 0-based indexing. Input array is assumed to be sorted in ascending (non-decreasing) order. Returns [-1, -1] when the array is empty or the target is absent, and [i, i] if the target appears once at index i.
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
Algorithm Used : Brute Force (Linear Scan)
Time Complexity : O(N), where N = arr.size()
Aux. Space Req. : O(1)
Note : Works even on unsorted arrays and safely returns [-1, -1] for an empty array.
*/
vector<int> searchRange1(vector<int>& arr, int target)
{
    vector<int> result = {-1,-1};
    int n = arr.size();

    for(int i=0; i<n; i++)
    {
        if(arr[i] == target)
        {
            if(result[0] == -1)
            {
                result[0] = i;
            }

            result[1] = i;
        }
    }

    return result;
}

/*
Algorithm Used : Binary Search (STL lower_bound and upper_bound)
Time Complexity : O(log N), where N = arr.size()
Aux. Space Req. : O(1)
Note : Requires arr to be sorted in ascending (non-decreasing) order. Safely returns [-1, -1] for an empty array.
*/
vector<int> searchRange2(vector<int>& arr, int target)
{
    int n = arr.size();
    int lb = lower_bound(arr.begin(), arr.end(), target) - arr.begin();
    int ub = upper_bound(arr.begin(), arr.end(), target) - arr.begin();

    if(lb == n || arr[lb] != target)
    {
        return {-1, -1};
    }
    return {lb, ub-1};

}

/*
Algorithm Used : Binary Search (Two Separate Binary Searches)
Time Complexity : O(log N), where N = arr.size()
Aux. Space Req. : O(1)
Note : Requires arr to be sorted in ascending (non-decreasing) order. Safely returns [-1, -1] for an empty array.
*/
vector<int> searchRange3(vector<int>& arr, int target)
{
    int n = arr.size();
    int low = 0, high = n-1;
    int first = -1, last = -1;

    while(low <= high)
    {
        int mid = (high + (low-high)/2);
        if(arr[mid] == target)
        {
            first = mid;
            high = mid-1;
        }

        else if(target < arr[mid])
        {
            high = mid-1;
        }

        else
        {
            low = mid+1;
        }

    }

    if(first == -1)
    {
        return {-1,-1};
    }

    low = 0, high = n-1;

    while(low <= high)
    {
        int mid = (high + (low-high)/2);
        if(arr[mid] == target)
        {
            last = mid;
            low = mid+1;
        }

        else if(target < arr[mid])
        {
            high = mid-1;
        }

        else
        {
            low = mid+1;
        }
    }
    return {first, last};
}



int main()
{

    vector<int> arr = {0,1,2,3,4,5,5,5,5,5,10};
    display(arr);

    int target = 5;
    vector<int> result = searchRange3(arr, target);
    display(result);

    return 0;
}