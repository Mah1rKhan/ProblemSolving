/*
Problem Description : Given two sorted arrays, find their union as a sorted array
containing all unique elements that appear in either or both arrays.

for ex.
arr1 = [1, 2, 2, 3, 5]
arr2 = [0, 2, 4, 5, 6]

Union : [0, 1, 2, 3, 4, 5, 6]

Note : Input arrays are assumed to be sorted in non-decreasing order and may contain
duplicates. The output contains unique elements in sorted order. Handles empty arrays.
*/
#include <iostream>
#include <set>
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
Algorithm Used : Hash / Balanced BST Set (std::set)
Intuition : Mathematically, a union (A U B) does not contain duplicates and includes
unique elements present in either A, B, or both. Use a std::set to store unique,
sorted elements from both arrays.

Time Complexity : O((N1 + N2) * log(N1 + N2))
Where N1 = arr1.size() and N2 = arr2.size().

Aux. Space Req. : O(N1 + N2)
For the set and returned result vector.

Note : Also works if the input arrays are unsorted, since std::set stores unique
elements in sorted order.
*/
vector<int> unionOfTwoSortedArrays1(vector<int> &arr1, vector<int> &arr2)
{
    set<int> s;
    for (int i = 0; i < arr1.size(); i++)
    {
        s.insert(arr1[i]);
    }
    for (int i = 0; i < arr2.size(); i++)
    {
        s.insert(arr2[i]);
    }
    vector<int> result;
    for (auto x : s)
    {
        result.push_back(x);
    }
    return result;
}

/*
Algorithm Used : Two Pointers
Intuition : Use two pointers to traverse both sorted arrays simultaneously, picking
the smaller element and adding it only if it differs from the last element added,
then appending any remaining unique elements.

Time Complexity : O(N1 + N2)
Where N1 = arr1.size() and N2 = arr2.size().

Aux. Space Req. : O(N1 + N2)
For the returned result vector (O(1) extra space excluding output).

Note : Requires both input arrays to be sorted in non-decreasing order. Bug in this
code: the second branch inside the loop uses `if` instead of `else if` without
re-checking `i < n1`, so if `i` reaches `n1` in the first branch, `arr2[j] <= arr1[i]`
reads `arr1[n1]` out of bounds.
*/
vector<int> unionOfTwoSortedArrays2(vector<int> &arr1, vector<int> &arr2)
{
    int n1 = arr1.size();
    int n2 = arr2.size();
    int i = 0, j = 0;
    vector<int> result;
    while (i < n1 && j < n2)
    {
        // For arr1 elements
        if (arr1[i] <= arr2[j])
        {
            if (result.size() == 0 || result.back() != arr1[i])
            {
                result.push_back(arr1[i]);
            }
            i++;
        }

        // For arr2 elements
        if (arr2[j] <= arr1[i])
        {
            if (result.size() == 0 || result.back() != arr2[j])
            {
                result.push_back(arr2[j]);
            }
            j++;
        }
    }

    // For remaining elements
    while (i < n1)
    {
        if (result.size() == 0 || result.back() != arr1[i])
        {
            result.push_back(arr1[i]);
        }
        i++;
    }
    while (j < n2)
    {
        if (result.size() == 0 || result.back() != arr2[j])
        {
            result.push_back(arr2[j]);
        }
        j++;
    }
    return result;
}

int main()
{
    vector<int> arr1 = {0, 1, 2, 2, 3, 5, 7, 8, 9, 11, 12, 13};
    vector<int> arr2 = {0, 2, 2, 4, 6, 8, 9, 12, 14, 16};

    display(arr1);
    display(arr2);

    vector<int> arr3 = unionOfTwoSortedArrays2(arr1, arr2);
    display(arr3);

    return 0;
}