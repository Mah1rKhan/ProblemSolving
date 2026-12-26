/*
Problem Description : Given an array of integers, find and return all possible
permutations of its elements by swapping elements in-place.

for ex.
arr = [1, 2, 3]

1 : 1 2 3
2 : 1 3 2
3 : 2 1 3
4 : 2 3 1
5 : 3 2 1
6 : 3 1 2

Note : Does not deduplicate duplicate input values, so duplicate elements in arr
produce duplicate permutations. Temporarily swaps elements of arr in-place during
recursion and restores the original array before returning. Permutations are generated
in swap order rather than lexicographical order. Returns [[]] if arr is empty.
*/
#include <iostream>
#include <vector>
using namespace std;

void permutation(int ind, vector<int> &arr, vector<vector<int>> &result)
{
    if(ind == arr.size())
    {
        result.push_back(arr);
        return;
    }

    for(int i=ind; i<arr.size(); i++)
    {
        swap(arr[ind],arr[i]);
        permutation(ind+1, arr, result);
        swap(arr[i],arr[ind]);
    }

}

/*
Algorithm Used : Recursion and Backtracking (In-Place Swapping)
Intuition : Fix one position ind at a time by looping i from ind to arr.size() - 1
and swapping arr[ind] with arr[i]. Recurse to ind + 1 to arrange the remaining
elements, and swap back afterwards to restore arr before trying the next index. When
ind == arr.size(), add arr to result.

Time Complexity : O(N * N!)
Where N = arr.size() (there are N! permutations, each taking O(N) to copy arr into
result).

Aux. Space Req. : O(N)
For the recursion stack (plus O(N * N!) for the returned result).

Note : Swaps elements in arr temporarily during recursion and swaps them back to
restore the original order. Generates duplicate permutations when arr has duplicate
elements, and output order is swap order rather than lexicographical order.
*/
vector<vector<int>> findPermutation(vector<int>&arr)
{
    vector<vector<int>> result;
   
    permutation(0,arr,result);
    return result;


}

int main()
{
    vector <int> arr = {1,2,3};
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