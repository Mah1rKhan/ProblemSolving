/*
Problem Description : Practice basic recursion and backtracking patterns by printing a
name N times, printing numbers from 1 to N, and printing numbers from N to 1 (via both
forward recursion and backtracking). Currently, main() invokes fun5(1, n) to print
numbers from N down to 1 using backtracking.

for ex.
n = 5 (running fun5(1, 5))

5 4 3 2 1

Note : fun1 assumes n >= 0 (negative n causes infinite recursion because its base case
only checks n == 0). For fun2 through fun5, passing n < 1 (or start > n) prints
nothing and returns immediately. Very large n may cause stack overflow.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Simple Recursion (Print Name N Times)
Intuition : Print "Mahir" and recursively call fun1(n - 1), decreasing n by 1 on each
call until reaching the base case n == 0.

Time Complexity : O(N)
Where N is the input integer n.

Aux. Space Req. : O(N)
For the recursion call stack.

Note : Base case only checks n == 0, so passing n < 0 causes infinite recursion and
stack overflow. Prints "Mahir" on a new line n times; prints nothing when n == 0.
*/
void fun1(int n)
{
    if (n == 0)
    {
        return;
    }
    cout << "Mahir" << endl;
    fun1(n - 1);
}

/*
Algorithm Used : Simple Recursion (Print start to N in Increasing Order)
Intuition : Print start first and recursively call fun2(start + 1, n), increasing
start by 1 each step until start > n.

Time Complexity : O(N - start + 1)
When start <= n (i.e., O(N) when start = 1), or O(1) when start > n.

Aux. Space Req. : O(N - start + 1)
For the recursion call stack when start <= n (O(1) when start > n).

Note : Prints numbers from start to n separated by spaces before recursing. Prints
nothing if start > n.
*/
void fun2(int start, int n)
{
    if (start > n)
    {
        return;
    }
    cout << start << ' ';
    fun2(start + 1, n);
}

/*
Algorithm Used : Simple Recursion (Print N to 1 in Decreasing Order)
Intuition : Print n first and recursively call fun3(n - 1), decreasing n by 1 each
step until n < 1.

Time Complexity : O(N)
For n >= 1 (O(1) for n < 1).

Aux. Space Req. : O(N)
For the recursion call stack when n >= 1 (O(1) for n < 1).

Note : Prints numbers from n down to 1 separated by spaces before recursing. Prints
nothing if n < 1.
*/
void fun3(int n)
{
    if (n < 1)
    {
        return;
    }
    cout << n << ' ';
    fun3(n - 1);
}

/*
Algorithm Used : Recursion and Backtracking (Print 1 to N in Increasing Order)
Intuition : First recurse down via fun4(n - 1) until reaching the base case n < 1, and
then print n after the recursive call so numbers print from 1 to N while backtracking.

Time Complexity : O(N)
For n >= 1 (O(1) for n < 1).

Aux. Space Req. : O(N)
For the recursion call stack when n >= 1 (O(1) for n < 1).

Note : Recurses down to 0 first and prints each value while backtracking (unwinding the
stack). Prints nothing if n < 1.
*/
void fun4(int n)
{
    if (n < 1)
    {
        return;
    }

    // Goes deep till 1 and then backtracks
    fun4(n - 1);
    cout << n << ' ';
}

/*
Algorithm Used : Recursion and Backtracking (Print N to start in Decreasing Order)
Intuition : First recurse up via fun5(start + 1, n) until reaching the base case
start > n, and then print start after the recursive call so numbers print from N down
to start while backtracking.

Time Complexity : O(N - start + 1)
When start <= n (i.e., O(N) when start = 1), or O(1) when start > n.

Aux. Space Req. : O(N - start + 1)
For the recursion call stack when start <= n (O(1) when start > n).

Note : Recurses up to n + 1 first and prints each value while backtracking (unwinding
the stack). Prints nothing if start > n.
*/
void fun5(int start, int n)
{
    if (start > n)
    {
        return;
    }

    // Goes deep till N and then backtracks
    fun5(start + 1, n);
    cout << start << ' ';
}

int main()
{
    int n = 5;

    fun5(1, n);

    return 0;
}