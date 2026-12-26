/*
Problem Description : Given a positive integer N, check whether N is a perfect number.
A number is called a perfect number if the sum of all its positive proper divisors
(positive divisors excluding the number itself) equals N.

for ex.
N = 6 (positive divisors excluding 6 are 1, 2, 3; 1 + 2 + 3 = 6)

true (6 is a Perfect Number)

Note : 1 is not a perfect number (returns false). Non-positive integers (N <= 0) also
return false.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Divisor Pair Summation up to sqrt(N)
Intuition : Check for divisor pairs from 2 to sqrt(n) and add both divisors (i and
n / i when n / i != i) to sum, then check for the perfect number condition
(sum == n). Here we start from 2 with sum = 1 because we already know 1 divides every
number, and this way we don't include the number itself in the sum.

Time Complexity : O(sqrt(N))
Where N is the input integer.

Aux. Space Req. : O(1)

Note : Returns false for n <= 1. For very large n near INT_MAX (n > 2,147,395,600),
i * i in the loop condition can cause signed 32-bit integer overflow.
*/
bool isPerfectNumber(int n)
{
    if (n == 1)
        return false;
    int sum = 1;

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            sum += i;
            if (n / i != i)
            {
                sum += n / i;
            }
        }
    }
    return (sum == n);
}

int main()
{
    int n = 6;

    bool isPerfect = isPerfectNumber(n);

    if (isPerfect)
    {
        cout << n << " is a Perfect Number";
    }
    else
    {
        cout << n << " is NOT a Perfect Number";
    }

    return 0;
}