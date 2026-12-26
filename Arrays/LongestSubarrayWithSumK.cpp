/*
Problem Description : Given an array of positive integers and an integer k, find the
length of the longest contiguous subarray whose elements sum to k.

for ex.
arr = [2, 3, 1, 1, 2, 3, 1, 2], k = 4

Length of longest subarray with sum 4 : 3

Note : A subarray is a contiguous part of the array. Returns 0 if no non-empty
subarray sums to k. The brute-force and hash-map solutions also handle zeros and
negative numbers, whereas the sliding-window solution requires non-negative elements
and a non-empty array.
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
Algorithm Used : Brute Force (Nested Loops)
Intuition : Find the sum of all subarrays using nested loops and maximize the length
whenever the sum equals k.

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Works with positive, zero, and negative integers (assuming subarray sums fit
in int).
*/
int longestSubarray1(vector<int> &arr, int k)
{

    int max = 0;
    for (int i = 0; i < arr.size(); i++)
    {

        int sum = 0;
        for (int j = i; j < arr.size(); j++)
        {
            sum += arr[j];
            if (sum == k && (j - i + 1) > max)
            {
                max = j - i + 1;
            }
        }
    }
    return max;
}

/*
Algorithm Used : Prefix Sum with Hash Map (unordered_map)
Intuition : Use a hash map to store the earliest index of each prefix sum, and check
at each step if there exists a previous prefix sum (sum - k) to form a subarray
summing to k and maximize the length.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of the
array.

Aux. Space Req. : O(N)
For storing earliest prefix sum indices in the hash map.

Note : Works with positive, zero, and negative integers because only the first index
of each prefix sum is stored.
*/
int longestSubarray2(vector<int> &arr, int k)
{
    unordered_map<long long, int> prefixSum;
    long long sum = 0;
    int maxLen = 0;
    for (int i = 0; i < arr.size(); i++)
    {
        sum += arr[i];

        if (sum == k)
        {
            maxLen = i + 1;
        }

        long long rem = sum - k;
        if (prefixSum.find(rem) != prefixSum.end())
        {
            int len = i - prefixSum[rem];
            maxLen = max(len, maxLen);
        }
        if (prefixSum.find(sum) == prefixSum.end())
        {
            prefixSum[sum] = i;
        }
    }
    return maxLen;
}

/*
Algorithm Used : Two Pointers (Sliding Window)
Intuition : Use the two-pointer approach; whenever the current sum goes above k,
start shrinking the window from the left end, and whenever it equals k, maximize the
length.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Requires all array elements to be non-negative (>= 0) and assumes a non-empty
array (accesses arr[0] unconditionally; fails on empty input).
*/
int longestSubarray3(vector<int> &arr, int k)
{
    int maxLen = 0;
    int n = arr.size();
    int i = 0, j = 0;
    int currSum = arr[0];

    while (i < n)
    {
        while (j <= i && currSum > k)
        {
            currSum -= arr[j];
            j++;
        }

        if (currSum == k)
        {
            maxLen = max(maxLen, i - j + 1);
        }

        i++;
        if (i < n)
        {
            currSum += arr[i];
        }
    }
    return maxLen;
}

int main()
{

    vector<int> arr = {2, 3, 1, 1, 2, 3, 1, 2};
    int k = 4;

    cout << "Array : ";
    display(arr);
    cout << "Length of longest subarray with sum " << k << " : " << longestSubarray3(arr, k) << endl;

    return 0;
}