/*
Problem Description : Given an integer n and an array of size n - 1 containing
distinct integers from 1 to n with one number missing, find the missing number.

for ex.
arr = {5, 2, 3, 1, 6, 7}, n = 7

output :
4

Note : Values are 1-based in the range [1, n] (not 0 to n), and the array is expected
to have size n - 1 with no duplicates.
*/
#include <iostream>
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
Intuition : For each number i from 1 to n, linearly search the array to check if i
is present. Return the first number that is not found in the array.

Time Complexity : O(N^2)
Where N is n (more precisely O(N * M) where M is arr.size()).

Aux. Space Req. : O(1)

Note : Returns -1 if no number in [1, n] is missing or if n <= 0.
*/
int missingNumber1(vector<int> &arr, int n)
{
    for(int i=1; i<=n; i++)
    {
        int j;
        for(j=0; j<arr.size(); j++)
        {
            if(arr[j] == i)
            {
                break;
            }
        }
        if(j == arr.size())
        {
            return i;
        }
    }
    return -1;
}

/*
Algorithm Used : Hashing (Frequency Array)
Intuition : Mark each element present in the array inside a frequency array, then scan
the frequency array to find and return the unmarked number.

Time Complexity : O(N)
Where N is n (assuming arr.size() <= n).

Aux. Space Req. : O(N)

Note : Bug in current implementation: allocates found of size n (indices 0..n-1)
instead of n + 1, causing out-of-bounds access at found[arr[i]] when arr contains n
and at found[i + 1] when i == n - 1.
*/
int missingNumber2(vector<int> &arr, int n)
{
    vector<int> found(n, 0);
    for(int i=0; i<arr.size(); i++)
    {
        found[arr[i]] = 1;
    }
    for(int i=0; i<found.size(); i++)
    {
        if(found[i+1] == 0)
        {
            return i+1;
        }
    }
    return -1;
}

/*
Algorithm Used : Math (Sum of First N Natural Numbers)
Intuition : Compute the expected sum of the first n natural numbers using n*(n+1)/2
and subtract every element of the array from it; the remaining value is the missing
number.

Time Complexity : O(M)
Where M is arr.size() (O(N) when M = n - 1).

Aux. Space Req. : O(1)

Note : Assumes arr contains n - 1 distinct values in [1, n]. Uses 32-bit int for
n * (n + 1) / 2, which can overflow for large n.
*/
int missingNumber3(vector<int> &arr, int n)
{
    int sum = n*(n+1)/2;
    for(int i=0; i<arr.size(); i++)
    {
        sum -= arr[i];
    }
    return sum;
}

/*
Algorithm Used : Bit Manipulation (XOR)
Intuition : Compute the XOR of all array elements and the XOR of all numbers from 1 to
n. Since x ^ x = 0, XORing the two results cancels out every present number and leaves
only the missing number.

Time Complexity : O(N)
Where N is n.

Aux. Space Req. : O(1)

Note : Assumes arr has size at least n - 1 (loops i from 0 to n - 2 accessing arr[i]);
causes out-of-bounds access if arr.size() < n - 1.
*/
int missingNumber4(vector<int> &arr, int n)
{
    int xor1 = 0, xor2 = 0;
    for(int i=0; i<n-1; i++)
    {
       xor1 = xor1^arr[i];
       xor2 = xor2^(i+1);
    }
    xor2 = xor2^n;

    return xor2^xor1;
    
}

int main()
{
    
    vector<int> arr = {5,2,3,1,6,7};

    int n = 7;

    display(arr);

    
    cout << missingNumber4(arr, n) << endl;


    return 0;
}