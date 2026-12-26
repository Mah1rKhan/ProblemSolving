/*
Problem Description : Given two sorted integer arrays arr1 and arr2, merge them into
a single sorted array and return the new array.

for ex.
arr1 = {2, 4, 6, 7, 10, 12, 13}
arr2 = {1, 3, 5, 6, 7, 8, 9, 11}

Merged array = {1, 2, 3, 4, 5, 6, 6, 7, 7, 8, 9, 10, 11, 12, 13}

Note : Both input arrays must be sorted in non-decreasing order. Duplicate elements
from both arrays are preserved, input arrays are not modified, and empty input arrays
are handled properly.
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
Algorithm Used : Two Pointers
Intuition : Use two pointers starting at index 0 of arr1 and arr2. At each step,
push the smaller element into the answer array and advance its pointer, then append
any remaining elements from the unfinished array.

Time Complexity : O(M + N)
Where M is the size of arr1 and N is the size of arr2.

Aux. Space Req. : O(M + N)
For the returned merged array; O(1) extra space excluding output.

Note : Requires both input arrays to be sorted in non-decreasing order.
*/
vector<int> merge(vector<int> &arr1, vector<int> &arr2)
{
    int m = arr1.size(), n = arr2.size();
    vector<int> ans;

    int i = 0, j = 0;

    while (i < m && j < n)
    {
        if (arr1[i] <= arr2[j])
        {
            ans.push_back(arr1[i]);
            i++;
        }
        else
        {
            ans.push_back(arr2[j]);
            j++;
        }
    }

    while (i < m)
    {
        ans.push_back(arr1[i]);
        i++;
    }

    while (j < n)
    {
        ans.push_back(arr2[j]);
        j++;
    }

    return ans;
}

int main()
{
    vector<int> arr1 = {2, 4, 6, 7, 10, 12, 13};
    cout << "Array 1 : ";
    display(arr1);

    vector<int> arr2 = {1, 3, 5, 6, 7, 8, 9, 11};
    cout << "Array 2 : ";
    display(arr2);

    vector<int> arr = merge(arr1, arr2);
    cout << "Merged array : ";
    display(arr);

    return 0;
}