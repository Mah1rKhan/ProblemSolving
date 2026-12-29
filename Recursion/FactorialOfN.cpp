/*
Problem Description : Given a positive integer N, compute and return its factorial
(N! = N * (N - 1) * ... * 1).

for ex.
N = 5

120

Note : Assumes N >= 0
*/

#include <iostream>
using namespace std;

/*
Algorithm Used : Simple Recursion
Intuition : Express factorial recursively as n * factorial(n - 1), reducing n by 1 on
each call until reaching the base case n == 1 which returns 1.

Time Complexity : O(N)

Aux. Space Req. : O(N)
For the recursion stack.

Note : Base case only checks n == 1, so calling factorial(n) with n <= 0 results in
infinite recursion and stack overflow. Return type int overflows for N >= 13.
*/
int factorial(int n)
{
    if (n == 1 || n == 0)
    {
        return 1;
    }
    return n * factorial(n - 1);
}

int main()
{
    int N = 7;

    cout << factorial(N);

    return 0;
}
