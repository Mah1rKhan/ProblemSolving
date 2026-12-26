/*
Problem Description : Given a strictly increasing array of positive integers `arr` and
a positive integer `k`, find the k-th missing positive integer (starting from 1) that
does not appear in `arr`.

for ex.
arr = [2, 4, 6, 8, 10, 12, 14, 16, 18, 20], k = 10

10th missing number is : 19
(Missing positive integers are 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, ...)

Note : Input array must be sorted in strictly increasing order of positive integers
(>= 1), and k >= 1. The missing number can lie before `arr[0]`, between elements, or
after `arr[n - 1]`. If `arr` is empty, the k-th missing positive integer is `k`.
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
Algorithm Used : Linear Scan (Iterative Shift)
Intuition : We assume the answer is k at first (when the array is empty, the k-th
missing number is k). Then for every number in the array that is <= k, we move k
forward by 1 because that number is not missing.

Time Complexity : O(N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Requires `arr` to be sorted in strictly increasing order of positive integers
(>= 1) and k >= 1. Works safely when `arr` is empty (returns k).
*/
int findKthMissingNumber1(vector<int> &arr, int k)
{
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        if (arr[i] <= k)
        {
            k++;
        }
        else
        {
            break;
        }
    }
    return k;
}

/*
Algorithm Used : Binary Search
Intuition : We use binary search to find the point where k missing numbers are reached
by counting missing numbers at each position (`arr[mid] - (mid + 1)`). The missing
number is `arr[high] + more`, where `more = k - missing = k - (arr[high] - high - 1)`.
Substituting `more` gives `arr[high] + k - arr[high] + high + 1 = high + 1 + k`.

Time Complexity : O(log N)
Where N = arr.size().

Aux. Space Req. : O(1)

Note : Requires `arr` to be sorted in strictly increasing order of positive integers
(>= 1) and k >= 1. Works safely when `arr` is empty (returns k) or when the k-th
missing number falls before `arr[0]` or after `arr[n - 1]`.
*/
int findKthMissingNumber2(vector<int> &arr, int k)
{
    int n = arr.size();
    int low = 0, high = n - 1;

    while (low <= high)
    {
        int mid = (low + (high - low) / 2);
        int missing = arr[mid] - (mid + 1);

        // Missing number is in right side
        if (missing < k)
        {
            low = mid + 1;
        }

        // Missing number is in left side
        else
        {
            high = mid - 1;
        }
    }
    // Missing number is (K+1) numbers ahead than high

    return (high + 1 + k);
}

int main()
{
    vector<int> arr = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    display(arr);

    int k = 10;

    int kthMissingNumber = findKthMissingNumber2(arr, k);

    cout << k << "th missing number is : " << kthMissingNumber;

    return 0;
}