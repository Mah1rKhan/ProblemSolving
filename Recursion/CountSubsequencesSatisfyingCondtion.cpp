/*
Problem Description : Given an array of integers and a target integer, count the
number of non-empty subsequences such that the sum of the minimum element and the
maximum element in the subsequence is less than or equal to the target.

for ex.
nums = [3, 5, 6, 7], target = 9

4
(Valid non-empty subsequences are [3], [3, 5], [3, 6], and [3, 5, 6])

Note : Empty subsequences are not counted. Both functions sort the input array
in-place. Elements are treated by position (subsequences from different indices with
equal values are counted separately). Both implementations have overflow/modulo issues
on large arrays (see function notes).
*/
#include <iostream>
using namespace std;

void f(vector<int> &nums, int ind, int target, vector<int> &currSubsequence, int &count)
{
    if (ind == nums.size())
    {
        if (currSubsequence.empty())
        {
            return;
        }
        int i = 0, j = currSubsequence.size() - 1;
        if (currSubsequence[i] + currSubsequence[j] <= target)
        {
            count++;
        }
        return;
    }

    // pick condition
    currSubsequence.push_back(nums[ind]);
    f(nums, ind + 1, target, currSubsequence, count);

    // not pick codition
    currSubsequence.pop_back();
    f(nums, ind + 1, target, currSubsequence, count);
}
/*
Algorithm Used : Brute Force (Recursive Subsequence Generation)
Intuition : Sort nums first so the first and last elements of any subsequence are its
min and max. Use pick and not-pick recursively to generate every subsequence, skip
empty ones at the base case, and increment count whenever first + last <= target.

Time Complexity : O(2^N)
Where N = nums.size() (sorting takes O(N log N)).

Aux. Space Req. : O(N)
For the recursion stack and currSubsequence (plus O(log N) for std::sort).

Note : Sorts nums in-place. Uses int for count (which overflows for N >= 31 if many
subsequences qualify) and defines mod as 10e9 + 7 (10^10 + 7) instead of 1e9 + 7
(10^9 + 7).
*/
int numSubseq1(vector<int> &nums, int target)
{
    sort(nums.begin(), nums.end());
    int count = 0;
    vector<int> currSubsequence;

    f(nums, 0, target, currSubsequence, count);
    long long mod = 10e9 + 7;
    return (count) % mod;
}

/*
Algorithm Used : Sorting and Two Pointers
Intuition : Sort arr and use two pointers i (left) and j (right). When
arr[i] + arr[j] <= target, every subset of elements from (i, j] paired with arr[i] is
valid, so add 2^(j - i) to ans, track that singleton in count, and advance i; else
decrement j. Then add valid single-element subsequences (arr[i] <= target / 2) and
subtract count to avoid double-counting singletons.

Time Complexity : O(N log N)
Where N = arr.size().

Aux. Space Req. : O(log N)
For std::sort.

Note : Sorts arr in-place. Uses 1 << n (32-bit int shift) without modulo arithmetic,
causing integer overflow / undefined behavior when j - i >= 31 (including the
46-element input in main). Also, arr[i] <= target / 2 can miscount single-element
subsequences when target is negative and odd due to integer division truncating toward
zero.
*/
int numSubseq2(vector<int> &arr, int target)
{
    sort(arr.begin(), arr.end());

    long long count = 0;
    int ans = 0;
    int i = 0, j = arr.size() - 1;
    while (i < j)
    {
        if (arr[i] + arr[j] <= target)
        {
            int n = j - i;
            ans += (1 << n);
            count++;
            i++;
        }
        else
        {
            j--;
        }
    }

    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] <= target / 2)
        {
            ans++;
        }
    }

    ans = ans - count;
    return ans;
}

int main()
{
    vector<int> arr = {14, 4, 6, 6, 20, 8, 5, 6, 8, 12, 6, 10, 14, 9, 17, 16, 9, 7, 14, 11, 14, 15, 13, 11, 10, 18, 13, 17, 17, 14, 17, 7, 9, 5, 10, 13, 8, 5, 18, 20, 7, 5, 5, 15, 19, 14};
    int count = numSubseq2(arr, 22);

    cout << count;
    return 0;
}