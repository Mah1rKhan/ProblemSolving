/*
Problem Description : Given an array of integers and an integer K, count the total
number of subsequences whose elements sum to K.

for ex.
arr = [1, 2, 1], k = 2

Number of subsequences with sum 2 : 2
(The subsequences are [1, 1] and [2])

Note : Works with positive, zero, and negative integers as well as duplicate elements
(elements at different indices form distinct subsequences). The empty subsequence has
sum 0, so if k == 0 it is included in the count (e.g., an empty array with k == 0
returns 1).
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

int count(int ind, vector<int> &arr, int sum, int k)
{
    // Base condtion
    if (ind == arr.size())
    {
        if (sum == k)
        {
            return 1;
        }
        return 0;
    }

    // Pick condition
    sum += arr[ind];
    int left = count(ind + 1, arr, sum, k);

    // Not pick condition
    sum -= arr[ind];
    int right = count(ind + 1, arr, sum, k);

    return left + right;
}

/*
Algorithm Used : Recursion (Pick / Not-Pick Subsequence Enumeration)
Intuition : Use 1. pick (add to sum) and 2. not pick (subtract from sum) to find all
the subsequences. In the base case, return 1 if the condition (sum == k) is satisfied,
and return 0 if not. Do this recursively for all the subsequences and return the total
in the end.

Time Complexity : O(2^N)
Where N = arr.size().

Aux. Space Req. : O(N)
For the recursion stack.

Note : Does not use early pruning, so it handles negative numbers and zeros accurately,
though large N will be slow due to exponential calls.
*/
int countSubsequences(vector<int> &arr, int k)
{
    int sum = 0;
    return count(0, arr, sum, k);
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7};

    cout << "The array is : ";
    display(arr);

    int k = 70;

    int count = countSubsequences(arr, k);

    cout << "Number of subsequences with sum " << k << " : " << count;

    return 0;
}