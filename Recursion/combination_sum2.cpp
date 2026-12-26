/*
Problem Description : Given an array of integers (which may contain duplicates) and a
target sum, find all unique combinations of elements from the array whose sum equals
the target. Each element at a given index may be used at most once, and duplicate
combinations are avoided.

for ex.
arr = [2, 5, 2, 1, 2], target = 5

1 2 2
5

Note : Assumes positive integers (> 0) for both functions. combinationSum2_1 does not
sort arr before recursion, so identical multisets in different input orders (e.g.
[2, 1] and [1, 2]) are kept as separate entries in the set unless arr is already
sorted. combinationSum2_2 sorts arr in-place and has the return statement in its
target == 0 check commented out, which keeps recursing on 0 or negative values. Both
pruning checks fail if negative numbers and negative targets are involved.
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

void display(vector<vector<int>> combinations)
{
    for (auto combination : combinations)
    {
        display(combination);
    }
}

void f1(int index, vector<int> &arr, int target, vector<int> &currSubsequece, set<vector<int>> &st)
{
    // Base condition

    if (index == arr.size())
    {
        if (target == 0)
        {
            st.insert(currSubsequece);
        }
        return;
    }

    if (arr[index] <= target)
    {
        // pick current element
        currSubsequece.push_back(arr[index]);

        // move forward
        f1(index + 1, arr, target - arr[index], currSubsequece, st);

        // remove picked element
        currSubsequece.pop_back();
    }
    // Do not pick current element
    f1(index + 1, arr, target, currSubsequece, st);
}

/*
Algorithm Used : Recursion and Backtracking with Set Deduplication (Pick / Not-Pick)
Intuition : Use pick and not-pick recursively, advancing to index + 1 on every call so
each element is used at most once. If arr[index] <= target, pick the element, subtract
it from target, recurse to index + 1, and backtrack by popping it; also recurse
without picking it. When index == arr.size() and target == 0, insert currSubsequence
into the set st to deduplicate identical sequences, then copy st into ans.

Time Complexity : O(2^N * K * log S)
Where N = arr.size(), K is the average combination length, and S <= 2^N is the number
of unique subsequences stored in st (plus O(S * K) to build ans).

Aux. Space Req. : O(N + S * K)
Where O(N) is for the recursion stack and currSubsequence, and O(S * K) is for the
set st and returned ans.

Note : Does not sort arr before recursing, so combinations with the same elements in
different orders are treated as distinct by st unless arr is sorted. The pruning check
arr[index] <= target assumes non-negative numbers and misses valid combinations when
negative values/targets are present.
*/
vector<vector<int>> combinationSum2_1(vector<int> &arr, int target)
{
    set<vector<int>> st;

    vector<int> currSubsequence;
    f1(0, arr, target, currSubsequence, st);

    vector<vector<int>> ans(st.begin(), st.end());

    return ans;
}

void f2(int index, vector<int> &arr, int target, vector<int> &currSubsequence, vector<vector<int>> &ans)
{

    if (target == 0)
    {
        ans.push_back(currSubsequence);
        // return;
    }

    for (int i = index; i < arr.size(); i++)
    {
        // Skip conditon for element at same index in subsequence
        if (i > index && arr[i] == arr[i - 1])
        {
            continue;
        }

        // Skip further recursions for current subsequence
        if (arr[i] > target)
        {
            break;
        }

        // pick current element
        currSubsequence.push_back(arr[i]);

        // move ahead for other elements
        f2(i + 1, arr, target - arr[i], currSubsequence, ans);

        // remove picked element
        currSubsequence.pop_back();
    }
}

/*
Algorithm Used : Recursion and Backtracking (Sorted Array with Duplicate Skipping)
Intuition : Sort the array so duplicate elements are adjacent. At each recursion
level, loop from index onwards, skip duplicate elements at the same recursion level
(i > index && arr[i] == arr[i - 1]), and break early when arr[i] > target. Pick
arr[i], recurse to i + 1 with target - arr[i], backtrack by popping it, and record
currSubsequence in ans whenever target == 0.

Time Complexity : O(2^N * K)
In the worst case, where N = arr.size() and K is the average combination length (for
copying currSubsequence into ans; sorting takes O(N log N)).

Aux. Space Req. : O(N)
For the recursion stack and currSubsequence (plus O(log N) for std::sort and O(X * K)
for the returned ans, where X <= 2^N is the number of unique combinations).

Note : Sorts arr in-place. Assumes positive integers (> 0): the return statement in
if (target == 0) is commented out (so 0 or negative elements keep recursing after
target == 0), and arr[i] > target breaks early for negative targets.
*/
vector<vector<int>> combinationSum2_2(vector<int> &arr, int target)
{
    sort(arr.begin(), arr.end());

    vector<int> currSubsequence;
    vector<vector<int>> ans;

    f2(0, arr, target, currSubsequence, ans);

    return ans;
}

int main()
{
    vector<int> arr = {2, 5, 3, 4, 5, 4, 1};
    cout << "Array : ";
    display(arr);

    int target = 8;
    cout << "Target : " << target << endl;

    vector<vector<int>> combinations = combinationSum2_2(arr, target);

    cout << "Combinations having sum = " << target << " :" << endl;
    display(combinations);

    return 0;
}