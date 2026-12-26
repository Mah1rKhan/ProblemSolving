/*
Problem Description : Given a floating-point base X and an integer exponent N,
calculate and return the value of X^N (X raised to the power N).

for ex.
X = 4, N = 7

16384

Note : Supports positive, zero, and negative integer exponents (X^0 returns 1,
including 0^0 = 1). If X == 0 and N < 0, computing 1 / X produces division by zero
(inf).
*/
#include <iostream>
using namespace std;

double power(double base, int exponent)
{
    if (exponent == 0)
    {
        return 1;
    }

    double A = power(base, exponent / 2);

    if (exponent % 2 == 0)
    {
        return A * A;
    }
    else
    {
        return base * A * A;
    }
}


/*
Algorithm Used : Binary Exponentiation (Recursive Divide and Conquer)
Intuition : For negative exponents, invert the base (1 / base) and negate the
exponent. Recursively, X^N can be broken into X^(N/2) * X^(N/2) when N is even, and
X * X^(N/2) * X^(N/2) when N is odd, with base case X^0 = 1.

Time Complexity : O(log |N|)
Where N is the integer exponent.

Aux. Space Req. : O(log |N|)
For the recursion call stack.

Note : Handles negative exponents via base = 1 / base (results in inf if base == 0
and exponent < 0). Returns 1 when exponent == 0. Although calculatePower negates
exponent into a long long, helper power accepts an int parameter, so
exponent == INT_MIN undergoes signed narrowing when passed to power.
*/
double calculatePower(double base, int exponent)
{
    long long N = exponent;
    if (N < 0)
    {
        base = 1 / base;
        N = -N;
    }
    return power(base, N);
}

int main()
{
    double x = 4;
    int n = 7;

    cout << calculatePower(x, n);

    return 0;
}
