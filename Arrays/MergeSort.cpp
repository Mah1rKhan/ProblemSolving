/*
Problem Description : Given an integer array, sort its elements in ascending
(non-decreasing) order using Merge Sort.

for ex.
arr = {9, 8, 7, 6, 5, 4, 3, 2, 1}

Sorted array = {1, 2, 3, 4, 5, 6, 7, 8, 9}

Note : The array is sorted in-place. Works for negative numbers, duplicates,
single-element arrays, and empty arrays.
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

void merge(vector<int> &arr, int low, int mid, int high)
{
    vector<int> temp;
    int left = low;
    int right = mid + 1;
    while (left <= mid && right <= high)
    {
        if (arr[left] < arr[right])
        {
            temp.push_back(arr[left]);
            left++;
        }
        else
        {
            temp.push_back(arr[right]);
            right++;
        }
    }

    while (left <= mid)
    {
        temp.push_back(arr[left]);
        left++;
    }

    while (right <= high)
    {
        temp.push_back(arr[right]);
        right++;
    }

    for (int i = low; i <= high; i++)
    {
        arr[i] = temp[i - low];
    }
}

void mS(vector<int> &arr, int low, int high)
{
    if (low >= high)
    {
        return;
    }
    int mid = (low + high) / 2;
    mS(arr, low, mid);
    mS(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

/*
Algorithm Used : Merge Sort (Divide and Conquer)
Intuition : Recursively divide the array into two halves until single-element subarrays
remain, then merge the sorted halves back together in sorted order using a temporary
array.

Time Complexity : O(N log N)
Where N is the size of the array.

Aux. Space Req. : O(N)
Temporary vector during merging, plus O(log N) recursion stack.

Note : Modifies the input array in-place; the merge helper uses strict '<', so equal
elements may not preserve their original relative order (unstable).
*/
void mergeSort(vector<int> &arr)
{
    int n = arr.size();
    mS(arr, 0, n - 1); // arr , low , high
}

int main()
{
    vector<int> arr = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    display(arr);

    mergeSort(arr);
    display(arr);

    return 0;
}