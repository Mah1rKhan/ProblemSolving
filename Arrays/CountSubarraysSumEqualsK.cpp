/*
Problem Description : Given an integer array and an integer k, find the total number
of contiguous subarrays whose elements sum to k.

for ex.
arr = [1, 2, 3, -1, 1], k = 3

Count : 3 (subarrays are [1, 2], [3], [3, -1, 1])

Note : The array may contain positive, negative, and zero values. Empty subarrays are
not counted, so an empty input array always returns 0 (even when k = 0).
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
Algorithm Used : Brute Force (Three Nested Loops)
Intuition : Generate all subarrays and find the sum of each subarray, incrementing
count whenever the sum equals k.

Time Complexity : O(N^3)
Intended complexity, where N is the size of arr (see Note).

Aux. Space Req. : O(1)

Note : Bug in the innermost loop condition: it checks k <= j instead of x <= j,
causing an infinite loop / out-of-bounds access whenever k <= j and leaving sum at 0
when k > j.
*/
int countSubarraySumK1(vector<int> &arr, int k)
{
    int n = arr.size();
    int count = 0;
    for(int i=0; i<n; i++)
    {
        
        for(int j=i; j<n; j++)
        {
            // vector<int> subArr;
            int sum = 0;
            for(int x=i; k<=j; x++)
            {
                sum += arr[x];
                // subArr.push_back(arr[x]);
            }
            if(sum == k)
            {
                // display(subArr);
                count++;
            }
        }
    }
    return count;
}

/*
Algorithm Used : Brute Force / Running Subarray Sum (Nested Loops)
Intuition : For each starting index, keep adding every element of the subarray to a
running sum and check if it equals k.

Time Complexity : O(N^2)
Where N is the size of arr.

Aux. Space Req. : O(1)

Note : Uses int for sum, which may overflow if subarray sums exceed INT_MAX or fall
below INT_MIN.
*/

int countSubarraySumK2(vector<int> &arr, int k)
{
    int n = arr.size();
    int count = 0;
    for(int i=0; i<n; i++)
    {
        int sum = 0;
        // vector<int> subArr;
        for(int j=i; j<n; j++)
        {
            
            sum += arr[j];
            // subArr.push_back(arr[j]);
            if(sum == k)
            {
                // display(subArr);
                count++;
            }
        }
    }
    return count;
}

/*
Algorithm Used : Prefix Sum with Hash Map (unordered_map)
Intuition : Keep adding every prefix sum and its frequency to the map; if
other = prefixSum - k exists in the map, increase count by the frequency of other.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of arr.

Aux. Space Req. : O(N)
For storing prefix sum frequencies in the unordered_map.

Note : Uses int for prefixSum, which may overflow for large values. Works with negative
numbers and zeros because m[0] = 1 handles subarrays starting at index 0.
*/

int countSubarraySumK3(vector<int> &arr, int k)
{
    int n = arr.size();
    unordered_map<int,int> m;
    m[0] = 1;
    int count = 0, prefixSum = 0;

    for(int i=0; i<n; i++)
    {
        prefixSum += arr[i];
        int other = prefixSum - k;
        count += m[other];
        m[prefixSum] += 1;
    }

    return count;
}

int main()
{
    vector<int> arr = {1,2,3,-3,1,1,1,4,2,-3};
    int k = 3;

    cout << countSubarraySumK3(arr, k);
    cout << endl << endl;


    return 0;
}