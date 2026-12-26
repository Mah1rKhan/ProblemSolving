/*
Problem Description : Given a non-negative integer n, find the n-th number in the
Fibonacci sequence, where F(0) = 0, F(1) = 1, and F(n) = F(n - 1) + F(n - 2) for
n >= 2.

for ex.
n = 6

6th Fibonacci number is : 8
(Sequence from 0-indexed positions: 0, 1, 1, 2, 3, 5, 8)

Note : Uses 0-based indexing (F(0) = 0, F(1) = 1). Assumes n >= 0; negative values of
n cause infinite recursion and stack overflow. Large values of n cause exponential
runtime and 32-bit signed int overflow.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Naive Recursion (Binary Recursive Tree)
Intuition : Directly apply the Fibonacci recurrence relation. Return n for the base
cases n = 0 and n = 1, and otherwise return the sum of recursive calls for n - 1 and
n - 2.

Time Complexity : O(2^N)
Where N is the input n (tighter bound is O(phi^N) where phi = (1 + sqrt(5)) / 2, as
each call branches into two recursive calls without memoization)

Aux. Space Req. : O(N)
For the recursion call stack (maximum depth is N)

Note : Assumes n >= 0 (negative n leads to infinite recursion). Recomputes overlapping
subproblems and may overflow 32-bit signed int for large n.
*/
int fibonacciNumber(int n)
{
    if (n == 0 || n == 1)
    {
        return n;
    }
    return fibonacciNumber(n - 1) + fibonacciNumber(n - 2);
}

int main()
{
    int n;
    cout << "Enter N : ";
    cin >> n;

    cout << n << "th Fibonacci number is : " << fibonacciNumber(n);

    return 0;
}