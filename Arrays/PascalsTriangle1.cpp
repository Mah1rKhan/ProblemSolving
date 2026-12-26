/*
Problem Description : Given a 1-based row number and column number, find the element
at that position in Pascal's Triangle (also includes a function to print an entire row
of Pascal's Triangle).

for ex.
row = 5, col = 3

output :
6
(Row 5 of Pascal's Triangle is 1 4 6 4 1, so column 3 is 6)

Note : Uses 1-based indexing for both row and col (1 <= col <= row).
*/
#include <iostream>
using namespace std;

int factorial(int n)
{
    if(n == 0 || n == 1)
    {
        return 1;
    }
    int result = 1;
    for(int i=n; i>=1; i--)
    {
        result *= i;
    }
    return result;
}

int nCr1(int n, int r)
{
    return factorial(n)/(factorial(r)*factorial(n-r));
}

int nCr2(int n, int r)
{
    long long res = 1;
    for(int i=0; i<r; i++)
    {
        res *= (n-i);
        res = res/(i+1);
    }
    return res;
}

/*
Algorithm Used : Brute Force (Direct Factorials for (row - 1) C (col - 1))
Intuition : Let row = n and col = r; the nth row and rth col element is given by
(n - 1) C (r - 1). Compute this directly using factorials via the nCr1 helper.

Time Complexity : O(row)
Where row is the 1-based row number.

Aux. Space Req. : O(1)

Note : Assumes 1 <= col <= row. Uses 32-bit int in factorial(), which overflows for
row >= 14.
*/

int pascalsTriangle1(int row, int col)
{
    return nCr1(row-1, col-1);
}

/*
Algorithm Used : Multiplicative nCr Formula for (row - 1) C (col - 1)
Intuition : Let row = n and col = r; the nth row and rth col element is given by
(n - 1) C (r - 1). In this we use a better multiplicative version of the nCr function
(nCr2) that multiplies by (n - i) and divides by (i + 1) in each step.

Time Complexity : O(col)
Where col is the 1-based column number.

Aux. Space Req. : O(1)

Note : Assumes 1 <= col <= row. Computes intermediate products in long long, though the
returned 32-bit int still overflows for large binomial coefficients.
*/

int pascalsTriangle2(int row, int col)
{
    return nCr2(row-1, col-1);
}


/*
Algorithm Used : Row Generation Using Multiplicative nCr Formula per Column
Intuition : Loop through each column c from 1 to row, and compute and print each
element of the row as (row - 1) C (c - 1) using the multiplicative nCr2 helper.

Time Complexity : O(row^2)
Where row is the 1-based row number.

Aux. Space Req. : O(1)

Note : Assumes row >= 1; prints nothing when row <= 0. Individual entries overflow
32-bit int for large row values because nCr2 returns int.
*/
void printPascalsTriangleRow(int row)
{
    for(int c=1; c<=row; c++)
    {
        cout << nCr2(row-1, c-1) << ' ';
    }
}



// void printPascalsTriangle(int n)
// {
//     for(int i=1; i<=n; i++)
//     {
//         printPascalsTriangleRow(i);
//         cout << endl;
//     }
// }

int main()
{
    int row = 8, col = 4;
    // int n = 20, r = 5;
    // cout << pascalsTriangle1(row, col);

    // printPascalsTriangleRow(5);

    return 0;
}