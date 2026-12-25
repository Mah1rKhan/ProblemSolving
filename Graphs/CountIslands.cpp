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

void bfs(vector<vector<int>> &grid, int row, int col, vector<vector<int>> &visited)
{
    queue<pair<int, int>> q;

    int n = grid.size();
    int m = grid[0].size();

    q.push({row, col});
    visited[row][col] = 1;

    while (!q.empty())
    {
        int row = q.front().first;
        int col = q.front().second;
        q.pop();

        // Check all 8 directions
        for (int delrow = -1; delrow <= 1; delrow++)
        {
            for (int delcol = -1; delcol <= 1; delcol++)
            {
                int nrow = row + delrow;
                int ncol = col + delcol;

                if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m &&
                    grid[nrow][ncol] == 1 && !visited[nrow][ncol])
                {
                    visited[nrow][ncol] = 1;
                    q.push({nrow, ncol});
                }
            }
        }
    }
}

/*
Time Complexity : O(M*N)
Aux. Space Req. : O(M*N)
*/

int countIslands(vector<vector<int>> &grid)
{
    int n = grid.size();
    int m = grid[0].size();

    // maintain 2D matrix of same size to track visited node in terms of {row, col}
    vector<vector<int>> visited(n, vector<int>(m, 0));

    int count = 0;

    for (int row = 0; row < n; row++)
    {
        for (int col = 0; col < m; col++)
        {
            if (!visited[row][col] && grid[row][col] == 1)
            {
                count++;
                // call bfs for any isolated ground
                bfs(grid, row, col, visited);
            }
        }
    }
    return count;
}

int main()
{
    vector<vector<int>> grid = {{1, 1, 0, 1, 1},
                                {1, 1, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {1, 1, 0, 1, 1}};

    cout << "Map is : " << endl;
    display(grid);

    int ans = countIslands(grid);
    cout << "No. of Islands : " << ans;
    return 0;
}