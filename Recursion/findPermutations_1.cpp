/*
Problem Description : Given an array of integers, find and return all possible
permutations of its elements.

for ex.
arr = [1, 2, 3]

1 : 1 2 3
2 : 1 3 2
3 : 2 1 3
4 : 2 3 1
5 : 3 1 2
6 : 3 2 1

Note : Does not deduplicate duplicate input values, so duplicate elements in arr
produce duplicate permutations. If arr is empty, returns [[]] (though the helper uses a
C++ VLA extension int freq[arr.size()], which is zero-sized for empty input). Leaves
input arr unmodified.
*/
#include <iostream>
#include <vector>
using namespace std;

void permutation(vector<int> &arr, vector <int> &subArr,
vector<vector<int>> &result, int freq[])
{
    if(subArr.size()==arr.size())
    {
        result.push_back(subArr);
        return;
    }
    for(int i=0; i<arr.size(); i++)
    {
        if(freq[i] == 0)
        {
            subArr.push_back(arr[i]);
            freq[i] = 1;
            permutation(arr,subArr,result,freq);
            freq[i] = 0;
            subArr.pop_back();
        }
    }
}

/*
Algorithm Used : Recursion and Backtracking (Frequency / Visited Array)
Intuition : Maintain a freq array to track which indices are already used in the
current permutation. At each recursive step, loop through arr, pick any unused element
(freq[i] == 0), mark it as 1, push it to subArr, recurse, and then backtrack by
resetting freq[i] = 0 and popping from subArr. When subArr reaches arr.size(), add it
to result.

Time Complexity : O(N * N!)
Where N = arr.size() (there are N! permutations, each taking O(N) to copy into result,
and O(N * N!) total loop checks across the recursion tree).

Aux. Space Req. : O(N)
For the recursion stack, subArr, and freq array (plus O(N * N!) for the returned
result).

Note : Uses a variable-length array int freq[arr.size()] (non-standard C++ extension;
zero-sized if arr is empty). Produces duplicate permutations if arr contains duplicate
elements.
*/
vector<vector<int>> findPermutation(vector<int> &arr)
{
    vector<vector<int>> result;
    vector<int> subArr;
    int freq[arr.size()];
    for(int i=0; i<arr.size(); i++) freq[i] = 0;
    permutation(arr,subArr,result,freq);
    return result;

}

int main()
{
    vector<int> arr = {1,2,3};
    vector<vector<int>> result;

    result = findPermutation(arr);
    int count = 1;
    for(int i=0; i<result.size(); i++)
    {
        cout << count << " : ";  
        for(int j=0; j<result[i].size(); j++)
        {
             
            cout << result[i][j] << ' ';
           
        }
         count++;
        cout << endl;
    }


    return 0;
}