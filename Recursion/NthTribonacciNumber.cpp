/*
Problem Description : Given a non-negative integer n, find the n-th number in the
Tribonacci sequence, where T(0) = 0, T(1) = 1, T(2) = 1, and
T(n) = T(n - 1) + T(n - 2) + T(n - 3) for n >= 3.

for ex.
n = 6

6th Tribonacci Number is : 13
(Sequence from 0-indexed positions: 0, 1, 1, 2, 4, 7, 13)

Note : Uses 0-based indexing (T(0) = 0, T(1) = 1, T(2) = 1). Assumes n >= 0 (and note
main calls nthTribonacciNumber3, which requires n >= 2 to avoid out-of-bounds writes
on series[1] and series[2]). Negative n or large n causing 32-bit signed int overflow
is unhandled.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Space-Optimized Iterative Dynamic Programming (Rolling Variables)
Intuition : Handle the base cases for n = 0, 1, and 2 directly. Then maintain only the
last three Tribonacci numbers in rolling variables a, b, and c, and iterate from 3 to
n computing d = a + b + c and shifting the window forward each step.

Time Complexity : O(N)
Where N is the input n

Aux. Space Req. : O(1)
Uses only constant integer variables

Note : Assumes n >= 0; for n < 0, the loop does not run and uninitialized variable d
is returned (undefined behavior). May overflow 32-bit signed int for large n.
*/
int nthTribonacciNumber1(int n)
{
    if (n == 0)
    {
        return 0;
    }
    if (n == 1 || n == 2)
    {
        return 1;
    }
    int a = 0, b = 1, c = 1, d;

    for (int i = 3; i <= n; i++)
    {
        d = (a + b + c);
        a = b;
        b = c;
        c = d;
    }
    return d;
}

/*
Algorithm Used : Naive Recursion (3-Way Recursive Tree)
Intuition : Directly apply the Tribonacci recurrence relation. Return 0 for n = 0 and 1
for n = 1 or 2, and otherwise return the sum of recursive calls for n - 1, n - 2, and
n - 3.

Time Complexity : O(3^N)
Where N is the input n (each call branches into three recursive calls without
memoization)

Aux. Space Req. : O(N)
For the recursion call stack (maximum depth is N)

Note : Assumes n >= 0 (negative n causes infinite recursion and stack overflow).
Recomputes overlapping subproblems and may overflow 32-bit signed int for large n.
*/
int nthTribonacciNumber2(int n)
{
    if (n == 0)
    {
        return 0;
    }
    if (n == 1 || n == 2)
    {
        return 1;
    }

    return nthTribonacciNumber2(n - 1) + nthTribonacciNumber2(n - 2) + nthTribonacciNumber2(n - 3);
}

/*
Algorithm Used : Bottom-Up Dynamic Programming (Tabulation)
Intuition : Create a DP table series of size n + 1 and initialize series[0] = 0,
series[1] = 1, and series[2] = 1. Then fill each entry from i = 3 to n as the sum of
the previous three entries and return series[n].

Time Complexity : O(N)
Where N is the input n

Aux. Space Req. : O(N)
For the DP array series of size N + 1

Note : Assumes n >= 2; for n = 0 or n = 1, series has size n + 1 < 3 and initializing
series[1] and series[2] writes out of bounds (negative n also causes invalid size or
out-of-bounds access). May overflow 32-bit signed int for large n.
*/
int nthTribonacciNumber3(int n)
{
    vector<int> series(n + 1, 0);

    series[0] = 0, series[1] = series[2] = 1;

    for (int i = 3; i <= n; i++)
    {
        series[i] = series[i - 1] + series[i - 2] + series[i - 3];
    }
    return series[n];
}

int main()
{
    int n;

    cout << "Enter n : ";
    cin >> n;

    cout << n << "th Tribonacci Number is : " << nthTribonacciNumber3(n);

    return 0;
}