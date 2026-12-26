/*
Problem Description : Given an array of integers that may contain duplicates, find and
return all unique subsets (subsequences) of the array.

for ex.
arr = [1, 2, 3, 2]

1 : {}
2 : 1
3 : 1 2
4 : 1 2 2
5 : 1 2 2 3
6 : 1 2 3
7 : 1 3
8 : 2
9 : 2 2
10 : 2 2 3
11 : 2 3
12 : 3

Note : Includes the empty subset ({}); if the input array is empty, returns [[]]. Sorts
the input array in-place to skip duplicate elements at the same recursion level, so
elements inside each subset appear in non-decreasing order and the caller's array is
mutated.
*/
#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    if (arr.empty())
    {
        cout << "{}" << endl;
        return;
    }
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &subsequences)
{
    int count = 1;
    for (auto subsequence : subsequences)
    {
        cout << count++ << " : ";
        display(subsequence);
    }
}

void generateSubsequences(int index, vector<int> &arr, vector<int> &currSubseq, vector<vector<int>> &ans)
{
    // step 1: Push the subseq of size = index in the ans
    ans.push_back(currSubseq);

    for (int i = index; i < arr.size(); i++)
    {
        if (i > index && arr[i] == arr[i - 1])
            continue; // avoid duplicates condition

        // step 2:  Pick up the curr index element (make subsequence of size index+1)
        currSubseq.push_back(arr[i]);

        // step 3: Move ahead to find other unique subsequences
        generateSubsequences(i + 1, arr, currSubseq, ans);

        // step 4: While backtracking , remove the picked up element in step 2 to generate other
        // subsequences
        currSubseq.pop_back();
    }
}

/*
Algorithm Used : Sorting with Recursion and Backtracking (Duplicate Skipping)
Intuition : Sort the array and use the duplicate-checking condition to avoid
duplicates. Start from an empty subsequence (size = 0), push the current subsequence
into ans on every recursive call, and for every element from index to the last index,
use pick and not-pick (pick arr[i] to form a subsequence of size + 1, recurse, then
pop it on backtracking) to generate all unique subsequences.

Time Complexity : O(N * 2^N)
In the worst case (when all elements are distinct), where N = arr.size() (O(N log N)
to sort arr, plus generating up to 2^N unique subsets and copying each into ans).

Aux. Space Req. : O(N)
For the recursion stack and currSubseq, plus O(log N) for std::sort (and up to
O(N * 2^N) for the returned ans vector).

Note : Sorts arr in-place as a prerequisite for duplicate skipping, modifying the
caller's input order.
*/
vector<vector<int>> getUniqueSubsets(vector<int> &arr)
{
    vector<vector<int>> ans;
    vector<int> currSubseq;

    // Sort the array for optimal algorithm to work , to avoid duplicates
    sort(arr.begin(), arr.end());

    // Call the function
    generateSubsequences(0, arr, currSubseq, ans);

    return ans;
}

int main()
{
    vector<int> arr = {1, 2, 3, 2};

    cout << "Array : ";
    display(arr);

    vector<vector<int>> subsequences = getUniqueSubsets(arr);

    cout << "Subsequences : " << endl;
    display(subsequences);

    return 0;
}
