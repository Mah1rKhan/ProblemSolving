/*
Problem Description : Given an array of integers, generate and print all possible
subsequences (the power set) of the array.

for ex.
arr = [3, 1, 2]

3 1 2
3 1
3 2
3
1 2
1
2
{}

Note : Includes the empty subsequence printed as {}; an empty array (size == 0) prints
"{}". Preserves relative order of elements from arr and does not deduplicate if arr
contains duplicate values. Caller should pass ind = 0 and an empty subArr.
*/
#include <iostream>
#include <vector>
using namespace std;

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use pick and not pick approach recursively to generate all subsequences,
keeping a subArr vector to hold the current subsequence. When picking an element,
push arr[ind] into subArr and recurse to ind + 1; then pop it to backtrack and
recurse to ind + 1 without picking it. When ind reaches size, print subArr (or "{}"
if empty).

Time Complexity : O(N * 2^N)
Where N = size (generates all 2^N subsequences and prints each subsequence of average
length N / 2).

Aux. Space Req. : O(N)
For the recursion call stack and the subArr vector.

Note : Prints all 2^N subsequences directly to stdout in pick-before-not-pick order
without storing all subsequences in memory.
*/
void printF(int ind, int arr[], int size, vector<int> &subArr)
{
    if(ind == size)
    {
        for(auto num : subArr)
        {
            cout << num << ' ';
        }
        if(subArr.size() == 0)  cout << "{}";
        cout << endl;
        return;
    }

    // For taking element
    subArr.push_back(arr[ind]);
    printF(ind+1, arr, size, subArr);

    // For removing the already picked element
    subArr.pop_back();

    // For not taking the popped element (means taking next element)
    printF(ind+1, arr, size, subArr);
}

int main()
{
    int arr[] = {3,1,2};
    int size = sizeof(arr)/sizeof(arr[0]);
    vector <int> subArr;

    printF(0, arr, size, subArr);


    return 0;
}