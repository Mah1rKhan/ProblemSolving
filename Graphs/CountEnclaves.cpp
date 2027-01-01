#include <iostream>
using namespace std;

void display(vector<vector<int>> &grid)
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

void dfs(int row, int col, vector<vector<int>> &grid,
         vector<vector<int>> &visited, vector<int> &delRow, vector<int> &delCol)
{
    visited[row][col] = 1;

    int n = grid.size();
    int m = grid[0].size();

    for (int i = 0; i < 4; i++)
    {
        int nrow = row + delRow[i];
        int ncol = col + delCol[i];

        if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && grid[nrow][ncol] == 1 &&
            !visited[nrow][ncol])
        {
            dfs(nrow, ncol, grid, visited, delRow, delCol);
        }
    }
}

int countEnclaves(vector<vector<int>> &grid)
{
    int n = grid.size();
    int m = grid[0].size();

    vector<vector<int>> visited(n, vector<int>(m, 0));

    vector<int> delRow = {-1, 0, +1, 0};
    vector<int> delCol = {0, +1, 0, -1};

    // for first row and last row
    for (int j = 0; j < m; j++)
    {
        if (grid[0][j] == 1 && !visited[0][j])
        {
            // call dfs
            dfs(0, j, grid, visited, delRow, delCol);
        }

        if (grid[n - 1][j] == 1 && !visited[n - 1][j])
        {
            // call dfs
            dfs(n - 1, j, grid, visited, delRow, delCol);
        }
    }

    // for first col and last col

    for (int i = 0; i < n; i++)
    {
        if (grid[i][0] == 1 && !visited[i][0])
        {
            // call dfs
            dfs(i, 0, grid, visited, delRow, delCol);
        }

        if (grid[i][m - 1] == 1 && !visited[i][m - 1])
        {
            // call dfs
            dfs(i, m - 1, grid, visited, delRow, delCol);
        }
    }

    int count = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == 1 && !visited[i][j])
            {
                count++;
            }
        }
    }
    return count;
}

int main()
{
    vector<vector<int>> grid = {{0, 1, 0, 1, 0},
                                {0, 1, 0, 1, 0},
                                {0, 0, 1, 0, 0},
                                {0, 0, 1, 1, 0},
                                {0, 0, 0, 0, 1}};

    display(grid);

    int ans = countEnclaves(grid);

    cout << ans;

    return 0;
}