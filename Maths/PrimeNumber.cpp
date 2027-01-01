/*
Problem Description : Given an integer N, check whether N is a prime number (an
integer greater than 1 whose only positive divisors are 1 and itself).

for ex.
N = 127

true (127 is a Prime Number)

Note : Integers less than 2 (including 0, 1, and negative numbers) are not prime and
return false. When N is composite, the function also prints the first factor pair found
to standard output.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Trial Division up to sqrt(N)
Intuition : Return false for n < 2, then check for divisibility in the range
[2, sqrt(n)]. If n is divisible by any number in this range, return false; otherwise
return true.

Time Complexity : O(sqrt(N))
Where N is the input integer.

Aux. Space Req. : O(1)

Note : Returns false for n < 2. Has a side effect of printing the first discovered
factor pair (i and n / i) to cout when n is composite. For very large n near INT_MAX
(n > 2,147,395,600), i * i can cause signed 32-bit integer overflow.
*/
bool isPrime(int n)
{
    if (n < 2)
    {
        return false;
    }
    else if (n == 2)
    {
        return true;
    }

    for (int i = 3; i * i <= n; i += 2)
    {
        if (n % i == 0)
        {
            cout << "It has factors : " << i << " and " << n / i << endl;
            return false;
        }
    }
    return true;
}

int main()
{
    int n;

    cout << "Enter Number : ";
    cin >> n;

    if (isPrime(n))
    {
        cout << n << " is a Prime Number";
    }
    else
    {
        cout << n << " is NOT a Prime Number";
    }

    return 0;
}