/*
Problem Description : Given an N x N 2D matrix, rotate the matrix by 90 degrees
clockwise in-place.

for ex.
matrix :
1 2 3
4 5 6
7 8 9

rotated matrix :
7 4 1
8 5 2
9 6 3

Note : Assumes the input is an N x N square matrix and asks for an in-place rotation.
If the matrix is empty (N = 0), nothing is modified. (In this file, rotate2 prints a
separate rotated matrix instead of modifying the input in-place, and rotateMinus90
rotates 90 degrees counter-clockwise.)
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
Algorithm Used : Brute Force (Extra Matrix via Column Extraction and Reversal)
Intuition : Extract each column of the matrix from top to bottom, reverse it so it
becomes the corresponding row of the 90-degree rotated matrix in an extra 2D matrix,
and copy the result back into the original matrix.

Time Complexity : O(N^2)
Where N is the dimension of the N x N matrix.

Aux. Space Req. : O(N^2)

Note : Modifies matrix in-place using an auxiliary N x N matrix; assumes an N x N
square matrix.
*/
void rotate1(vector<vector<int>> &matrix)
{
    vector<vector<int>> result;
    int n = matrix.size();
    for (int i = 0; i < n; i++)
    {
        vector<int> col;
        for (int j = 0; j < n; j++)
        {
            col.push_back(matrix[j][i]);
        }
        reverse(col.begin(), col.end());
        result.push_back(col);
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            matrix[i][j] = result[i][j];
        }
    }
}

/*
Algorithm Used : Repeated 90-Degree Clockwise Rotation (3x rotate1)
Intuition : Rotate the matrix 90 degrees clockwise three times in a row (270 degrees
clockwise), which is equivalent to rotating it 90 degrees counter-clockwise.

Time Complexity : O(N^2)
Where N is the dimension of the N x N matrix.

Aux. Space Req. : O(N^2)

Note : Rotates 90 degrees counter-clockwise (-90 degrees) instead of clockwise;
modifies matrix in-place and assumes an N x N square matrix.
*/
void rotateMinus90(vector<vector<int>> &matrix)
{
    rotate1(matrix);
    rotate1(matrix);
    rotate1(matrix);
}

/*
Algorithm Used : Direct Index Mapping (Extra Matrix)
Intuition : Use an extra matrix and map each element matrix[i][j] directly to its new
rotated position at result[j][n - i - 1], since row i moves to column n - i - 1 and
column j becomes row j.

Time Complexity : O(N^2)
Where N is the dimension of the N x N matrix.

Aux. Space Req. : O(N^2)

Note : Does not modify matrix in-place; prints the rotated matrix directly using
display. Assumes an N x N square matrix.
*/
void rotate2(vector<vector<int>> &matrix)
{
    int n = matrix.size();
    vector<vector<int>> result(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            result[j][n - i - 1] = matrix[i][j];
        }
    }

    display(result);
}

/*
Algorithm Used : Optimal (In-Place Transpose and Row Reversal)
Intuition : First transpose the matrix in-place by swapping elements across the main
diagonal (matrix[i][j] with matrix[j][i]), then reverse each row to achieve a
90-degree clockwise rotation without extra space.

Time Complexity : O(N^2)
Where N is the dimension of the N x N matrix.

Aux. Space Req. : O(1)

Note : Modifies matrix in-place; assumes an N x N square matrix.
*/
void rotate3(vector<vector<int>> &matrix)
{
    int n = matrix.size();
    for (int i = 0; i < n; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

    for (int i = 0; i < n; i++)
    {
        reverse(matrix[i].begin(), matrix[i].end());
    }
}

int main()
{
    vector<vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

    cout << "Original Matrix : " << endl;
    display(matrix);

    rotate3(matrix);

    cout << "Rotated Matrix : " << endl;
    display(matrix);

    return 0;
}