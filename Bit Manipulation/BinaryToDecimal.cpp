/*
Problem Description : Given a binary number as a string of '0' and '1' characters,
convert it to its decimal (base-10) integer value. Also includes a companion
decimalToBinary function that converts a positive decimal integer to a binary string.

for ex.
binary string = "1011"

decimal = 11

Note : binaryToDecimal treats any character other than '1' as '0', returns 0 for an
empty string, and assumes the value fits in a signed 32-bit int. decimalToBinary only
supports positive integers (n >= 1); passing n <= 0 causes an infinite loop.
*/
#include <iostream>
#include <string>
#include <math.h>
using namespace std;

void display(string &s)
{
    for (auto x : s)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Positional Power-of-Two Summation
Intuition : Traverse the binary string from right to left (least significant bit to
most significant bit). Whenever a character is '1', compute 2^(n - i - 1) for its bit
position and add it to the running result.

Time Complexity : O(N)
Where N is the length of the binary string s.

Aux. Space Req. : O(1)

Note : Uses pow(2, ...) into an int; binary strings representing values >= 2^31 can
cause signed integer overflow or floating-point precision issues.
*/
int binaryToDecimal(string &s)
{
    int result = 0;
    int n = s.size();

    for (int i = n - 1; i >= 0; i--)
    {
        if (s[i] == '1')
        {
            int x = pow(2, n - i - 1);
            result += x;
        }
    }

    return result;
}

/*
Algorithm Used : Repeated Division by 2 (Modulo Bit Extraction)
Intuition : Repeatedly divide n by 2 while n != 1, appending the remainder ('1' if
odd, '0' if even) to the string at each step. Append the final '1' when n reaches 1,
then reverse the string to order bits from most significant to least significant.

Time Complexity : O(log N)
Where N is the input decimal integer n.

Aux. Space Req. : O(log N)
For the returned binary string (O(1) extra excluding output).

Note : Only works for positive integers (n >= 1); fails with an infinite loop for
n <= 0 because of the while (n != 1) condition.
*/
string decimalToBinary(int n)
{
    string result;

    while (n != 1)
    {
        if (n % 2 == 1)
        {
            result.push_back('1');
        }
        else
        {
            result.push_back('0');
        }

        n = n / 2;
    }
    result.push_back('1');
    reverse(result.begin(), result.end());
    return result;
}

int main()
{
    int n = 17;

    // string b = decimalToBinary(n);
    // display(b);

    for (int i = 1; i <= n; i++)
    {
        string b = decimalToBinary(i);
        display(b);

        int n = binaryToDecimal(b);
        cout << n << endl;

        b = decimalToBinary(n);
        display(b);

        cout << endl
             << endl;
    }

    return 0;
}