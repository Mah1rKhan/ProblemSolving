/*
Problem Description : Given an array of integers (which may contain duplicates) and a
target sum, find all unique combinations of elements from the array whose sum equals
the target. Each element at a given index may be used at most once, and duplicate
combinations are not allowed.

for ex.
arr = [2, 5, 2, 1, 2], target = 5

1 2 2
5

Note : Sorts the input array arr in-place. Because findCombination returns immediately
when target == 0, calling it with target == 0 returns [[]] without exploring subsets
containing 0 or cancelling negative/positive elements. The pruning condition
arr[i] > target assumes remaining elements are positive for negative targets, so
negative targets (e.g. arr = [-5, -4], target = -9) can miss valid combinations.
*/
#include <iostream>
#include <vector>
using namespace std;

void findCombination(int ind, int target, vector<int> &arr,
vector<int> &subArr, vector<vector<int>> &ans)
{
    if(target == 0)
    {
        ans.push_back(subArr);
        return;
    }

    for(int i=ind; i<arr.size(); i++)
    {
        if(i>ind && arr[i]==arr[i-1]) continue;
        if(arr[i]>target) break;
        subArr.push_back(arr[i]);
        findCombination(i+1,target-arr[i],arr,subArr,ans);
        subArr.pop_back();
    }

}

/*
Algorithm Used : Recursion and Backtracking (Sorted Array with Duplicate Skipping)
Intuition : Sort the array so duplicate elements sit adjacent. At each recursion
level, iterate from ind to the end, skip duplicate choices at the same level
(i > ind && arr[i] == arr[i - 1]), and stop early if arr[i] > target. Pick arr[i],
recurse to i + 1 with target - arr[i], backtrack by popping it, and save subArr when
target == 0.

Time Complexity : O(2^N * K)
In the worst case, where N = arr.size() and K is the average combination length (for
copying subArr into ans; sorting takes O(N log N)).

Aux. Space Req. : O(N)
For the recursion stack and subArr (plus O(log N) for std::sort and O(X * K) for the
returned ans, where X <= 2^N is the number of unique combinations).

Note : Sorts arr in-place. Returns [[]] immediately if target == 0 without exploring 0
or cancelling pairs, and arr[i] > target pruning can skip valid combinations when
target < 0 with negative numbers.
*/
vector<vector<int>> combinationSum2(vector<int> &arr, int target)
{
    sort(arr.begin(),arr.end());
    vector<int> subArr;
    vector<vector<int>> ans;
    findCombination(0,target,arr,subArr,ans);
    return ans;
}

int main()
{
    vector <int> arr = {5,1,2,3,4,-1,6};
    int target = 5;
    vector<vector<int>> result;
    result = combinationSum2(arr,target);
    for(int i=0; i<result.size(); i++)
    {
        for(int j=0; j<result[i].size(); j++)
        {
            cout << result[i][j] << ' ';
        }
        cout << endl;
    }

}