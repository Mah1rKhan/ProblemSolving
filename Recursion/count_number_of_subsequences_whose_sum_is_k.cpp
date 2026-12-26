/*
Problem Description : Given an array of non-negative integers and a target sum k, count
the total number of subsequences whose elements sum to k.

for ex.
arr = [1, 2, 1], k = 2

2
(The valid subsequences are [1, 1] and [2])

Note : Assumes non-negative integers (>= 0) due to the early pruning check (sum > k),
which can miss valid subsequences if negative integers are present and returns 0
immediately if k < 0 (when initial sum is 0). Duplicate elements at different indices
form distinct subsequences, and the empty subsequence has sum 0 (so k == 0 includes
the empty subsequence in the count).
*/
#include <iostream>
#include <vector>
using namespace std;

/*
Algorithm Used : Recursion (Pick / Not-Pick Subsequence Enumeration with Early Pruning)
Intuition : Use pick (add arr[ind] to sum) and not pick (subtract arr[ind] back from
sum) recursively to explore all subsequences. Prune early and return 0 if sum exceeds
k, and at the base case return 1 if sum == k else 0, returning L + R as the count.

Time Complexity : O(2^N)
In the worst case, where N = size.

Aux. Space Req. : O(N)
For the recursion stack.

Note : Expects initial call printF(0, arr, size, 0, k). Early pruning (if (sum > k)
return 0) assumes all array elements are >= 0; negative numbers can be pruned
prematurely, and k < 0 returns 0 immediately when starting with sum = 0.
*/
int printF(int ind, int arr[], int size, int sum, int k)
{
    if(sum > k) return 0;
    if(ind == size)
    {
        // condition satisfied
        if(sum == k)
        {
            return 1;
            
        }
        // condition not satisfied
        return 0;
    }

    // To pick the element 
    sum = sum+arr[ind];
    int L = printF(ind+1, arr, size, sum, k);


    // To remove the picked element
    sum = sum-arr[ind];

    // To not pick the element
    int R = printF(ind+1, arr, size, sum, k);

    return L+R;


}

int main()
{
    int arr[] = {2,1,2,3,4,2};
    int size = sizeof(arr)/sizeof(arr[0]);


    int sum = 0;
    int k = 4;

    cout << printF(0, arr, size, sum, k);

    return 0;
}