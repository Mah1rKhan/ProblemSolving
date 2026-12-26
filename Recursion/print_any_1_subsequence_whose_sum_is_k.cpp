/*
Problem Description : Given an array of integers and a target integer k, find and print
any one subsequence of the array whose elements sum to k, returning true if such a
subsequence exists and false otherwise.

for ex.
arr = [1, 2, 3, 4, 2], k = 4

1 3

Note : Stops searching as soon as the first valid subsequence (in pick-before-not-pick
order) is found and printed. Does not prune on sum > k, so it supports positive, zero,
negative, and duplicate elements. If k == 0 and no non-empty subsequence summing to 0
is picked first, the empty subsequence matches and prints a blank line (returning
true); if no subsequence sums to k, prints nothing and returns false. Caller should
pass ind = 0, an empty subArr, and sum = 0.
*/
#include <iostream>
#include <vector>
using namespace std;

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick Early-Exit Search)
Intuition : Use pick (add element to subArr and sum) and not pick (remove from subArr
and subtract from sum) recursively to search for a subsequence with sum == k. Use a
bool return type so as soon as a valid subsequence is printed at the base case and
returns true, every caller returns true immediately to stop further recursion.

Time Complexity : O(2^N)
In the worst case, where N = size (stops early as soon as one valid subsequence is
found and printed in O(N) time).

Aux. Space Req. : O(N)
For the recursion call stack and the subArr vector.

Note : Mutates subArr during traversal; returns immediately upon finding a match
without popping the matched elements from subArr, whereas returning false restores
subArr to empty. Uses 32-bit int for sum, which may overflow if subset sums exceed
INT_MAX or fall below INT_MIN.
*/
bool printF(int ind, int arr[], int size, vector<int> &subArr, int sum, int k)
{
    if(ind == size)
    {
        // condition satisfied
        if(sum == k)
        {
            for(auto num : subArr)
            {
                cout << num << ' ';
            }
            cout << endl;
            return true;
            
        }
        // condition not satisfied
        return false;
    }

    // To pick the element 

    subArr.push_back(arr[ind]);
    sum = sum+arr[ind];
    if(printF(ind+1, arr, size, subArr, sum, k) == true)
    {
        return true;
    }

    // To remove the picked element
    subArr.pop_back();
    sum = sum-arr[ind];

    // To not pick the element
    if(printF(ind+1, arr, size, subArr, sum, k) == true)
    {
        return true;
    }

    return false;


}

int main()
{
    int arr[] = {1,2,3,4,2};
    int size = sizeof(arr)/sizeof(arr[0]);

    vector <int> subArr;
    int sum = 0;
    int k = 4;

    printF(0, arr, size, subArr, sum, k);

    return 0;
}