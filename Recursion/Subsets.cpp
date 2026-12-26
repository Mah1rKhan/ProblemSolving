/*
Problem Description : Given an array of integers, find and return all possible
subsequences (the power set) of the array.

for ex.
arr = [1, 2, 3]

1 2 3
1 2
1 3
1
2 3
2
3
{}

Note : Includes the empty subsequence ({}). If the input array is empty, returns a list
containing only the empty subsequence ([[]]). Does not remove duplicates if the input
array contains duplicate values, and preserves relative element order within each
subsequence.
*/
#include <iostream>
using namespace std;

void display(vector<vector<int>> &subsequences)
{
    int count = 1;
    for (auto subsequence : subsequences)
    {
        cout << count++ << " : ";
        if (subsequence.empty())
        {
            cout << "{}" << endl;
            break;
        }
        for (auto x : subsequence)
        {
            cout << x << ' ';
        }
        cout << endl;
    }
}

void subsequence(int index, vector<int> &arr, vector<int> &currSubsequence, vector<vector<int>> &ans)
{
    if (index >= arr.size())
    {
        ans.push_back(currSubsequence);
        return;
    }

    // 1. Pick the current index element
    currSubsequence.push_back(arr[index]);

    // 2. Go to next index and repeat from step 1
    subsequence(index + 1, arr, currSubsequence, ans);

    // 3. Remove current index element
    currSubsequence.pop_back();

    // 4. Go to next index and repeat from step 1
    subsequence(index + 1, arr, currSubsequence, ans);
}

/*
Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
Intuition : Use pick and not-pick recursively on all elements of the array: at each
index, push the element into the current subsequence and recurse, then pop it and
recurse again, saving the current subsequence once the end of the array is reached.

Time Complexity : O(N * 2^N)
Where N = arr.size() (generates 2^N subsequences and copies each subsequence of
average length N / 2 into ans).

Aux. Space Req. : O(N)
For the recursion stack and currSubsequence (plus O(N * 2^N) for the returned ans
vector).

Note : Does not deduplicate subsets when arr contains duplicate values. Because 2^N
subsets are stored in memory, large inputs (e.g., N >= 25) require significant time and
memory.
*/
vector<vector<int>> getSubsequences(vector<int> &arr)
{
    vector<vector<int>> ans;
    vector<int> currSubsequence;
    subsequence(0, arr, currSubsequence, ans);
    return ans;
}

int main()
{
    vector<int> arr = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    vector<vector<int>> ans = getSubsequences(arr);

    display(ans);

    return 0;
}