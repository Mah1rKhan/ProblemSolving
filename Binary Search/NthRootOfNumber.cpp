/*
Problem Description : Given two integers n and m, find and return the integer nth root
of m (an integer x such that x^n = m). Return -1 if the nth root of m is not an
integer.

for ex.
n = 5, m = 32

2

Note : Assumes n >= 1 and m >= 0. Returns -1 when m does not have an exact integer nth
root.
*/

#include <iostream>
using namespace std;

long long power(int x, int exp)
{
    if (exp == 0)
        return 1;

    long long A = power(x, exp / 2);

    if (exp % 2 != 0)
    {
        return x * A * A;
    }

    else
    {
        return A * A;
    }
}

/*
Algorithm Used : Binary Search with Recursive Binary Exponentiation
Intuition : Use the recursive `power` function to find `mid^n` and check if it equals
`m`. Use binary search over `[0, m / 2]` (after handling `n == 1` or `m == 1`) to
eliminate the lower or higher parts until the root is found or return -1.

Time Complexity : O(log m * log n)
O(1) when n == 1 or m == 1.

Aux. Space Req. : O(log n)
For the recursion call stack of power.

Note : Assumes n >= 1 and m >= 0. Storing `power(mid, n)` in an `int` and computing
`x * A * A` in `long long` without bounding against m can overflow for larger n or m,
leading to wrong comparisons. `(low + high) / 2` may also overflow for very large m.
*/
long long nthRoot(int n, int m)
{
    if (n == 1)
        return m;

    else if (m == 1)
        return m;
    int low = 0, high = m / 2;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        int value = power(mid, n);

        if (value == m)
        {
            return mid;
        }

        else if (value < m)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return -1;
}

int main()
{
    int n = 5;
    int m = 32;

    cout << nthRoot(n, m) << endl;

    cout << power(10,20) << endl;

    return 0;
}