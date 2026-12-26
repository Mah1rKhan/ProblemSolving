/*
Problem Description : Given an array of integers and a target sum k, find and return
any one subsequence whose elements sum to k.

for ex.
arr = {1, 2, 3, 4}, k = 5

Subsequence with sum 5 : 1 4

Note : A subsequence keeps relative element order without requiring contiguity. Returns
an empty vector if no subsequence sums to k (also note that if k = 0 and no non-empty
subsequence sums to 0, the empty subsequence matches and returns an empty vector, which
main treats as no subsequence). Works with negative numbers and zeros as well as
positive integers.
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

bool f(int index, vector<int> &arr, int sum, int k, vector<int> &subseq)
{
    if (index == arr.size())
    {
        if (sum == k)
        {
            return true;
        }
        return false;
    }

    // pick condition
    subseq.push_back(arr[index]);
    sum += arr[index];

    if (f(index + 1, arr, sum, k, subseq) == true)
    {
        // Answer stored in subseq
        return true;
    }

    // Not pick condition
    subseq.pop_back();
    sum -= arr[index];

    if (f(index + 1, arr, sum, k, subseq) == true)
    {
        // Answer stored in subseq
        return true;
    }

    // If all recursive calls return false , then
    return false;
}

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick with Early Termination)
Intuition : Use the concept of 1. pick (add element to sum and subseq) and 2. not pick
(remove from subseq and subtract from sum) recursively to search for a subsequence with
sum == k. Use a bool return type: whenever we find the first subsequence with sum == k,
return true, and whenever we get true during recursion, break the recursion by
returning true.

Time Complexity : O(2^N)
In the worst case, where N is arr.size() (each element has two choices, pick or not
pick, and all 2^N combinations are checked if no valid subsequence exists)

Aux. Space Req. : O(N)
For the recursion call stack of depth N and the subseq vector storing at most N
elements

Note : Always explores picking an element before skipping it, stopping as soon as the
first subsequence summing to k is found. If k = 0 and no non-empty subsequence sums to
0, it matches the empty subsequence and returns an empty vector.
*/
vector<int> subsequenceWithSumK(vector<int> &arr, int k)
{
    int sum = 0;
    vector<int> subseq;

    f(0, arr, sum, k, subseq);

    return subseq;
}

int main()
{

    vector<int> arr = {1, 2, 3, 4, 5, 6, 7};
    cout << "Array is : ";
    display(arr);

    int k = 200;
    vector<int> subseq = subsequenceWithSumK(arr, k);

    if (!subseq.empty())
    {
        cout << "The subsequence with sum " << k << " is : ";
        display(subseq);
    }

    else
    {
        cout << "There is no subsequence with sum " << k;
    }

    return 0;
}