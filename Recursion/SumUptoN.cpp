/*
Problem Description : Given a non-negative integer N, compute and return the sum of
all integers from 1 to N (0 + 1 + 2 + ... + N) using recursion.

for ex.
N = 10

55

Note : Assumes N >= 0. Passing N < 0 causes infinite recursion because the base case
only checks n == 0. Uses 32-bit int, so values N >= 65536 overflow.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Simple Recursion
Intuition : Use recursion to return n + sumUptoN(n - 1), reducing n by 1 on each
call until the base case n == 0 returns 0.

Time Complexity : O(N)
Where N is the input integer n.

Aux. Space Req. : O(N)
For the recursion call stack (N + 1 frames).

Note : Base case only checks n == 0, so passing n < 0 causes infinite recursion and
stack overflow. Return type int overflows for n >= 65536, and very large N risks
stack overflow.
*/
int sumUptoN(int n)
{
    if (n == 0)
    {
        return 0;
    }
    return n + sumUptoN(n - 1);
}

int main()
{
    int N = 10;

    cout << sumUptoN(N);

    return 0;
}