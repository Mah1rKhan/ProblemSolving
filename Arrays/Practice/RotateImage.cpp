/*
Problem Description : Given an N x N 2D matrix representing an image, rotate the image
by 90 degrees clockwise in-place.

for ex.
matrix :
1 2 3
4 5 6
7 8 9

Output :
7 4 1
8 5 2
9 6 3

Note : Assumes the matrix is square (N x N) and modifies it in-place without using an
extra matrix. Handles empty (0 x 0) and 1 x 1 matrices.
*/
#include <iostream>
using namespace std;

void display(vector<vector<int>> &matrix)
{
    for (const auto &row : matrix)
    {
        for (const auto &elem : row)
        {
            cout << elem << " ";
        }
        cout << endl;
    }
}

/*
Algorithm Used : Matrix Transpose followed by Row Reversal
Intuition : To rotate the matrix by 90 degrees clockwise, we can first transpose the
matrix and then reverse each row.

Time Complexity : O(N^2)
Where N is the number of rows (and columns) of the square matrix.

Aux. Space Req. : O(1)

Note : Modifies the input matrix in-place; assumes an N x N square matrix (non-square
dimensions cause out-of-bounds access during transpose).
*/
void rotateMatrix(vector<vector<int>> &matrix)
{
    int n = matrix.size();

    // Transpose the matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

    // Reverse each row of the transposed matrix
    for (int i = 0; i < n; i++)
    {
        reverse(matrix[i].begin(), matrix[i].end());
    }
}

int main()
{
    vector<vector<int>> matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}};

    cout << "Original Matrix:" << endl;
    display(matrix);

    rotateMatrix(matrix);

    cout << "Matrix after 90-degree clockwise rotation:" << endl;
    display(matrix);

    return 0;
}