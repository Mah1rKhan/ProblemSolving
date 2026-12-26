/*
Problem Description : Given an array of positive integers and a target sum, find all
combinations of elements from the array whose sum equals the target. Each element from
the array may be chosen an unlimited number of times.

for ex.
arr = [2, 3, 6, 7], target = 7

Combinations having sum = 7
2 2 3
7

Note : Elements can be reused multiple times. Assumes positive integers (> 0);
non-positive values (<= 0) can cause infinite recursion when arr[index] <= target.
Does not deduplicate elements in arr, so duplicate input values (like in main) produce
duplicate combinations. If target == 0, returns [[]]; if target < 0 or no valid
combination exists, returns an empty list.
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

void display(vector<vector<int>> &arr)
{
    for (auto row : arr)
    {
        display(row);
    }
}

void f(vector<int> &arr, int index, int target, vector<int> &currCombination, vector<vector<int>> &ans)
{
    // base condition
    if (index >= arr.size())
    {
        if (target == 0)
        {
            ans.push_back(currCombination);
        }
        return;
    }

    // pick current index element
    if (arr[index] <= target)
    {
        currCombination.push_back(arr[index]);
        f(arr, index, target - arr[index], currCombination, ans);

        // remove the picked element
        currCombination.pop_back();
    }

    // do not pick current index element
    f(arr, index + 1, target, currCombination, ans);
}

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use pick and not-pick recursively. If arr[index] <= target, pick the
current element (stay at the same index so it can be reused and subtract it from
target), then backtrack by removing it and try skipping to the next index. When the
end of the array is reached and target == 0, add the current combination to ans.

Time Complexity : O(2^(N + T/M) * K)
In the worst case for positive integers, where N = arr.size(), T = target,
M = min(arr), and K is the average combination length (for copying currCombination
into ans).

Aux. Space Req. : O(N + T/M)
For the recursion stack and currCombination (plus O(X * K) for the returned ans,
where X is the number of valid combinations).

Note : Assumes all elements in arr are positive (> 0); an element <= 0 with
arr[index] <= target triggers infinite recursion. Does not skip duplicate elements in
arr, so duplicate entries produce duplicate combinations.
*/
vector<vector<int>> combinationSum(vector<int> &arr, int target)
{
    vector<vector<int>> ans;
    vector<int> currCombination;

    f(arr, 0, target, currCombination, ans);

    return ans;
}

int main()
{
    vector<int> arr = {2, 5, 3, 4, 5};
    int target = 8;

    cout << "Array : ";
    display(arr);

    vector<vector<int>> combinations = combinationSum(arr, target);

    cout << "Combinations having sum = " << target << endl;
    display(combinations);

    return 0;
}