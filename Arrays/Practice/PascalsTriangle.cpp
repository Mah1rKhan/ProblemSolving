/*
Problem Description : Given an integer numRows, generate and return the first numRows
rows of Pascal's Triangle.

for ex.
numRows = 5

output :
1
1 1
1 2 1
1 3 3 1
1 4 6 4 1

Note : Returns an empty 2D vector if numRows <= 0. Row and column calculations use
1-based loops mapped to (row - 1) C (col - 1).
*/
#include <iostream>
using namespace std;

void display(vector<int> &row)
{
    for (auto x : row)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &triangle)
{
    for (auto row : triangle)
    {
        display(row);
    }
}

long long nCr(int n, int r)
{
    long long ans = 1;

    for (int i = 0; i < r; i++)
    {
        ans *= (n - i);
        ans /= (i + 1);
    }
    return ans;
}

/*
Algorithm Used : Cell-by-Cell Multiplicative nCr Formula
Intuition : Iterate row from 1 to numRows to build each row of Pascal's Triangle.
For every column col from 1 to row, compute the element as (row - 1) C (col - 1)
using the multiplicative nCr helper and append the completed row to the answer.

Time Complexity : O(N^3)
Where N is numRows (computes nCr(row - 1, col - 1) in O(col) time for each of the
O(N^2) cells).

Aux. Space Req. : O(N)
For the temporary row vector excluding the returned triangle (O(N^2) including the
output), where N is numRows.

Note : Returns an empty triangle if numRows <= 0. Although nCr returns long long,
values are stored in int, which overflows 32-bit int for numRows >= 35.
*/
vector<vector<int>> pascalsTriangle(int numRows)
{
    vector<vector<int>> ans;
    for (int row = 1; row <= numRows; row++)
    {
        vector<int> currRow;
        for (int col = 1; col <= row; col++)
        {
            int ele = nCr(row - 1, col - 1);
            currRow.push_back(ele);
        }
        ans.push_back(currRow);
    }
    return ans;
}

int main()
{
    int numRows = 5;

    cout << "No. of rows : " << numRows << endl;

    vector<vector<int>> triangle = pascalsTriangle(numRows);

    cout << "Pascal's Triangle : " << endl;

    display(triangle);

    return 0;
}