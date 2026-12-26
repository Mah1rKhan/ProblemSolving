/*
Problem Description : Given an array of integers, generate and print all possible
subsequences (the power set) of the array along with a 1-based sequence number for each
subsequence.

for ex.
arr = [0, 1, 2]

1: 0 1 2
2: 0 1
3: 0 2
4: 0
5: 1 2
6: 1
7: 2
8: {}

Note : Includes the empty subsequence printed as {}; an empty array (n == 0) prints
"1: {}". Preserves relative order of elements from arr and does not deduplicate if arr
contains duplicate values. Caller should pass index = 0, an empty subArr, and
count = 0.
*/
#include <iostream>
#include <vector>
using namespace std;
/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use pick and not pick approach recursively to generate all subsequences,
keeping a subArr vector to store the current subsequence. When picking an element,
push arr[index] into subArr and move ahead to index + 1; then pop it to backtrack
and move ahead without picking it. When index reaches n, increment count and print
subArr (or "{}" if empty).

Time Complexity : O(N * 2^N)
Where N = n (generates all 2^N subsequences and prints each subsequence of average
length N / 2).

Aux. Space Req. : O(N)
For the recursion call stack and the subArr vector.

Note : Always prints 2^N lines in pick-before-not-pick order; updates count by
reference as each subsequence is printed and restores subArr to empty on return.
*/
void printF(int index, int arr[], int n,
            vector<int> &subArr, int &count)
{
    if (index == n)
    {
        count++;
        cout << count << ':' << ' ';

        for (auto num : subArr)
        {
            cout << num << ' ';
        }
        if (subArr.size() == 0)
        {
            cout << "{}";
        }
        cout << endl;
        return;
    }

    subArr.push_back(arr[index]);

    printF(index + 1, arr, n, subArr, count);

    subArr.pop_back();

    printF(index + 1, arr, n, subArr, count);
}

int main()
{
    int arr[] = {0, 1, 2};
    int n = sizeof(arr) / sizeof(arr[0]);
    vector<int> subArr;
    int count = 0;
    printF(0, arr, n, subArr, count);

    return 0;
}