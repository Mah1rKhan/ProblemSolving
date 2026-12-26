/*
Problem Description : Given an array of integers, find the sum of every possible subset
and return all subset sums sorted in non-decreasing order.

for ex.
arr = [1, 3, 2]

0 1 2 3 3 4 5 6

Note : Includes the empty subset (sum = 0), so an empty input array returns [0].
Duplicate sums arising from different subsets (such as 3 from {3} and {1, 2}) are
retained in the output. Works with negative, zero, and positive integers within signed
32-bit int range.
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

void findSubsetSums(int index, vector<int> &arr, int sum, vector<int> &ans)
{
    // base condition
    if (index >= arr.size())
    {
        ans.push_back(sum);
        return;
    }

    // pick condtion
    findSubsetSums(index + 1, arr, sum + arr[index], ans);

    // not pick condition
    findSubsetSums(index + 1, arr, sum, ans);
}

/*
Algorithm Used : Recursion (Pick / Not-Pick) and Sorting
Intuition : Use pick and not-pick recursively to compute the sum of every subset: at
each index, either add the element to the running sum or leave the sum unchanged,
record the sum at the end of the array, and then sort all recorded sums in
non-decreasing order.

Time Complexity : O(N * 2^N)
Where N = arr.size() (O(2^N) to compute all 2^N subset sums, plus O(2^N * log(2^N)) =
O(N * 2^N) to sort them).

Aux. Space Req. : O(N)
For the recursion stack and std::sort (O(log(2^N)) = O(N)), plus O(2^N) for the
returned ans vector.

Note : Retains duplicate subset sums and always includes 0 for the empty subset. Uses
32-bit int for sum, which may overflow if subset sums exceed INT_MAX or fall below
INT_MIN.
*/
vector<int> subsetSum(vector<int> &arr)
{
    vector<int> ans;
    int sum = 0;

    findSubsetSums(0, arr, sum, ans);

    sort(ans.begin(), ans.end());

    return ans;
}

int main()
{
    vector<int> arr = {1, 3, 2};
    cout << "Array : ";
    display(arr);

    vector<int> sums = subsetSum(arr);

    cout << "Subset sums : ";
    display(sums);

    return 0;
}