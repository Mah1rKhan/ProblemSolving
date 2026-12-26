/*
Problem Description : Given an N x M grid of 1s (land) and 0s (water), count the total
number of islands. An island is formed by connecting adjacent land cells in all 8
directions (horizontally, vertically, and diagonally).

for ex.
grid :
1 1 0 1 1
1 1 0 0 0
0 0 0 0 0
1 1 0 1 1

No. of Islands : 4

Note : Uses 8-directional connectivity (horizontal, vertical, and diagonal).
Assumes the grid is non-empty (N >= 1, M >= 1); an empty grid causes out-of-bounds
access on grid[0].
*/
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
Algorithm Used : Breadth First Search (BFS) on 2D Grid (8-Directional Connected
Components)
Intuition : Traverse every cell of the grid while maintaining a visited matrix.
Whenever an unvisited land cell (1) is found, increment the island count and run BFS
from that cell to mark all 8-directionally connected land cells as visited.

Time Complexity : O(N * M)
Where N is the number of rows and M is the number of columns.

Aux. Space Req. : O(N * M)
For the visited matrix and BFS queue.

Note : Assumes grid has at least one row (grid.size() >= 1); does not mutate the input
grid.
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