/*
Problem Description : Given an integer N, determine whether it is an Armstrong number
(whether the sum of the cubes of its digits equals N). Return true if it is an
Armstrong number, otherwise false.

for ex.
N = 153

Output : true (1^3 + 5^3 + 3^3 = 1 + 125 + 27 = 153)

Note : This implementation checks the sum of cubes (power 3) of each digit rather than
raising digits to the total number of digits, so it only matches 3-digit Armstrong
numbers (plus 0 and 1) and returns false for 4-digit Armstrong numbers like 1634.
Negative inputs are not rejected and may return true (e.g., -153) due to signed modulo
in C++.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Digit Extraction and Cube Sum
Intuition : Save a copy of n and initialize sum = 0. Repeatedly extract the last digit
using n % 10, add its cube (digit^3) to sum, and divide n by 10 until n becomes 0.
Finally, check whether sum equals the original number.

Time Complexity : O(log10(N))
For N > 0 (O(1) when N == 0), proportional to the number of base-10 digits in n.

Aux. Space Req. : O(1)

Note : Always cubes each digit (power 3) instead of raising to the digit count D, so
multi-digit Armstrong numbers with D != 3 (such as 1634) return false. Negative numbers
are processed using C++ signed modulo and division (e.g., -153 returns true).
*/
bool isArmstrongNumber(int n)
{
    int copy = n;
    int sum = 0;
    while (n != 0)
    {
        int digit = n % 10;
        sum += (digit * digit * digit);
        n = n / 10;
    }
    return (sum == copy);
}

int main()
{
    int n = 153;

    if (isArmstrongNumber(n))
    {
        cout << n << " is an Armstrong Number";
    }
    else
    {
        cout << n << " is NOT an Armstrong Number";
    }

    return 0;
}