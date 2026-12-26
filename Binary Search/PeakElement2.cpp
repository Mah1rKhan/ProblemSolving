/*
Problem Description : Given an M x N 2D matrix where no two adjacent elements (top,
left, bottom, right) are equal and all elements outside the matrix are treated as -1,
find any peak element and return its 0-based {row, col} coordinates. A peak element is
strictly greater than all four of its adjacent neighbors.

for ex.
matrix = [[1, 2, 1],
          [2, 4, 3],
          [1, 7, 6]]

Peak element coordinates : 2 1

Note : Uses 0-based indexing. Assumes the matrix is non-empty, no two 4-directionally
adjacent elements are equal, and matrix values are greater than -1 (since
out-of-bounds cells are treated as -1). Returns {-1, -1} if no peak element exists.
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
    cout << endl;
}

/*
Algorithm Used : Brute Force (Full Matrix Traversal)
Intuition : Traverse through all elements in the matrix and check the peak element
condition against top, left, bottom, and right neighbors (defaulting out-of-bounds
neighbors to -1).

Time Complexity : O(M * N)
Where M = number of rows, N = number of columns.

Aux. Space Req. : O(1)

Note : Assumes matrix is non-empty (M >= 1, N >= 1). Out-of-bounds neighbors default
to -1, so any boundary element <= -1 cannot be recognized as a peak. Returns {-1, -1}
if no element satisfies the peak condition.
*/
vector<int> peakElement2D1(vector<vector<int>> &matrix)
{
    int m = matrix.size();
    int n = matrix[0].size();

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int top = -1, left = -1, right = -1, bottom = -1;
            if (i - 1 >= 0)
            {
                top = matrix[i - 1][j];
            }

            if (j - 1 >= 0)
            {
                left = matrix[i][j - 1];
            }

            if (i + 1 < m)
            {
                bottom = matrix[i + 1][j];
            }

            if (j + 1 < n)
            {
                right = matrix[i][j + 1];
            }
            int ele = matrix[i][j];
            if (ele > top && ele > left && ele > right && ele > bottom)
            {
                return {i, j};
            }
        }
    }
    return {-1, -1};
}

int getMaxEleRow(vector<vector<int>> &matrix, int col)
{
    int max = INT_MIN;
    int rowInd = -1;

    int m = matrix.size();

    for (int i = 0; i < m; i++)
    {
        if (matrix[i][col] > max)
        {
            max = matrix[i][col];
            rowInd = i;
        }
    }
    return rowInd;
}

/*
Algorithm Used : Binary Search on Columns
Intuition : Use binary search on columns and find the max element in column `mid`.
This already satisfies being greater than its top and bottom neighbors. Then check
its left and right neighbors; if greater than both, return its coordinates. If the
current element is less than its left neighbor, a peak lies in the left half; else a
peak lies in the right half.

Time Complexity : O(M * log N)
Where M = number of rows, N = number of columns.

Aux. Space Req. : O(1)

Note : Assumes matrix is non-empty (M >= 1, N >= 1) and no two 4-directionally
adjacent elements are equal. Out-of-bounds left/right neighbors default to -1, so
boundary elements <= -1 will not be treated as peaks. Returns {-1, -1} if no peak
element is found.
*/
vector<int> peakElement2D2(vector<vector<int>> &matrix)
{
    int m = matrix.size();
    int n = matrix[0].size();

    int low = 0, high = n - 1;

    while (low <= high)
    {
        int mid = (low + (high - low) / 2);

        int left = -1, right = -1;

        int maxEleRow = getMaxEleRow(matrix, mid);

        if (mid - 1 >= 0)
        {
            left = matrix[maxEleRow][mid - 1];
        }
        if (mid + 1 < n)
        {
            right = matrix[maxEleRow][mid + 1];
        }

        int ele = matrix[maxEleRow][mid];

        if (ele > left && ele > right)
        {
            return {maxEleRow, mid};
        }

        if (ele < left)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return {-1, -1};
}

int main()
{
    vector<vector<int>> matrix = {{1, 2, 1, 1, 2, 1},
                                  {2, 4, 3, 2, 3, 2},
                                  {1, 7, 6, 0, 1, 3},
                                  {3, 6, 2, 3, 7, 2}};

    display(matrix);

    vector<int> peakEle = peakElement2D2(matrix);

    cout << peakEle[0] << ' ' << peakEle[1];

    return 0;
}