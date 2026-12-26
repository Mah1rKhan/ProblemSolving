/*
Problem Description : Given an M x N matrix, return all of its elements in clockwise
spiral order starting from the top-left corner.

for ex.
matrix :
1 2 3
8 9 4
7 6 5

output :
1 2 3 4 5 6 7 8 9

Note : Works for both square and rectangular M x N matrices. Assumes a non-empty matrix
(M >= 1 and N >= 1) since matrix[0].size() is accessed directly.
*/
#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void display(vector<vector<int>> &matrix)
{
    for (auto row : matrix)
    {
        display(row);
    }
}

/*
Algorithm Used : Layer-by-Layer Boundary Traversal (Simulation)
Intuition : Maintain four boundaries (top, bottom, left, right) and repeatedly traverse
the outer ring clockwise (top row, right column, bottom row, and left column),
shrinking the boundaries inward after each side until they cross.

Time Complexity : O(M * N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)
Excluding the output vector (O(M * N) including the returned result).

Note : Assumes a non-empty matrix (M >= 1 and N >= 1) because matrix[0].size() is
accessed directly.
*/
vector<int> spiralOrder(vector<vector<int>> &matrix)
{
    int m = matrix.size();
    int n = matrix[0].size();
    vector<int> result;

    int top = 0, left = 0;
    int bottom = m - 1, right = n - 1;
    while (top <= bottom && left <= right)
    {
        for (int i = left; i <= right; i++)
        {
            result.push_back(matrix[top][i]);
        }
        top++;
        for (int i = top; i <= bottom; i++)
        {
            result.push_back(matrix[i][right]);
        }

        right--;

        if (top <= bottom)
        {
            for (int i = right; i >= left; i--)
            {
                result.push_back(matrix[bottom][i]);
            }
            bottom--;
        }

        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
            {
                result.push_back(matrix[i][left]);
            }
            left++;
        }
    }

    return result;
}

int main()
{
    vector<vector<int>> matrix = {{1, 2, 3}, {8, 9, 4}, {7, 6, 5}};
    display(matrix);

    vector<int> result = spiralOrder(matrix);
    display(result);

    return 0;
}