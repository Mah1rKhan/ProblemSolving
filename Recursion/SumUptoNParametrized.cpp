/*
Problem Description : Given an integer N, compute and print the sum of the first N
natural numbers (1 + 2 + ... + N) using parameterized recursion.

for ex.
N = 5

Sum is : 15

Note : Uses parameterized recursion where the accumulated sum is carried down the
call stack and printed directly in the base case (returns void). Expects sum to start
at 0 (i.e. sumUptoN(n, 0)). If N <= 0, the base case i < 1 triggers immediately and
prints Sum is : 0. Uses 32-bit int, so large values of N (e.g. N >= 65536) overflow.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Parameterized Recursion (Accumulator Parameter)
Intuition : Pass the running sum as a parameter down the recursive calls: at each step
add i to sum and recurse with (i - 1, sum + i), then print sum when i < 1.

Time Complexity : O(N)
For N >= 1 (O(1) if N < 1), where N is the initial value of i.

Aux. Space Req. : O(N)
For the recursion stack (O(1) if N < 1).

Note : Expects initial call sumUptoN(n, 0). When i < 1, immediately prints sum without
further recursion. Uses 32-bit int, so large N values risk integer overflow.
*/
void sumUptoN(int i, int sum)
{
    if (i < 1)
    {
        cout << "Sum is : " << sum;
        return;
    }

    return sumUptoN(i - 1, sum + i);
}

int main()
{
    int n;
    cout << "Enter N : ";
    cin >> n;

    sumUptoN(n, 0);

    return 0;
}