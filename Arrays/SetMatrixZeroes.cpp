/*
Problem Description : Given an M x N integer matrix, if any element is 0, set its
entire row and column to 0 in-place.

for ex.
matrix :
1 1 1
1 0 1
1 1 1

after setting zeroes :
1 0 1
0 0 0
1 0 1

Note : The matrix is modified in-place. All functions assume a non-empty matrix
(M >= 1 and N >= 1) since arr[0].size() is accessed directly. Additionally,
setMatrixZeroes1 uses -1 as a temporary marker and will fail if -1 is present in the
input matrix.
*/

#include <iostream>
using namespace std;

void display(vector<vector<int>> &arr)
{
    int n = arr.size();
    int m = arr[0].size();
    for (auto row : arr)
    {
        for (auto x : row)
        {
            cout << x << ' ';
        }
        cout << endl;
    }
    cout << endl;
}

void setRowZeroes(vector<vector<int>> &arr, int i)
{
    int m = arr[i].size();
    for (int j = 0; j < m; j++)
    {
        if (arr[i][j] != 0)
        {
            arr[i][j] = -1;
        }
    }
}

void setColumnZeroes(vector<vector<int>> &arr, int j)
{
    int n = arr.size();
    for (int i = 0; i < n; i++)
    {
        if (arr[i][j] != 0)
        {
            arr[i][j] = -1;
        }
    }
}
/*
Algorithm Used : Brute Force (Mark Affected Rows and Columns with -1)
Intuition : Traverse the matrix and whenever a 0 is found, temporarily mark all
non-zero elements in its row and column as -1 (so they do not affect subsequent zero
checks), then make a second pass to replace every -1 with 0.

Time Complexity : O(M * N * (M + N))
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)

Note : Fails if the input matrix contains -1, since -1 is used as a temporary marker.
Assumes a non-empty matrix (M >= 1, N >= 1) and modifies arr in-place.
*/
void setMatrixZeroes1(vector<vector<int>> &arr)
{
    int n = arr.size();
    int m = arr[0].size();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (arr[i][j] == 0)
            {
                setRowZeroes(arr, i);
                setColumnZeroes(arr, j);
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (arr[i][j] == -1)
            {
                arr[i][j] = 0;
            }
        }
    }
}

void display2(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Better (Row and Column Marker Arrays)
Intuition : Maintain two separate marker arrays for rows and columns. Traverse the
matrix to record which rows and columns contain a 0, then traverse again and set
arr[i][j] to 0 whenever row[i] or col[j] is marked.

Time Complexity : O(M * N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(M + N)

Note : Assumes a non-empty matrix (M >= 1, N >= 1) and modifies arr in-place.
*/
void setMatrixZeroes2(vector<vector<int>> &arr)
{
    int m = arr.size();
    int n = arr[0].size();
    vector<int> row(m, 0);
    vector<int> col(n, 0);

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (arr[i][j] == 0)
            {
                row[i] = 1;
                col[j] = 1;
            }
        }
    }

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (row[i] == 1 || col[j] == 1)
            {
                arr[i][j] = 0;
            }
        }
    }
}
/*
Algorithm Used : Optimal (In-Place First Row and First Column Markers)
Intuition : Reuse the first row and first column of the matrix as in-place markers
(with an extra variable col0 for the first column so arr[0][0] is not conflicted).
Update the inner submatrix using these markers first, then zero out the first row and
first column if needed.

Time Complexity : O(M * N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)

Note : Assumes a non-empty matrix (M >= 1, N >= 1) and modifies arr in-place.
*/
void setMatrixZeroes3(vector<vector<int>> &arr)
{
    int m = arr.size();
    int n = arr[0].size();

    // arr[i][0] -> marks ith row
    // arr[0][j] -> marks jth column

    int col0 = 1;

    // STEP 1: Mark rows and columns
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (arr[i][j] == 0)
            {
                // Mark ith row
                arr[i][0] = 0;

                // Mark jth column
                if (j != 0)
                {
                    arr[0][j] = 0;
                }
                else
                {
                    col0 = 0;
                }
            }
        }
    }

    // STEP 2: Set inner matrix elements to zero
    for (int i = 1; i < m; i++)
    {
        for (int j = 1; j < n; j++)
        {
            if (arr[i][j] != 0)
            {
                if (arr[i][0] == 0 || arr[0][j] == 0)
                {
                    arr[i][j] = 0;
                }
            }
        }
    }

    // STEP 3: Handle first row
    if (arr[0][0] == 0)
    {
        for (int j = 0; j < n; j++)
        {
            arr[0][j] = 0;
        }
    }

    // STEP 4: Handle first column
    if (col0 == 0)
    {
        for (int i = 0; i < m; i++)
        {
            arr[i][0] = 0;
        }
    }
}

int main()
{
    vector<vector<int>> arr = {{1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 0, 1}, {0, 1, 1, 1}, {1, 1, 1, 1}};
    cout << "Original Matrix : " << endl;
    display(arr);

    // setMatrixZeroes1(arr);

    // setMatrixZeroes2(arr);

    setMatrixZeroes3(arr);

    cout << "Matrix after setting zeroes : " << endl;
    display(arr);
}