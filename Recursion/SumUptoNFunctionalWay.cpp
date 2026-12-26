/*
Problem Description : Given a positive integer N, compute and return the sum of all
integers from 1 to N (1 + 2 + ... + N) using functional recursion.

for ex.
N = 5

15

Note : Assumes N >= 1. Passing N <= 0 (including N = 0) causes infinite recursion
because the base case only checks n == 1. Uses 32-bit int, so values N >= 65536
overflow.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Functional Recursion
Intuition : Use functional recursion where the function returns the answer directly:
return n + sumUptoN(n - 1) on each step until the base case n == 1 returns 1.

Time Complexity : O(N)
Where N is the input integer n.

Aux. Space Req. : O(N)
For the recursion call stack (N frames).

Note : Base case only checks n == 1, so passing n <= 0 causes infinite recursion and
stack overflow. Return type int overflows for n >= 65536, and very large N risks
stack overflow.
*/
int sumUptoN(int n)
{
    if (n == 1)
    {
        return 1;
    }
    return n + sumUptoN(n - 1);
}

int main()
{
    int n;
    cout << "Enter N : ";
    cin >> n;

    int sum = sumUptoN(n);

    cout << "Sum is : " << sum;

    return 0;
}