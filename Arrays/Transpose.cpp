/*
Problem Description : Given an N x N square matrix, compute its transpose in-place by
swapping rows and columns (matrix[i][j] becomes matrix[j][i]).

for ex.
matrix :
1 2 3
4 5 6
7 8 9

transpose :
1 4 7
2 5 8
3 6 9

Note : Strictly assumes an N x N square matrix and modifies it in-place (non-square
matrices are not supported). If the matrix is empty (N = 0), nothing is modified.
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
Algorithm Used : In-Place Upper-Triangle Swap
Intuition : Traverse only the upper triangle above the main diagonal (j > i) and swap
each matrix[i][j] with matrix[j][i] so every pair is swapped only once.

Time Complexity : O(N^2)
Where N is the dimension of the N x N matrix.

Aux. Space Req. : O(1)

Note : Modifies matrix in-place and strictly assumes an N x N square matrix.
*/
void transpose(vector<vector<int>> &matrix)
{
    int n = matrix.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            swap(matrix[i][j], matrix[j][i]);
        }
    }
}

int main()
{
    vector<vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

    cout << "Matrix A : " << endl;
    display(matrix);

    transpose(matrix);

    cout << "Transpose Matrix of A : " << endl;
    display(matrix);

    return 0;
}