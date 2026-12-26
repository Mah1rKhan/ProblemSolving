/*
Problem Description : Given two integers M and N, find their Greatest Common Divisor
(GCD), also known as the Highest Common Factor (HCF) — the largest positive integer
that divides both M and N without leaving a remainder.

for ex.
M = 12, N = 18

GCD : 6

Note : Correctly handles M = 0 or N = 0 (returns the non-zero number, or 0 if both are
0). If either input is negative, C++ modulo (%) preserves the sign of the dividend, so
the returned result may be negative.
*/

#include <iostream>
using namespace std;

/*
Algorithm Used : Euclidean Algorithm (Iterative)
Intuition : Use the Euclidean algorithm to find GCD: repeatedly reduce the pair using
GCD(m, n) = GCD(n, m % n) (the modulo form of GCD(a, b) = GCD(a - b, b) where a >= b)
until one of the numbers (n) becomes zero; the other number (m) is the GCD.

Time Complexity : O(log(min(M, N)))
For positive M and N (O(1) if either input is 0).

Aux. Space Req. : O(1)

Note : Handles m = 0 or n = 0 (returns the other value, or 0 if both are 0). For
negative inputs, C++ % preserves the sign of the dividend, so the returned value may be
negative.
*/
int gcd(int m, int n)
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
    int m = 6765, n = 10947;

    cout << "The GCD of " << m << " and " << n << " : " << gcd(m, n);

    return 0;
}