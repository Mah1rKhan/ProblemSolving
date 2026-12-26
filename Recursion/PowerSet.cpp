/*
Problem Description : Given an array of integers, generate and return its power set
(the set of all possible subsets, including the empty set).

for ex.
arr = {1, 2, 3}

Power Set :
1 2 3
1 2
1 3
1
2 3
2
3
{}

Note : Uses pick-before-not-pick recursion, so subsets are generated in pick-first
order with the empty subset {} last. Treats elements by position without deduplicating,
so duplicate values in arr produce duplicate subsets. For an empty array, returns {{}}.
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

void generate(int ind, vector<int> &arr, vector<int> &currSubset, vector<vector<int>> &ans)
{
    // Base condition
    if (ind == arr.size())
    {
        ans.push_back(currSubset);
        return;
    }

    // Pick condition
    currSubset.push_back(arr[ind]);
    generate(ind + 1, arr, currSubset, ans);

    // Not pick condition
    currSubset.pop_back();
    generate(ind + 1, arr, currSubset, ans);
}

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use the pick and not-pick method recursively on all elements of the set to
generate the power set.

Time Complexity : O(N * 2^N)
Where N is arr.size() (explores 2^N subsets, each taking up to O(N) time to copy into
ans).

Aux. Space Req. : O(N)
For the recursion call stack and currSubset vector (plus O(N * 2^N) for the returned
ans matrix storing all 2^N subsets).

Note : Does not sort or deduplicate elements; repeated values in arr result in repeated
subsets in ans.
*/
vector<vector<int>> powerSet(vector<int> &arr)
{
    vector<vector<int>> ans;
    vector<int> currSubset;

    generate(0, arr, currSubset, ans);

    return ans;
}

int main()
{
    vector<int> arr = {1, 2, 3};

    cout << "Original Set is : ";
    display(arr);

    vector<vector<int>> powSet = powerSet(arr);
    cout << "Power Set : " << endl;
    display(powSet);

    return 0;
}