/*
Problem Description : Given an array of integers and a target integer k, find and print
all subsequences of the array whose elements sum to k.

for ex.
arr = [1, 2, 1], k = 2

1 1
2

Note : Explores all 2^N pick/not-pick combinations without pruning, so it works with
positive, zero, and negative numbers. Does not deduplicate duplicate input values
(elements at different indices are treated as distinct choices). If k == 0, the empty
subsequence matches and prints a blank line; if no subsequence sums to k, prints
nothing. Caller should pass ind = 0, an empty subArr, and sum = 0.
*/
#include <iostream>
#include <vector>
using namespace std;

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use pick (push arr[ind] to subArr and add to sum) and not pick (pop from
subArr and subtract from sum) recursively to generate all subsequences. At the base
case ind == size, if sum == k, print all elements in subArr.

Time Complexity : O(N * 2^N)
In the worst case, where N = size (visits all 2^N leaves, and up to 2^N matching
subsequences can each take O(N) time to print).

Aux. Space Req. : O(N)
For the recursion call stack and the subArr vector.

Note : Does not prune when sum > k, so it handles negative numbers and zeros accurately
at the cost of always traversing all 2^N combinations. Uses 32-bit int for sum, which
may overflow if subset sums exceed INT_MAX or fall below INT_MIN.
*/
void printF(int ind, int arr[], int size, vector<int> &subArr, int sum, int k)
{
    if(ind == size)
    {
        if(sum == k)
        {
            for(auto num : subArr)
            {
                cout << num << ' ';
            }
            cout << endl;
            
        }
        return;
    }

    // To pick the element 

    subArr.push_back(arr[ind]);
    sum = sum+arr[ind];
    printF(ind+1, arr, size, subArr, sum, k);

    // To remove the picked element
    subArr.pop_back();
    sum = sum-arr[ind];

    // To not pick the element
    printF(ind+1, arr, size, subArr, sum, k);


}

int main()
{
    int arr[] = {1,2,2,1,4,2,2};
    int size = sizeof(arr)/sizeof(arr[0]);

    vector <int> subArr;
    int sum = 0;
    int k = 4;

    printF(0, arr, size, subArr, sum, k);

    return 0;
}