/*
Problem Description : Given an array of integers, find the sum of every possible
subset and return all subset sums sorted in non-decreasing order.

for ex.
arr = [3, 1, 2]

0 1 2 3 3 4 5 6

Note : Includes the empty subset (sum = 0), so an empty input array returns [0].
Duplicate sums arising from distinct subsets (such as 3 from {3} and {1, 2}) are
retained in the output. Works with positive, zero, and negative integers within signed
32-bit int range, and does not modify the input array.
*/
#include <iostream>
#include <vector>
using namespace std;

void findSum(int ind, int sum, vector<int> &arr,
             vector<int> &subset)
{
    if (ind == arr.size())
    {
        subset.push_back(sum);
        return;
    }

    // to pick the element
    findSum(ind + 1, sum + arr[ind], arr, subset);

    // to not pick the element
    findSum(ind + 1, sum, arr, subset);
}

/*
Algorithm Used : Recursion (Pick / Not-Pick) and Sorting
Intuition : Use pick and not pick recursively to visit all subsets while keeping a
running sum. When picking an element, add arr[ind] to sum and move to ind + 1; when
not picking it, keep sum unchanged and move to ind + 1. Once ind reaches arr.size(),
push sum into subset, and finally sort subset in non-decreasing order.

Time Complexity : O(N * 2^N)
Where N = arr.size() (O(2^N) to compute all 2^N subset sums, plus O(2^N * log(2^N)) =
O(N * 2^N) to sort them).

Aux. Space Req. : O(N)
For the recursion call stack and std::sort (O(log(2^N)) = O(N)), plus O(2^N) for the
returned subset vector.

Note : Retains duplicate subset sums and always includes 0 for the empty subset. Uses
32-bit int for sum, which may overflow if subset sums exceed INT_MAX or fall below
INT_MIN.
*/
vector<int> subsetSum(vector<int> &arr)
{
    vector<int> subset;
    // sort(arr.begin(), arr.end());
    int sum = 0;

    findSum(0, sum, arr, subset);
    sort(subset.begin(), subset.end());
    return subset;
}

int main()
{
    vector<int> arr = {3, 1, 2};
    vector<int> result;
    result = subsetSum(arr);

    for (int num : result)
    {
        cout << num << ' ';
    }

    return 0;
}