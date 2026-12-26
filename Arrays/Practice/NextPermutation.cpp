/*
Problem Description : Given an integer array, rearrange its elements in-place into
the next lexicographically greater permutation. If the array is already in its
largest (descending) permutation, rearrange it into the smallest (ascending)
permutation.

for ex.
arr = {1, 4, 3}

output :
3 1 4

Note : Modifies the array in-place. Duplicate elements are allowed, and the
permutation wraps around to sorted ascending order when no greater permutation
exists.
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
    int count = 1;
    for (auto v : arr)
    {
        cout << count << " : ";
        display(v);
        count++;
    }
}

void generateAllPermutations(vector<int> &arr, vector<int> &currPermutation,
                             vector<vector<int>> &allPermutations, vector<int> &freq)
{
    if (currPermutation.size() == arr.size())
    {
        allPermutations.push_back(currPermutation);
        return;
    }

    for (int i = 0; i < arr.size(); i++)
    {
        if (freq[i] == 0)
        {
            currPermutation.push_back(arr[i]);
            freq[i] = 1;

            generateAllPermutations(arr, currPermutation, allPermutations, freq);

            freq[i] = 0;
            currPermutation.pop_back();
        }
    }
}

vector<int> nextPermutationHelper(vector<int> &arr)
{
    int n = arr.size();
    vector<int> copyArr = arr;
    sort(copyArr.begin(), copyArr.end());
    vector<int> freq(n, 0);
    vector<int> currPermutation;
    vector<vector<int>> allPermutations;
    generateAllPermutations(copyArr, currPermutation, allPermutations, freq);

    // S = total no. of permutations
    int s = allPermutations.size();

    // sort(allPermutations.begin(), allPermutations.end());

    display(allPermutations);

    for (int i = 0; i < s; i++)
    {
        if (allPermutations[i] == arr && i != s - 1)
        {
            while (allPermutations[i] == allPermutations[i + 1] && i < s)
            {
                i++;
            }
            if (i == s - 1)
            {
                break;
            }
            return allPermutations[i + 1];
        }
    }
    return allPermutations[0];
}

/*
Algorithm Used : Brute Force (Sort Input, Generate All Permutations in
Lexicographical Order, and Linear Search)
Intuition : Make a sorted copy of the array and recursively generate all permutations
in lexicographical order using a frequency array. Then linearly search for the input
array, skip any consecutive duplicates, and pick the next permutation (or wrap around
to the first one if it is already the largest).

Time Complexity : O(N! * N)
Where N is the size of arr.

Aux. Space Req. : O(N! * N)
To store all N! permutations of size N, plus O(N) recursion/helper space.

Note : Modifies the array in-place and prints all generated permutations to stdout.
If arr contains duplicates and equals the last distinct permutation, the while loop
checks allPermutations[i + 1] before i < s, causing out-of-bounds access.
*/
void nextPermutation1(vector<int> &arr)
{
    arr = nextPermutationHelper(arr);
}

/*
Algorithm Used : Optimal (Find Breakpoint, Swap Next Greater Element, and Reverse
Suffix)
Intuition : Scan from right to left to find the first breakpoint index where
arr[i] < arr[i + 1]. If none exists, reverse the whole array to get the smallest
permutation. Otherwise, swap arr[ind] with the rightmost element greater than it and
reverse the suffix after ind to make it minimal.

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

    for (int i = n - 1; i >= ind; i--)
    {
        if (arr[i] > arr[ind])
        {
            swap(arr[i], arr[ind]);
            break;
        }
    }

    reverse(arr.begin() + ind + 1, arr.end());
}

int main()
{
    vector<int> arr1 = {1, 4, 3};

    cout << "Array : ";
    display(arr1);

    nextPermutation1(arr1);

    cout << "Next Permutation : ";
    display(arr1);

    vector<int> arr2 = {1, 4, 3};
    nextPermutation2(arr2);

    cout << "Next Permutation : ";
    display(arr2);

    return 0;
}