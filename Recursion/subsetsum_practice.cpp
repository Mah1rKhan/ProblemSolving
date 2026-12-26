/*
Problem Description : Given an array of integers, find the sum of every possible
subset and return all subset sums sorted in non-decreasing order.

for ex.
arr = [1, 3, 2]

0 1 2 3 3 4 5 6

Note : Includes the empty subset (sum = 0), so an empty input array returns [0].
Duplicate sums arising from distinct subsets (such as 3 from {3} and {1, 2}) are
retained in the output. Works with positive, zero, and negative integers within signed
32-bit int range, and does not modify the input array.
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

void f(int index, vector<int> &arr, int currSum, vector<int> &ans)
{
    // Base case
    if (index == arr.size())
    {
        ans.push_back(currSum);
        return;
    }

    // Pick the current index element and move ahead
    f(index + 1, arr, currSum + arr[index], ans);

    // Do not pick the current index element and move ahead
    f(index + 1, arr, currSum, ans);
}

/*
Algorithm Used : Recursion (Pick / Not-Pick) and Sorting
Intuition : Use pick and not pick approach to visit all the subsequences, keeping a
currSum variable to store the subset sum. When picking up an element, add it to
currSum and move ahead for next indexes. When not picking the element, do not add it
to currSum and move ahead for next indexes. Push currSum into ans at the base case
and sort ans at the end.

Time Complexity : O(N * 2^N)
Where N = arr.size() (O(2^N) to compute all 2^N subset sums, plus O(2^N * log(2^N)) =
O(N * 2^N) to sort them).

Aux. Space Req. : O(N)
For the recursion call stack and std::sort (O(log(2^N)) = O(N)), plus O(2^N) for the
returned ans vector.

Note : Retains duplicate subset sums and always includes 0 for the empty subset. Uses
32-bit int for currSum, which may overflow if subset sums exceed INT_MAX or fall below
INT_MIN.
*/
vector<int> subsetSum(vector<int> &arr)
{
    vector<int> ans;
    int currSum = 0;

    f(0, arr, currSum, ans);

    sort(ans.begin(), ans.end());

    return ans;
}

int main()
{
    vector<int> arr = {1, 3, 2};

    cout << "Array : ";
    display(arr);

    vector<int> subsetSums = subsetSum(arr);
    cout << "Subset sums : ";
    display(subsetSums);

    return 0;
}