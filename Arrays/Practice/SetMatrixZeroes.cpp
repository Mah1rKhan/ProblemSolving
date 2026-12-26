/*
Problem Description : Given an M x N integer matrix, if an element in the matrix is 0,
set its entire row and column to 0.

for ex.
matrix :
1 1 1
1 0 1
1 1 1

Output :
1 0 1
0 0 0
1 0 1

Note : Modifies the matrix in-place. All three functions assume a non-empty matrix
(M >= 1, N >= 1). Note that setMatrixZeroes1 uses -1 as a temporary marker, so it
assumes -1 does not appear in the original matrix.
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

void markRow(vector<vector<int>> &matrix, int rowNo)
{
    int cols = matrix[0].size();

    for (int colNo = 0; colNo < cols; colNo++)
    {
        if (matrix[rowNo][colNo] != 0)
        {
            matrix[rowNo][colNo] = -1;
        }
    }
}

void markCol(vector<vector<int>> &matrix, int colNo)
{
    int rows = matrix.size();

    for (int rowNo = 0; rowNo < rows; rowNo++)
    {
        if (matrix[rowNo][colNo] != 0)
        {
            matrix[rowNo][colNo] = -1;
        }
    }
}

/*
Algorithm Used : Brute Force (Sentinel Marking with Row/Column Scans)
Intuition : Traverse the matrix, and whenever a 0 is found, mark all non-zero elements
in its row and column with -1 so newly marked cells do not trigger extra zeroes. In a
second pass, replace every -1 with 0.

Time Complexity : O((M * N) * (M + N))
Where M is the number of rows and N is the number of columns (O(N^3) for an N x N
matrix).

Aux. Space Req. : O(1)

Note : Modifies the input matrix in-place. Uses -1 as a sentinel marker, so any
pre-existing -1 in the matrix is also turned into 0. Assumes a non-empty matrix
(M >= 1, N >= 1).
*/
void setMatrixZeroes1(vector<vector<int>> &matrix)
{
    int m = matrix.size(), n = matrix[0].size();

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (matrix[i][j] == 0)
            {
                // Mark entire row

                markRow(matrix, i);

                // Mark entire col.

                markCol(matrix, j);
            }
        }
    }

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (matrix[i][j] == -1)
            {
                matrix[i][j] = 0;
            }
        }
    }
}

/*
Algorithm Used : Auxiliary Row and Column Marker Arrays (Better Approach)
Intuition : Use two boolean arrays markedRows and markedCols to record which rows and
columns contain a 0 during a first pass. In a second pass, set matrix[row][col] to 0
if either its row or its column is marked.

Time Complexity : O(M * N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(M + N)
For the markedRows and markedCols boolean arrays.

Note : Modifies the input matrix in-place. Works for all integer values including
negative numbers. Assumes a non-empty matrix (M >= 1, N >= 1).
*/
void setMatrixZeroes2(vector<vector<int>> &matrix)
{
    int m = matrix.size(), n = matrix[0].size();
    vector<bool> markedRows(m, false), markedCols(n, false);

    for (int row = 0; row < m; row++)
    {
        for (int col = 0; col < n; col++)
        {
            if (matrix[row][col] == 0)
            {
                markedRows[row] = true;
                markedCols[col] = true;
            }
        }
    }

    for (int row = 0; row < m; row++)
    {
        for (int col = 0; col < n; col++)
        {
            if (markedRows[row] || markedCols[col])
            {
                matrix[row][col] = 0;
            }
        }
    }
}

/*
Algorithm Used : In-Place First-Row and First-Column Markers (Optimal Approach)
Intuition : Reuse the first row and first column as marker arrays to save space, while
tracking with two flags (firstRow, firstCol) whether row 0 or col 0 originally had a
0. First mark zeroes, update the inner matrix using those markers, and then zero out
the first row and first column if their flags are true.

Time Complexity : O(M * N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)

Note : Modifies the input matrix in-place using the first row/column and two boolean
flags. Works for all integer values including negative numbers. Assumes a non-empty
matrix (M >= 1, N >= 1).
*/
void setMatrixZeroes3(vector<vector<int>> &matrix)
{
    int m = matrix.size(), n = matrix[0].size();
    bool firstRow = false, firstCol = false;

    // Traverse for marking
    for (int row = 0; row < m; row++)
    {
        for (int col = 0; col < n; col++)
        {
            if (matrix[row][col] == 0 && row == 0)
            {
                firstRow = true;
            }
            if (matrix[row][col] == 0 && col == 0)
            {
                firstCol = true;
            }
            else if (matrix[row][col] == 0)
            {
                // mark first ele in top
                matrix[0][col] = 0;

                // mark first ele in left
                matrix[row][0] = 0;
            }
        }
    }

    // Traverse for setting inner matrix zeroes
    for (int row = 1; row < m; row++)
    {
        for (int col = 1; col < n; col++)
        {
            if (matrix[row][col] != 0)
            {
                if (matrix[0][col] == 0 || matrix[row][0] == 0)
                {
                    matrix[row][col] = 0;
                }
            }
        }
    }

    // Traverse first row
    for (int col = 0; col < n && firstRow == true; col++)
    {
        matrix[0][col] = 0;
    }

    // Traverse first col
    for (int row = 0; row < m && firstCol == true; row++)
    {
        matrix[row][0] = 0;
    }
}

int main()
{
    vector<vector<int>> matrix = {{1, 2, 3, 4, 9}, {5, 0, 6, 7, 0}, {0, 8, 9, 1, 1}, {2, 3, 4, 5, 2}, {6, 7, 0, 8, 3}};

    cout << "Original Matrix : " << endl;
    display(matrix);

    setMatrixZeroes3(matrix);

    cout << "Matrix after setting zeroes : " << endl;

    display(matrix);

    return 0;
}