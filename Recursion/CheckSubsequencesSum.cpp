/*
Problem Description : Given an array of integers and a target integer K, return true
if there exists a subsequence (subset) of the array whose elements sum to K, and false
otherwise.

for ex.
arr = [1, 2, 4, 8, 16], K = 14

true (subsequence [2, 4, 8] has sum 2 + 4 + 8 = 14)

Note : Considers the empty subsequence (sum = 0), so K = 0 returns true even for an
empty array or an array of strictly positive numbers. Supports negative numbers, zeros,
duplicate elements, and unsorted arrays.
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

bool check(int ind, vector<int> &arr, int sum, int k)
{
    // Base case
    if (ind == arr.size())
    {
        if (sum == k)
        {
            return true;
        }
        return false;
    }

    // Pick condition
    sum += arr[ind];

    if (check(ind + 1, arr, sum, k) == true)
    {
        return true;
    }

    // Not pick condition

    sum -= arr[ind];

    if (check(ind + 1, arr, sum, k) == true)
    {
        return true;
    }

    return false;
}

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick Subsequence Search)
Intuition : Use pick and not-pick recursively to explore subsequences of arr. At each
index ind, try picking arr[ind] by adding it to sum and recursing to ind + 1; if that
branch does not find k, backtrack by subtracting arr[ind] and recurse without picking
it. When ind reaches arr.size(), return true if sum == k (stopping early as soon as any
valid subsequence returns true).

Time Complexity : O(2^N)
In the worst case, where N is the size of arr (stops early once a valid subsequence is
found).

Aux. Space Req. : O(N)
For the recursion call stack.

Note : Evaluates the empty subsequence as well (returns true whenever k == 0).
Intermediate sum uses 32-bit int, so large array elements whose subset sum exceeds
INT_MAX or falls below INT_MIN can overflow.
*/
bool checkSubsequenceSum(vector<int> &arr, int k)
{
    int sum = 0;
    return check(0, arr, sum, k);
}

int main()
{
    vector<int> arr = {1, 2, 4, 8, 16};

    cout << "Array is : ";
    display(arr);

    int k = 32;

    if (checkSubsequenceSum(arr, k))
    {
        cout << "There exists a subsequence with sum " << k;
    }
    else
    {
        cout << "There is No possible subsequence with sum " << k;
    }

    return 0;
}