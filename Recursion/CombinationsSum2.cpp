/*
Problem Description : Given an array of integers (which may contain duplicates) and a
target sum, find all unique combinations of elements from the array whose sum equals
the target. Each element at a given index may be used at most once, and the result must
not contain duplicate combinations.

for ex.
arr = [2, 5, 2, 1, 2], target = 5

Combinations having sum = 5
1 2 2
5

Note : Each array element can be used at most once, and duplicate combinations are
avoided. Both functions sort the input array arr in-place. Assumes positive integers
(> 0): the pruning checks (arr[index] <= target / arr[i] > target) can miss valid
combinations containing negative numbers, and combinationSum2_2's target == 0 check
lacks a return statement.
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

void display(vector<vector<int>> &arr)
{
    for (auto row : arr)
    {
        display(row);
    }
}

void findCombinations1(int index, vector<int> &arr, int target, vector<int> &currCombination,
                       set<vector<int>> &st)
{
    // Base condition
    if (index >= arr.size())
    {
        if (target == 0)
        {
            st.insert(currCombination);
        }
        return;
    }

    // pick condition
    if (arr[index] <= target)
    {
        currCombination.push_back(arr[index]);

        findCombinations1(index + 1, arr, target - arr[index], currCombination, st);

        // remove the picked up element
        currCombination.pop_back();
    }

    // not pick condition
    findCombinations1(index + 1, arr, target, currCombination, st);
}

/*
Algorithm Used : Recursion and Backtracking with Set Deduplication (Pick / Not-Pick)
Intuition : Sort the array first so equal combinations have the same element order,
then use pick and not-pick recursively moving to index + 1 each time so every element
is used at most once. When index reaches the end and target == 0, insert the current
combination into a set to automatically remove duplicates, then copy it into ans.

Time Complexity : O(2^N * K * log S)
Where N = arr.size(), K is the average combination length, and S <= 2^N is the number
of unique valid combinations (sorting takes O(N log N)).

Aux. Space Req. : O(N + S * K)
Where O(N) is for the recursion stack and currCombination (plus O(log N) for std::sort)
and O(S * K) is for the set st and returned ans.

Note : Sorts arr in-place. The pruning condition arr[index] <= target assumes
non-negative elements and can skip valid combinations if arr contains negative numbers.
*/
vector<vector<int>> combinationSum2_1(vector<int> &arr, int target)
{
    set<vector<int>> st;
    vector<int> currCombination;

    sort(arr.begin(), arr.end());

    findCombinations1(0, arr, target, currCombination, st);

    vector<vector<int>> ans(st.begin(), st.end());
    return ans;
}

void findCombinations2(int index, vector<int> &arr, int target, vector<int> &currCombination,
                       vector<vector<int>> &ans)
{
    // Base condtion
    if (target == 0)
    {
        ans.push_back(currCombination);
    }

    for (int i = index; i < arr.size(); i++)
    {
        if (i > index && arr[i] == arr[i - 1])
        {
            continue;
        }

        if (arr[i] > target)
        {
            break;
        }

        // pick condition
        currCombination.push_back(arr[i]);

        findCombinations2(i + 1, arr, target - arr[i], currCombination, ans);

        // remove picked element

        currCombination.pop_back();
    }
}

/*
Algorithm Used : Recursion and Backtracking (Sorted Array with Duplicate Skipping)
Intuition : Sort the array so duplicates are adjacent. At each recursion level, loop
from index onwards to pick the next element, skipping duplicates at the same level
(i > index && arr[i] == arr[i - 1]) and breaking early when arr[i] > target. Recurse
to i + 1 with target - arr[i], backtrack, and record currCombination when target == 0.

Time Complexity : O(2^N * K)
In the worst case, where N = arr.size() and K is the average combination length (for
copying currCombination into ans; sorting takes O(N log N)).

Aux. Space Req. : O(N)
For the recursion stack and currCombination (plus O(log N) for std::sort and O(X * K)
for the returned ans, where X <= 2^N is the number of unique combinations).

Note : Sorts arr in-place. Assumes positive integers (> 0): negative numbers break the
arr[i] > target pruning check, and the target == 0 base case has no return statement
(so 0 values would keep recursing).
*/
vector<vector<int>> combinationSum2_2(vector<int> &arr, int target)
{
    vector<vector<int>> ans;
    vector<int> currCombination;

    sort(arr.begin(), arr.end());

    findCombinations2(0, arr, target, currCombination, ans);

    return ans;
}

int main()
{
    vector<int> arr = {2, 5, 3, 4, 5, 4, 1};
    cout << "Array : ";
    display(arr);

    int target = 8;

    vector<vector<int>> combinations = combinationSum2_2(arr, target);

    cout << "Combinations having sum = " << target << endl;
    display(combinations);

    return 0;
}