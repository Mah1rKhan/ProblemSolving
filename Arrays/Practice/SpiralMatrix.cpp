/*
Problem Description : Given an M x N 2D matrix, return all elements of the matrix in
clockwise spiral order starting from the top-left corner.

for ex.
matrix :
1 2 3
8 9 4
7 6 5

Output :
1 2 3 4 5 6 7 8 9

Note : Assumes a non-empty matrix (M >= 1, N >= 1). The implementation in spiralOrder
does not re-check boundary conditions before the bottom and left sweeps, so uneven
rectangular matrices (such as 1 x N or M x 1) can produce duplicate elements.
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
Algorithm Used : Layer-by-Layer Boundary Traversal (Four Pointers)
Intuition : Maintain four boundary pointers (top, bottom, left, right) around the
unvisited layer of the matrix. Repeatedly traverse top row, right column, bottom row,
and left column in clockwise order, shrinking each boundary pointer inward after
completing its side.

Time Complexity : O(M * N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)
Excluding the output vector (O(M * N) for the returned result).

Note : Assumes a non-empty matrix (M >= 1, N >= 1). Because the bottom-row and
left-column loops do not re-check top <= bottom and left <= right after top++ and
right--, uneven rectangular matrices (e.g., single row or single column) can revisit
and duplicate elements.
*/
vector<int> spiralOrder(vector<vector<int>> &matrix)
{
    vector<int> ans;
    int m = matrix.size(), n = matrix[0].size();
    int top = 0, left = 0;
    int bottom = m - 1, right = n - 1;

    while (left <= right && top <= bottom)
    {
        for (int i = left; i <= right; i++)
        {
            ans.push_back(matrix[top][i]);
        }

        top++;

        for (int i = top; i <= bottom; i++)
        {
            ans.push_back(matrix[i][right]);
        }
        right--;

        for (int i = right; i >= left; i--)
        {
            ans.push_back(matrix[bottom][i]);
        }
        bottom--;

        for (int i = bottom; i >= top; i--)
        {
            ans.push_back(matrix[i][left]);
        }
        left++;
    }
    return ans;
}

int main()
{
    vector<vector<int>> matrix = {{1, 2, 3}, {8, 9, 4}, {7, 6, 5}};

    cout << "Matrix is : " << endl;
    display(matrix);

    vector<int> result = spiralOrder(matrix);
    display(result);

    return 0;
}