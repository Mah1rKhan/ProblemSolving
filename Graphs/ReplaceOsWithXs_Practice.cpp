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

        if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m &&
            grid[nrow][ncol] == 'O' && !visited[nrow][ncol])
        {
            dfs(nrow, ncol, grid, visited, delRow, delCol);
        }
    }
}

void replace(vector<vector<char>> &grid)
{
    int n = grid.size();
    int m = grid[0].size();

    vector<vector<int>> visited(n, vector<int>(m, 0));

    vector<int> delRow = {-1, 0, +1, 0};
    vector<int> delCol = {0, +1, 0, -1};

    // for first row and last row

    // cols move
    for (int j = 0; j < m; j++)
    {
        // first row
        if (grid[0][j] == 'O' && !visited[0][j])
        {
            // call dfs for row = 0, col = j

            dfs(0, j, grid, visited, delRow, delCol);
        }

        // last row = [n-1]th row

        if (grid[n - 1][j] == 'O' && !visited[n - 1][j])
        {
            // call dfs for row = n-1, col = j
            dfs(n - 1, j, grid, visited, delRow, delCol);
        }
    }

    // for first col and last col, rows move

    for (int i = 0; i < n; i++)
    {
        // first col
        if (grid[i][0] == 'O' && !visited[i][0])
        {
            // call dfs for row = i, col = 0
            dfs(i, 0, grid, visited, delRow, delCol);
        }

        // last col = [m-1]th col

        if (grid[i][m - 1] == 'O' && !visited[i][m - 1])
        {
            // call dfs for row = i, col = m-1
            dfs(i, m - 1, grid, visited, delRow, delCol);
        }
    }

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