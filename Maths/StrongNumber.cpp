/*
Problem Description : Given a positive integer N, check whether N is a strong number.
A number is called a strong number if the sum of the factorials of its decimal digits
equals the number itself.

for ex.
N = 145 (digits: 1, 4, 5; factorials: 1! + 4! + 5! = 1 + 24 + 120 = 145)

true (145 is a Strong Number)

Note : 0 is not a strong number (0! = 1 != 0) and returns false. Assumes non-negative
integer input (N >= 0); negative inputs produce negative remainders on % 10 and cause
out-of-bounds table access.
*/

#include <iostream>
using namespace std;

/*
Algorithm Used : Digit Extraction with Precomputed Factorial Lookup (0! to 9!)
Intuition : Find the digits by continuously taking modulus with 10 and dividing by 10
after taking modulus, look up the precomputed factorials of the digits (0! to 9!), and
add them into a sum variable. If sum == original number, return true; otherwise return
false.

Time Complexity : O(log10(N))
Where N is the input integer (one iteration per decimal digit).

Aux. Space Req. : O(1)
Uses a fixed 10-element factorial lookup table.

Note : Returns false for n == 0. Assumes n >= 0; passing a negative integer makes
n % 10 negative, resulting in out-of-bounds access on the factorial lookup vector.
*/
bool isStrongNumber(int n)
{
    if (n == 0)
    {
        return false;
    }

    // Store the factorials from 0 to 9 , instead of calculating every time
    vector<int> facotrial = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880};

    int copy = n;
    int sum = 0;

    while (n != 0)
    {
        int digit = n % 10;
        sum += facotrial[digit];
        n = n / 10;
    }
    return (sum == copy);
}

int main()
{
    int n = 1;

    if (isStrongNumber(n))
    {
        cout << n << " is a Strong Number";
    }
    else
    {
        cout << n << " is NOT a Strong Number";
    }

    return 0;
}
