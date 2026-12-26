/*
Problem Description : Given a non-negative integer n, compute the n-th Fibonacci
number (0-indexed: F(0) = 0, F(1) = 1, and F(i) = F(i - 1) + F(i - 2) for i >= 2) and
print the Fibonacci series from F(0) up to F(n).

for ex.
n = 6

0 1 1 2 3 5 8

Note : Uses 0-based indexing, so printing from i = 0 to n outputs n + 1 terms. If
n < 0 is passed to fibonacci(n), it returns n directly because of the base case
n <= 1. Return type int overflows for n >= 47.
*/
#include <iostream>
using namespace std;

void display(vector<int> &series)
{
    for (auto x : series)
    {
        cout << x << ' ';
    }
    cout << endl;
}


/*
Algorithm Used : Naive Recursion (Tree Recursion)
Intuition : Recursively compute fibonacci(n - 1) and fibonacci(n - 2) and return their
sum, stopping at the base case n <= 1 which returns n directly.

Time Complexity : O(2^N)
Tightly O(phi^N), where phi ~ 1.618, for computing fibonacci(n).

Aux. Space Req. : O(N)
For the recursion stack.

Note : Recomputes overlapping subproblems exponentially, making large inputs (such as
n = 40 in main) very slow. Returns n directly if n < 0. Return type int overflows for
n >= 47.
*/
int fibonacci(int n)
{
    if (n <= 1)
    {
        return n;
    }
    int last = fibonacci(n - 1);
    int secondLast = fibonacci(n - 2);

    return last + secondLast;
}

int main()
{
    int n = 40;

    for (int i = 0; i <= n; i++)
    {
        cout << fibonacci(i) << ' ';
    }
    cout << endl;



    return 0;
}