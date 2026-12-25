/*
Problem Description : Given two positive integers M and N, find their Greatest Common Divisor (GCD), also known as the Highest Common Factor (HCF) — the largest positive integer that divides both M and N without leaving a remainder.

for ex.
M = 12, N = 18

GCD : 6

Note : Assumes M and N are positive integers (> 0). Zero and negative inputs behave differently across the implementations.
*/

#include <iostream>
using namespace std;

/*
Algorithm Used : Brute Force (Descending Linear Search)
Time Complexity : O(min(M, N))
Aux. Space Req. : O(1)
Note : Assumes both m and n are positive integers (> 0). If either input is <= 0, the loop does not execute and the function returns 1 (incorrect when one input is 0 and the other is > 1, or when inputs are negative).
*/
int gcd1(int m, int n)
{
    for (int i = min(m, n); i >= 1; i--)
    {
        if (m % i == 0 && n % i == 0)
        {
            return i;
        }
    }
    return 1;
}

/*
Algorithm Used : Euclidean Algorithm (Iterative)
Time Complexity : O(log(min(M, N)))
Aux. Space Req. : O(1)
Note : Correctly handles m = 0 or n = 0 (returns the non-zero value, or 0 if both are 0). If inputs are negative, C++ modulo preserves the sign of the dividend, so the result may be negative.
*/
int gcd2(int m, int n)
{
    while (n != 0)
    {
        int r = m % n;
        m = n;
        n = r;
    }
    return m;
}

int main()
{
    int m = 28;
    int n = 161;

    int gcd = gcd2(m, n);

    cout << "GCD of " << m << " and " << n << " is : " << gcd;

    return 0;
}