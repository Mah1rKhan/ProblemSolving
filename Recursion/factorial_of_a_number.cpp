/*
Problem Description : Given a non-negative integer N, compute its factorial
(N! = N * (N - 1) * ... * 1, with 0! = 1) using both parameterized and functional
recursion.

for ex.
N = 5

120

Note : Assumes N >= 0; passing N < 0 causes infinite recursion because the base case
only checks n == 1 || n == 0. Uses 32-bit int, so values N >= 13 overflow. fact1 prints
the factorial to stdout inside its base case in addition to returning it, and expects
initial p = 1.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Parameterized Recursion (Accumulator Parameter)
Intuition : Pass an accumulator parameter p initialized to 1 and multiply it by n at
each recursive call while reducing n to n - 1, until reaching the base case n == 1 or
n == 0 where p holds the factorial and is printed and returned.

Time Complexity : O(N)

Aux. Space Req. : O(N)
For the recursion stack.

Note : Expects n >= 0 and initial p = 1; negative n triggers infinite recursion. Prints
the result directly inside the base case and uses 32-bit int, which overflows for
N >= 13.
*/
int fact1(int n, int p)
{
    if(n == 1 || n == 0) 
    {
        cout << p << endl;
        return p;
    }
    
    return fact1((n-1) , (p*n));
}

/*
Algorithm Used : Simple Recursion (Functional)
Intuition : Express factorial recursively as n * fact2(n - 1), reducing n by 1 on
each call until reaching the base case n == 1 or n == 0 which returns 1.

Time Complexity : O(N)

Aux. Space Req. : O(N)
For the recursion stack.

Note : Assumes n >= 0; negative n triggers infinite recursion and stack overflow.
Return type int overflows for N >= 13.
*/
int fact2(int n)
{
    if(n == 1 || n == 0) return 1;
    return n*fact2(n-1);
}

int main()
{
    int n = 10;

    fact1(n,1);

    cout << fact2(n) << endl;


    return 0;
}