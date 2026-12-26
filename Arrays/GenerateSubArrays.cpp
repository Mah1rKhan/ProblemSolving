/*
Problem Description : Given an array of integers, generate prefix and suffix
subarrays by splitting the array at each index.

for ex.
arr = [1, 2, 3]

Generated subarrays :
[]
[1, 2, 3]
[1]
[2, 3]
[1, 2]
[3]

Note : For each index i (0 <= i < N), this implementation pushes only the prefix
arr[0..i-1] (which is empty [] at i = 0) and the suffix arr[i..N-1], producing
2 * N subarrays rather than all N * (N + 1) / 2 contiguous subarrays. Returns an
empty list if the input array is empty.
*/
#include <iostream>
#include <vector>
using namespace std;

void display(vector<int> &arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &v)
{
    for(auto row : v)
    {
        for(auto x : row)
        {
            cout << x << ' ';
        }
        cout << endl;
    }
}

/*
Algorithm Used : Nested Loops (Prefix-Suffix Splitting at Each Index)
Intuition : Iterate through each index i of the array, build the prefix subarray
from index 0 to i - 1 and the suffix subarray from index i to N - 1 using inner
loops, and append both to the result.

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(N^2)
To store all generated subarrays in the output (O(N) temporary space per iteration).

Note : Only generates prefix and suffix pairs for each split index i (including an
empty prefix at i = 0), not all contiguous subarrays.
*/
vector<vector<int>> getSubarrays(vector<int> &arr)
{
    vector<vector<int>> result;
    for(int i=0; i<arr.size(); i++)
    {
        vector<int> subArr;
        int count = 0;
        for(int j=0; j<i; j++)
        {
            subArr.push_back(arr[j]);

        }
        result.push_back(subArr);
        vector<int> subArr2;
        for(int k=i; k<arr.size(); k++)
        {
            subArr2.push_back(arr[k]);

        }
        result.push_back(subArr2);

    }


    return result;
}

int main()
{

    vector<int> arr = {1,2,3,4,5};

    display(arr);

    vector<vector<int>> result = getSubarrays(arr);
    display(result);


    return 0;
}