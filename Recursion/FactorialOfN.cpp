/*
Problem Description : Given a positive integer N, compute and return its factorial (N! = N * (N - 1) * ... * 1).

for ex.
N = 5

120

Note : Assumes N >= 1. Passing N <= 0 (including N = 0, where 0! = 1 mathematically) causes infinite recursion because the base case only checks n == 1. Uses 32-bit int, so values N >= 13 overflow.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Simple Recursion
Time Complexity : O(N)
Aux. Space Req. : O(N) for the recursion stack
Note : Base case only checks n == 1, so calling factorial(n) with n <= 0 results in infinite recursion and stack overflow. Return type int overflows for N >= 13.
*/
int factorial(int n)
{
    if (n == 1)
    {
        return 1;
    }
    return n * factorial(n - 1);
}

int main()
{
    int N = 5;

    cout << factorial(N);

    return 0;
}