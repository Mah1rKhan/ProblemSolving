/*
Problem Description : Given an array of integers and a target integer k, find all
subsequences of the array whose elements sum to k.

for ex.
arr = [1, 2, 3, 4, 5, 6, 7], k = 7

Subsequences with sum 7 :
1 2 4
1 6
2 5
3 4
7

Note : Explores all 2^N pick/not-pick combinations without pruning, so it works for
positive, zero, and negative integers. Does not deduplicate duplicate input values
(elements at different indices are treated as distinct choices). If k == 0, the empty
subsequence is included as a valid answer; if no subsequence sums to k, an empty list
is returned.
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

void display(vector<vector<int>> &arr)
{
    for (auto row : arr)
    {
        display(row);
    }
}

void generate(vector<int> &arr, int ind, int sum, int k, vector<vector<int>> &subsequences,
              vector<int> &currSubsequence)
{
    if (ind == arr.size())
    {
        if (sum == k)
        {
            subsequences.push_back(currSubsequence);
        }
        return;
    }

    // Pick condition
    currSubsequence.push_back(arr[ind]);
    // sum += arr[ind];
    generate(arr, ind + 1, sum + arr[ind], k, subsequences, currSubsequence);

    // Not pick condition
    currSubsequence.pop_back();
    // sum -= arr[ind];
    generate(arr, ind + 1, sum, k, subsequences, currSubsequence);
}

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use the concept of 1. pick and 2. not pick (pick and then remove) to
generate all subsequences. Keep a sum variable to store the current sum: when picking,
include the element in the subsequence and add it to the recursive call's sum; when
not picking, remove the element and keep the sum unchanged. Do this recursively, and at
the end of the array, if sum equals k, push that subsequence into the answer to get all
valid subsequences satisfying sum == k.

Time Complexity : O(N * 2^N)
In the worst case, where N = arr.size() (generates all 2^N subsequences, and copying
each matching subsequence of length up to N into subsequences takes O(N)).

Aux. Space Req. : O(N)
For the recursion stack and currSubsequence (plus up to O(X * N) for the returned
subsequences vector, where X is the number of valid subsequences, up to 2^N).

Note : Generates all 2^N combinations without early stopping on sum > k, so it handles
negative numbers and zeros too, but may produce duplicate subsequences if arr contains
duplicate values.
*/
vector<vector<int>> subsequencesWithSumK(vector<int> &arr, int k)
{
    int sum = 0;
    vector<int> currSubsequence;
    vector<vector<int>> subsequences;

    generate(arr, 0, sum, k, subsequences, currSubsequence);

    return subsequences;
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7};
    cout << "Array is : ";
    display(arr);

    int k = 7;

    vector<vector<int>> ans = subsequencesWithSumK(arr, k);

    cout << "Subsequences with sum " << k << " are :" << endl;

    display(ans);

    return 0;
}