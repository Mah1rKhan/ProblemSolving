/*
Problem Description : Given a non-negative integer x, find and return its floor
square root (the largest integer r such that r * r <= x).

for ex.
x = 1024

Square root of 1024 is = 32

Note : Returns the floor value for non-perfect squares (for example, x = 8 gives 2).
Assumes x >= 0; negative inputs return incorrect results.
*/

#include <iostream>
using namespace std;

/*
Algorithm Used : Binary Search on Answer
Intuition : Return x directly if x == 1; otherwise binary search for the floor square
root in [0, x / 2]. At each mid, compute sqr = mid * mid: if sqr <= x, search higher
(low = mid + 1); else search lower (high = mid - 1). When the loop ends, return high.

Time Complexity : O(log x)
Where x is the input integer.

Aux. Space Req. : O(1)

Note : Only valid for non-negative integers (x >= 0). Uses long long for mid * mid to
prevent overflow when squaring.
*/
int squareRoot(int x)
{
    if (x == 1)
    {
        return x;
    }
    int low = 0, high = x / 2;

    while (low <= high)
    {
        long long mid = (low + (high - low) / 2);
        long long sqr = (mid * mid);

        if (sqr <= x)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return high;
}

int main()
{
    int x = 1024;

    cout << "Square root of " << x << " is = " << squareRoot(x) << endl;

    return 0;
}