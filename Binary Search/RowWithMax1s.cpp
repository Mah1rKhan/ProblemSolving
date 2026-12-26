/*
Problem Description : Given an M x N 2D matrix containing only 0s and 1s where each row
is sorted in non-decreasing order, find and return the 0-based index of the row with
the maximum number of 1s.

for ex.
matrix = [[0, 0, 1, 1, 1],
          [0, 0, 0, 1, 1],
          [0, 1, 1, 1, 1],
          [0, 0, 1, 1, 1]]

The row with max 1s is : 2

Note : Uses 0-based indexing. Assumes the matrix is non-empty and every row is sorted
and contains only 0s and 1s. If multiple rows tie for the maximum number of 1s, return
the lowest row index.
*/

#include <iostream>
using namespace std;

void display(vector<vector<int>> &matrix)
{
    for (auto row : matrix)
    {
        for (auto x : row)
        {
            cout << x << ' ';
        }
        cout << endl;
    }
}

/*
Algorithm Used : Linear Scan per Row
Intuition : Scan each row to count 1s (stopping at the first 1 since the row is sorted
and computing `n - j`), and keep updating the max count and row index together.

Time Complexity : O(M * N)
Where M = number of rows, N = number of columns.

Aux. Space Req. : O(1)

Note : Assumes matrix is non-empty (accesses matrix[0]) and each row is sorted with
only 0s and 1s (computes `n - j` on the first 1). Ties are broken by keeping the
lowest row index. If no row contains any 1, returns 0 instead of -1.
*/
int rowWithMaxOnes1(vector<vector<int>> &matrix)
{
    int m = matrix.size();
    int n = matrix[0].size();

    int ind = 0;
    int max = 0;

    for (int i = 0; i < m; i++)
    {
        int count = 0;

        for (int j = 0; j < n; j++)
        {
            if (matrix[i][j] == 1)
            {
                count = n - j;
                break;
            }
        }
        if (count > max)
        {
            max = count;
            ind = i;
        }
    }
    return ind;
}

/*
Algorithm Used : Binary Search per Row (STL upper_bound)
Intuition : Use `upper_bound` for 0 (or `lower_bound` / binary search for the first 1)
in each row. `upper_bound` for 0 gives the count of zeroes, so the number of 1s is
no. of cols - no. of zeroes (`n - upperBound`), and we keep updating the max and index
together.

Time Complexity : O(M * log N)
Where M = number of rows, N = number of columns.

Aux. Space Req. : O(1)

Note : Assumes matrix is non-empty (accesses matrix[0]) and each row is sorted in
non-decreasing order with only 0s and 1s. Uses `upper_bound` for 0 to count 1s as
`n - upperBound`. Ties are broken by keeping the lowest row index. If no row contains
any 1, returns 0 instead of -1.
*/
int rowWithMaxOnes2(vector<vector<int>> &matrix)
{
    int m = matrix.size();
    int ind = 0;
    int max = 0;
    int n = matrix[0].size();

    for (int i = 0; i < m; i++)
    {
        int upperBound = upper_bound(matrix[i].begin(), matrix[i].end(), 0) - matrix[i].begin();
        int countOnes = n - upperBound;

        if (countOnes > max)
        {
            max = countOnes;
            ind = i;
        }
    }
    return ind;
}

int main()
{
    vector<vector<int>> matrix = {{0, 0, 1, 1, 1}, {0, 0, 0, 1, 1}, {0, 1, 1, 1, 1}, {0, 0, 1, 1, 1}};

    display(matrix);

    int maxOnesRow = rowWithMaxOnes2(matrix);

    cout << "The row with max 1s is : " << maxOnesRow;

    return 0;
}