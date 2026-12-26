/*
Problem Description : Given an integer array, rearrange its elements in-place into the
next lexicographically greater permutation. If the array is already in its largest
(descending) permutation, rearrange it into the smallest (ascending) permutation.

for ex.
arr = {0, 1, 3, 2}

output :
0 2 1 3

Note : Modifies the array in-place. Duplicate elements are allowed, and the
permutation wraps around to sorted ascending order when no greater permutation exists.
*/
#include <iostream>
using namespace std;

void permutations(vector<int> &arr, vector<int> &subArr,
                  vector<vector<int>> &result, int freq[])
{
    if (subArr.size() == arr.size())
    {
        result.push_back(subArr);
        return;
    }
    for (int i = 0; i < arr.size(); i++)
    {
        if (freq[i] == 0)
        {
            subArr.push_back(arr[i]);
            freq[i] = 1;
            permutations(arr, subArr, result, freq);
            freq[i] = 0;
            subArr.pop_back();
        }
    }
}

vector<vector<int>> findPermutations(vector<int> &arr)
{
    vector<vector<int>> result;
    vector<int> subArr;
    int freq[arr.size()];
    for (int i = 0; i < arr.size(); i++)
        freq[i] = 0;
    permutations(arr, subArr, result, freq);
    return result;
}

void display(vector<vector<int>> &arr)
{
    for (auto row : arr)
    {
        for (auto x : row)
        {
            cout << x << ' ';
        }
        cout << endl;
    }
    cout << endl;
}

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

vector<int> nextPermutationHelper(vector<int> &arr)
{
    vector<vector<int>> permutations = findPermutations(arr);
    sort(permutations.begin(), permutations.end());
    int n = permutations.size();
    for (int i = 0; i < n; i++)
    {
        if (permutations[i] == arr && i != n - 1)
        {
            while (permutations[i] == permutations[i + 1] && i < n)
            {
                i++;
            }
            if (i == n - 1)
                return permutations[0];
            return permutations[i + 1];
        }
    }
    return permutations[0];
}

/*
Algorithm Used : Brute Force (Generate All Permutations, Sort, and Linear Search)
Intuition : Generate all permutations, sort them, perform a linear search to locate
the current permutation, and return the next permutation.

Time Complexity : O(N! * N^2 * log N)
Where N is the size of arr (generating N! permutations takes O(N! * N), and sorting N!
vectors of length N takes O(N! * log(N!) * N) = O(N! * N^2 * log N)).

Aux. Space Req. : O(N! * N)
To store all N! permutations of size N.

Note : Modifies the array in-place. Uses a VLA int freq[arr.size()] (non-standard C++,
unsafe if arr is empty). Also, if arr contains duplicates and equals the last distinct
permutation, the while loop checks permutations[i + 1] before i < n, causing
out-of-bounds access.
*/
void nextPermutation1(vector<int> &arr)
{
    arr = nextPermutationHelper(arr);
}

// 2 0 1 5 0
// 2 0 5 1 0
// 2 0 5 0 1

/*
Algorithm Used : Optimal (Find Breakpoint, Swap Next Greater Element, and Reverse
Suffix)
Intuition : Find the longest prefix match by locating the breakpoint from the right
where arr[i] < arr[i + 1]. If none exists, reverse the whole array; otherwise, swap
the breakpoint with the next greater element on the right and reverse the suffix to
get the next permutation.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Modifies the array in-place. Handles empty/single-element arrays, duplicate
values, and descending wrap-around safely.
*/

void nextPermutation2(vector<int> &arr)
{
    int n = arr.size();
    int ind = -1;
    for (int i = n - 2; i >= 0; i--)
    {
        if (arr[i] < arr[i + 1])
        {
            ind = i;
            break;
        }
    }
    if (ind == -1)
    {
        reverse(arr.begin(), arr.end());
        return;
    }
    for (int i = n - 1; i > ind; i--)
    {
        if (arr[i] > arr[ind])
        {
            swap(arr[ind], arr[i]);
            break;
        }
    }
    reverse(arr.begin() + ind + 1, arr.end());
}

int main()
{

    vector<int> arr = {0, 1, 3, 2};
    cout << "Array : ";
    display(arr);

    nextPermutation2(arr);

    cout << "Next Permutation : ";
    display(arr);

    return 0;
}