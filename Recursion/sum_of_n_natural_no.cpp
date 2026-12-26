/*
Problem Description : Given a positive integer N, find the sum of the first N natural
numbers (1 + 2 + ... + N) using both parameterized and functional recursion.

for ex.
N = 5

15

Note : Assumes N >= 1 (sum1 handles N <= 0 by printing the initial accumulator s = 0,
while sum2 only checks n == 1 and causes infinite recursion for N <= 0). Uses 32-bit
int, so values N >= 65536 overflow.
*/
#include <iostream>
using namespace std;


/*
Algorithm Used : Parameterized Recursion (Accumulator Parameter)
Intuition : Pass the running total in parameter s. At each step, add n to s and
recurse with n - 1 until n < 1, then print the accumulated sum s and return 0.

Time Complexity : O(N)
Where N is the input integer n (for n >= 1; O(1) when n <= 0).

Aux. Space Req. : O(N)
For the recursion call stack (n + 1 frames for n >= 1).

Note : Expects initial s = 0. Prints the sum to stdout inside the base case (n < 1)
and always returns 0. Uses 32-bit int, which overflows for n >= 65536, and very large N
risks stack overflow.
*/
int sum1(int n , int s)
{
    if(n < 1)
    {
        cout << s << endl;
        return 0;
    }
    return sum1(n-1,s+n);
}

/*
Algorithm Used : Functional Recursion
Intuition : Break the problem down so the function returns the sum directly: return 1
for the base case n == 1, and otherwise return n + sum2(n - 1).

Time Complexity : O(N)
Where N is the input integer n.

Aux. Space Req. : O(N)
For the recursion call stack (n frames).

Note : Base case only checks n == 1, so passing n <= 0 causes infinite recursion and
stack overflow. Return type int overflows for n >= 65536, and very large N risks stack
overflow.
*/
int sum2(int n)
{
    if(n == 1) return 1;
    return n+sum2(n-1);
}

int main()
{
    int n = 5;
    sum1(n,0);

    cout << sum2(n) << endl;


    return 0;
}