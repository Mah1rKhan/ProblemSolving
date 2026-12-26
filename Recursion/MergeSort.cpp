/*
Problem Description : Given an array of integers, sort its elements in ascending
(non-decreasing) order using the Merge Sort algorithm.

for ex.
arr = [5, 2, 4, 1, 3]

Array after sorting  : 1 2 3 4 5

Note : Sorts the input array in-place. Handles empty arrays, single-element arrays,
negative numbers, and duplicate values. This implementation is not stable because merge
uses '<' instead of '<=', placing equal elements from the right half before those from
the left half.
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

void merge(vector<int> &arr, int start, int mid, int end)
{
    vector<int> temp;
    int left = start;
    int right = mid + 1;

    while (left <= mid && right <= end)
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

    while (right <= end)
    {
        temp.push_back(arr[right]);
        right++;
    }

    for (int i = start; i <= end; i++)
    {
        arr[i] = temp[i - start];
    }
}

void mS(vector<int> &arr, int start, int end)
{
    if (start >= end)
    {
        return;
    }
    int mid = (start + end) / 2;
    mS(arr, start, mid);
    mS(arr, mid + 1, end);

    merge(arr, start, mid, end);
}

/*
Algorithm Used : Merge Sort (Divide and Conquer)
Intuition : Recursively divide the array at mid into left and right halves until each
subarray has at most one element, then use two pointers to merge the two sorted halves
into a temporary array and copy the sorted result back into arr.

Time Complexity : O(N log N)
In best, average, and worst cases, where N = arr.size().

Aux. Space Req. : O(N)
For the temporary array used during merging (plus O(log N) for the recursion stack).

Note : Modifies arr in-place. Not stable because merge checks arr[left] < arr[right]
rather than <=.
*/
void mergeSort(vector<int> &arr)
{
    int n = arr.size();
    mS(arr, 0, n - 1);
}

int main()
{
    vector<int> arr = {5, 9, 2, 4, 1, 3, 7, 0, 8, 6};
    cout << "Array before sorting : ";
    display(arr);

    mergeSort(arr);

    cout << "Array after sorting  : ";
    display(arr);

    return 0;
}