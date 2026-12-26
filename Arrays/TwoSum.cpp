/*
Problem Description : Given an array of integers and a target sum k, return the
0-based indices of two distinct elements in the array that add up to k.

for ex.
arr = [2, 6, 5, 8, 11, 12], k = 14

output = [1, 3] (since arr[1] + arr[3] = 6 + 8 = 14)

Note : Uses 0-based indexing. Returns {-1, -1} if no valid pair exists or if the array
has fewer than 2 elements. An element cannot be used twice, negative numbers and
duplicates are supported, and if multiple valid pairs exist, twoSum1 and twoSum2 may
return different valid pairs.
*/
#include <iostream>
#include <unordered_map>
using namespace std;

void display(vector<int> &arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}


/*
Algorithm Used : Brute Force (Nested Loops)
Intuition : Check every pair of distinct indices (i, j) with j > i using nested loops
and return the first pair whose elements sum to k.

Time Complexity : O(N^2)
Where N is the size of arr.

Aux. Space Req. : O(1)

Note : Returns the lexicographically first pair of 0-based indices (i, j) with i < j,
or {-1, -1} if no pair exists. Sum arr[i] + arr[j] may overflow 32-bit int for large
values.
*/
vector<int> twoSum1(vector<int> &arr, int k)
{
    for(int i=0; i<arr.size(); i++)
    {
        for(int j=i+1; j<arr.size(); j++)
        {
            if(arr[i] + arr[j] == k)
            {
                return {i,j};
            }
        }
    }
    return {-1,-1};
}

/*
Algorithm Used : Hash Map (One-Pass Complement Lookup)
Intuition : Traverse the array and store each seen element's index in a hash map; at
each element, check if its complement (k - arr[i]) has already been seen.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of arr.

Aux. Space Req. : O(N)

Note : Returns the pair of 0-based indices whose second index appears earliest, or
{-1, -1} if no pair exists. Subtraction k - arr[i] may overflow 32-bit int for large
values.
*/
vector<int> twoSum2(vector<int> &arr, int k)
{
    unordered_map<int, int> found;
    for(int i=0; i<arr.size(); i++)
    {
        int rem = k - arr[i];
        if(found.find(rem) != found.end())
        {
            return {found[rem],i};
        }
        else
        {
            found.insert({arr[i], i});
        }
    }
    return {-1, -1};
}
int main()
{

    vector<int> arr = {2,6,5,8,11,12};
    int k = 14;
    display(arr);

    vector<int> result = twoSum2(arr, k);
    display(result);

    return 0;
}