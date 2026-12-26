/*
Problem Description : Given an integer array, find the contiguous subarray (containing
at least one element) with the largest sum and return that sum.

for ex.
arr = {-2, -3, 4, -1, -2, 1, 5, -3}

Maximum sum of the subarray = 7 (from subarray {4, -1, -2, 1, 5})

Note : A subarray must be contiguous and non-empty. If all elements are negative, the
largest single element is the maximum sum. Assumes a non-empty array and uses 32-bit
int sums.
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
Algorithm Used : Brute Force (Three Nested Loops)
Intuition : Generate all subarrays and find the sum of each subarray to track the
maximum sum.

Time Complexity : O(N^3)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Returns INT_MIN if the array is empty; uses 32-bit int sums, which may
overflow on very large values.
*/
int maxSubarraySum1(vector<int> &arr)
{
    int maxSum = INT_MIN;
    int n = arr.size();
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            int currSum = 0;
            for (int k = i; k <= j; k++)
            {
                currSum += arr[k];
            }
            maxSum = max(currSum, maxSum);
        }
    }
    return maxSum;
}

/*
Algorithm Used : Better Approach (Two Nested Loops / Running Sum)
Intuition : Optimize the brute-force approach by maintaining a running subarray sum
in the inner loop instead of using a third loop to recompute it.

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Returns INT_MIN if the array is empty; uses 32-bit int sums, which may
overflow on very large values.
*/
int maxSubarraySum2(vector<int> &arr)
{
    int maxSum = INT_MIN;
    for (int i = 0; i < arr.size(); i++)
    {
        int currSum = 0;
        for (int j = i; j < arr.size(); j++)
        {
            currSum += arr[j];
            if (currSum > maxSum)
            {
                maxSum = currSum;
            }
        }
    }
    return maxSum;
}

/*
Algorithm Used : Optimal (Kadane's Algorithm)
Intuition : Choose only a positive subarray sum when considering the maximum sum;
whenever the running sum drops below 0, reset it to 0 and start a new subarray.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Also prints the maximum-sum subarray to stdout. Unsafe on an empty array (or
if all elements equal INT_MIN) because ansStart and ansEnd remain -1, causing an
out-of-bounds read when printing.
*/
int maxSubarraySum3(vector<int> &arr)
{
    int n = arr.size();
    int maxSum = INT_MIN;
    int currSum = 0;
    int ansStart = -1, ansEnd = -1;
    int start = 0;
    for (int i = 0; i < n; i++)
    {
        if (currSum == 0)
        {
            start = i;
        }
        currSum += arr[i];
        if (currSum > maxSum)
        {
            maxSum = currSum;
            ansStart = start;
            ansEnd = i;
        }
        if (currSum < 0)
        {
            currSum = 0;
        }
    }
    cout << "Array with Maximum sum : ";
    for (int i = ansStart; i <= ansEnd; i++)
    {
        cout << arr[i] << ' ';
    }
    cout << endl;
    return maxSum;
}

int main()
{

    vector<int> arr = {-2, -3, 4, -1, -2, 1, 5, -3};
    cout << "Array : ";
    display(arr);

    int maxSum = maxSubarraySum3(arr);
    cout << "Maximum sum of the subarray : ";
    cout << maxSum << endl;

    return 0;
}