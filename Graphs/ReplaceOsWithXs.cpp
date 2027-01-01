#include <iostream>
using namespace std;

void display(vector<vector<char>> &grid)
{
    for (auto row : grid)
    {
        for (auto x : row)
        {
            cout << x << ' ';
        }
        cout << endl;
    }
}

void dfs(int row, int col, vector<vector<char>> &grid, vector<vector<int>> &visited,
         vector<int> &delRow, vector<int> &delCol)
{
    visited[row][col] = 1;

    int n = grid.size();
    int m = grid[0].size();

    for (int i = 0; i < 4; i++)
    {
        int nrow = row + delRow[i];
        int ncol = col + delCol[i];

        if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && !visited[nrow][ncol] &&
            grid[nrow][ncol] == 'O')
        {
            dfs(nrow, ncol, grid, visited, delRow, delCol);
        }
    }
}

// Time Complexity : O(4xNxM) + O(N) + O(M)
// Aux. Space Req. : O(2xNxM)

void replace(vector<vector<char>> &grid)
{
    int n = grid.size();
    int m = grid[0].size();

    vector<int> delRow = {-1, 0, +1, 0};
    vector<int> delCol = {0, +1, 0, -1};

    vector<vector<int>> visited(n, vector<int>(m, 0));

    // traverse first and last row
    for (int j = 0; j < m; j++)
    {
        if (grid[0][j] == 'O' && !visited[0][j])
        {
            // call dfs
            dfs(0, j, grid, visited, delRow, delCol);
        }

        if (grid[n - 1][j] == 'O' && !visited[n - 1][j])
        {
            // call dfs
            dfs(n - 1, j, grid, visited, delRow, delCol);
        }
    }

    // traverse first col and last col

    for (int i = 0; i < n; i++)
    {
        if (grid[i][0] == 'O' && !visited[i][0])
        {
            dfs(i, 0, grid, visited, delRow, delCol);
        }

        if (grid[i][m - 1] == 'O' && !visited[i][m - 1])
        {
            dfs(i, m - 1, grid, visited, delRow, delCol);
        }
    }

    // mark unvisited O's to X's

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == 'O' && !visited[i][j])
            {
                grid[i][j] = 'X';
            }
        }
    }
}

int main()
{

    vector<vector<char>> grid = {
        {'X', 'X', 'X', 'X', 'O', 'X'},
        {'X', 'O', 'O', 'X', 'O', 'X'},
        {'X', 'O', 'X', 'O', 'X', 'O'},
        {'O', 'X', 'O', 'O', 'X', 'X'},
        {'X', 'O', 'O', 'X', 'O', 'X'},
        {'X', 'O', 'X', 'O', 'X', 'X'}};

    cout << "Grid before replacement : " << endl;
    display(grid);

    replace(grid);

    cout << "\nGrid after replacement : " << endl;

    display(grid);

    return 0;
}