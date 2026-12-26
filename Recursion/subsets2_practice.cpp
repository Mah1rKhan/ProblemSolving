/*
Problem Description : Given an array of integers that may contain duplicates, find and
return all unique subsets (subsequences) of the array.

for ex.
arr = [1, 2, 3, 2]

{}
1
1 2
1 2 2
1 2 2 3
1 2 3
1 3
2
2 2
2 2 3
2 3
3

Note : Includes the empty subset ({}); if the input array is empty, returns [[]]. Sorts
the input array in-place to skip duplicate elements at the same recursion level, so
elements inside each subset appear in non-decreasing order and the caller's array is
mutated.
*/
#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    if (arr.empty())
    {
        cout << "{}";
    }
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &arr)
{
    for (auto row : arr)
    {
        display(row);
    }
}

void generateSubsets(int index, vector<int> &arr, vector<int> &currSubset, vector<vector<int>> &ans)
{
    // Base condition
    ans.push_back(currSubset);

    for (int i = index; i < arr.size(); i++)
    {
        // skip duplicates
        if (i > index && arr[i] == arr[i - 1])
        {
            continue;
        }

        // pick current element
        currSubset.push_back(arr[i]);

        generateSubsets(i + 1, arr, currSubset, ans);

        // remove picked up element;

        currSubset.pop_back();
    }
}

/*
Algorithm Used : Sorting with Recursion and Backtracking (Duplicate Skipping)
Intuition : Sort the array first so duplicate values sit next to each other. At each
recursive call, add currSubset to ans, then loop i from index to the end: skip
duplicates at the same recursion level (i > index && arr[i] == arr[i - 1]), pick
arr[i] into currSubset, recurse with i + 1, and pop it to backtrack.

Time Complexity : O(N * 2^N)
In the worst case (when all elements are distinct), where N = arr.size() (O(N log N) to
sort arr, plus generating up to 2^N unique subsets and copying each into ans).

Aux. Space Req. : O(N)
For the recursion call stack and currSubset, plus O(log N) for std::sort (and up to
O(N * 2^N) for the returned ans vector).

Note : Sorts arr in-place as a prerequisite for duplicate skipping, modifying the
caller's input order.
*/
vector<vector<int>> getUniqueSubsets(vector<int> &arr)
{
    sort(arr.begin(), arr.end());
    vector<vector<int>> ans;
    vector<int> currSubset;

    generateSubsets(0, arr, currSubset, ans);

    return ans;
}

int main()
{
    vector<int> arr = {1, 2, 3, 2};

    cout << "Array : ";
    display(arr);

    vector<vector<int>> uniqueSubsets = getUniqueSubsets(arr);
    cout << "Unique Subsets : " << endl;
    display(uniqueSubsets);

    return 0;
}