/*
Problem Description : Given an array of integers and a target sum, find all
combinations of elements from the array whose sum equals the target. Each element in
the array can be chosen an unlimited number of times.

for ex.
arr = [2, 3, 6, 7], target = 7

2 2 3
7

Note : Assumes positive integers (> 0); non-positive elements (<= 0) with
arr[index] <= target cause infinite recursion because the index does not advance when
picking. Does not deduplicate elements in arr, so duplicate input values (like
{1, 2, 2} in main) produce duplicate combinations. Returns [[]] if target == 0, and []
if target < 0 or no valid combination exists.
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

void f(int index, vector<int> &arr, vector<int> &currSubsequence, vector<vector<int>> &ans, int target)
{
    if (index >= arr.size())
    {
        if (target == 0)
        {
            ans.push_back(currSubsequence);
        }
        return;
    }

    if (arr[index] <= target)
    {
        // Pick condition
        currSubsequence.push_back(arr[index]);
        f(index, arr, currSubsequence, ans, target - arr[index]);

        // Remove the picked element
        currSubsequence.pop_back();
    }

    // Do not pick current element
    f(index + 1, arr, currSubsequence, ans, target);
}

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use pick and not-pick to find all possible combinations: 1. If
arr[index] <= target, pick it, reduce target for the next recursive call, and do
not advance the index (since the same element can be used multiple times); 2. When
returning from the pick recursive call, remove the picked element for the next
combination; 3. Then explore not picking the element, moving to the next index
without reducing target; 4. When index reaches arr.size() and target == 0, add
currSubsequence to ans.

Time Complexity : O(2^(N + T/M) * K)
In the worst case for positive integers, where N = arr.size(), T = target,
M = min(arr), and K is the average combination length (for copying currSubsequence
into ans).

Aux. Space Req. : O(N + T/M)
For the recursion stack and currSubsequence (plus O(X * K) for the returned ans,
where X is the number of valid combinations).

Note : Assumes all elements in arr are positive (> 0); elements <= 0 can cause
infinite recursion. Does not skip duplicate elements in arr, so duplicate entries
produce duplicate combinations.
*/
vector<vector<int>> combinationSum(vector<int> &arr, int target)
{
    // Find all the combinations of arr whose sum equals to target
    vector<vector<int>> ans;
    vector<int> currSubsequence;
    f(0, arr, currSubsequence, ans, target);
    return ans;
}

void display(vector<vector<int>> &subsequences)
{
    for (auto subsequence : subsequences)
    {
        display(subsequence);
    }
}

int main()
{
    vector<int> arr = {1, 2, 2};

    cout << "Array : ";
    display(arr);

    int target = 4;
    cout << "Target : " << target << endl;

    cout << "Combinations having sum = " << target << " :" << endl;
    vector<vector<int>> ans = combinationSum(arr, target);

    display(ans);

    return 0;
}