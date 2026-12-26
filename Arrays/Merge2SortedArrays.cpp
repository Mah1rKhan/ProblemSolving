/*
Problem Description : Given two sorted integer arrays arr1 (of size M) and arr2 (of
size N), merge and rearrange their elements in-place so that arr1 contains the
smallest M elements in sorted order and arr2 contains the largest N elements in sorted
order.

for ex.
arr1 = {1, 3, 7, 9}
arr2 = {0, 2, 4, 5, 6, 8}

arr1 = {0, 1, 2, 3}
arr2 = {4, 5, 6, 7, 8, 9}

Note : Both input arrays must be sorted in non-decreasing order. Arrays may have
different lengths and duplicate values, and both are modified in-place.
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
Algorithm Used : Brute Force (Two Pointers with Temporary Array)
Intuition : Use two pointers, one for each array, to compare element by element and
insert into a temporary array arr3 in sorted order, then copy back into arr1 and arr2.

Time Complexity : O(M + N)
Where M is the size of arr1 and N is the size of arr2.

Aux. Space Req. : O(M + N)

Note : Requires both arrays to be sorted and modifies them in-place. Has
out-of-bounds bugs in the implementation: arr1[i] <= arr2[j] is evaluated before
checking i < m and j < n, and the copy-back loop uses i > m instead of i >= m.
*/

void merge2SortedArrays1(vector<int> &arr1, vector<int> &arr2)
{
    int m = arr1.size();
    int n = arr2.size();
    // int s = max(m,n);
    int i = 0, j = 0;
    vector<int> arr3;
    for (int k = 0; k < m + n; k++)
    {
        if (arr1[i] <= arr2[j] && i < m)
        {
            arr3.push_back(arr1[i]);
            i++;
        }
        else if (j < n)
        {
            arr3.push_back(arr2[j]);
            j++;
        }
    }
    while (i < m)
    {
        arr3.push_back(arr1[i]);
        i++;
    }
    while (j < n)
    {
        arr3.push_back(arr2[j]);
        j++;
    }

    for (int i = 0; i < m + n; i++)
    {
        if (i > m)
        {
            arr2[i - m] = arr3[i];
        }
        else
        {
            arr1[i] = arr3[i];
        }
    }
}

/*
Algorithm Used : Two Pointers (End-to-Start Swap) and Sorting
Intuition : Compare elements of both arrays: if an element of arr2 (from the start) is
smaller than the last (or largest) element of arr1, swap them, and continue the same
process for the second-last element of arr1 and so on, then sort both arrays.

Time Complexity : O(min(M, N) + M log M + N log N)
Where M is the size of arr1 and N is the size of arr2.

Aux. Space Req. : O(log M + log N)
Recursion stack used by std::sort.

Note : Requires both arrays to be sorted in non-decreasing order; modifies both arrays
in-place.
*/


void merge2SortedArrays2(vector<int> &arr1, vector<int> &arr2)
{
    int m = arr1.size();
    int n = arr2.size();

    int left = m - 1;
    int right = 0;

    while (left >= 0 && right < n)
    {
        if (arr2[right] < arr1[left])
        {
            swap(arr1[left], arr2[right]);
            left--;
            right++;
        }
        else
        {
            break;
        }
    }

    sort(arr1.begin(), arr1.end());
    sort(arr2.begin(), arr2.end());
}

void swapIfGreater(vector<int> &arr1, vector<int> &arr2, int ind1, int ind2)
{
    if (arr1[ind1] > arr2[ind2])
    {
        swap(arr1[ind1], arr2[ind2]);
    }
}

/*
Algorithm Used : Optimal (Gap Method / Shell Sort Intuition)
Intuition : Use the gap method (Shell sort) across the combined arrays: compare pairs
separated by gap across arr1 and arr2, swap if out of order, and keep halving gap
(rounded up) until gap becomes 1.

Time Complexity : O((M + N) log(M + N))
Where M is the size of arr1 and N is the size of arr2.

Aux. Space Req. : O(1)

Note : Requires both arrays to be sorted in non-decreasing order; modifies both arrays
in-place.
*/
void merge2SortedArrays3(vector<int> &arr1, vector<int> &arr2)
{
    int m = arr1.size();
    int n = arr2.size();
    int len = (m + n);
    int gap = (len / 2) + (len % 2);

    while (gap > 0)
    {
        int left = 0;
        int right = left+gap;

        while (right < len)
        {
            // arr1 and arr2
            if (left < m && right >= m)
            {
                swapIfGreater(arr1,arr2,left,right-m);
            }
            // arr2 and arr2

            else if (left >= m)
            {
                swapIfGreater(arr2,arr2,left-m,right-m);
            }

            // arr1 and arr1
            else
            {
                swapIfGreater(arr1,arr1,left,right);
            }
            left++;
            right++; 
        }
        if(gap == 1)    break;

        gap = (gap/2)+(gap%2); 

    }
}

int main()
{
    vector<int> arr1 = {1, 3, 7, 9};
    vector<int> arr2 = {0, 2, 4, 5, 6, 8};

    display(arr1);
    display(arr2);

    merge2SortedArrays3(arr1, arr2);

    display(arr1);
    display(arr2);

    return 0;
}