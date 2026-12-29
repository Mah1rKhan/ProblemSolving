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

// Time Complexity : O(NxM) + O(4xNxM) ≃ O(NxM)
// Aux. Space Req. : O(2xNxM)

// minimum time required to rot all fresh oranges , if all oranges are not possible to rot , return -1

int rottingOranges(vector<vector<int>> &grid)
{
    // debug 1
    // vector<vector<int>> ans = grid;
    int n = grid.size();    // n rows
    int m = grid[0].size(); // m columns

    vector<vector<int>> visited(n, vector<int>(m, 0));

    int time = 0;
    // q = {{row, col}, time}
    queue<pair<pair<int, int>, int>> q;

    int countFresh = 0;

    // push initial rotten oranges
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == 2)
            {
                q.push({{i, j}, time});
                visited[i][j] = 1;
            }
            else if (grid[i][j] == 1)
            {
                countFresh++;
            }
        }
    }

    int countRotten = 0;
    // traverse using bfs
    while (!q.empty())
    {
        int row = q.front().first.first;
        int col = q.front().first.second;
        int currTime = q.front().second;

        q.pop();

        time = max(time, currTime);

        // check for 4 adjacent sides {top, right, bottom , left}

        vector<int> delRow = {-1, 0, +1, 0};
        vector<int> delCol = {0, +1, 0, -1};

        for (int i = 0; i < 4; i++)
        {
            // neighbour row,col
            int nrow = row + delRow[i];
            int ncol = col + delCol[i];

            // 1. boundary conditons , 2. not visited condition 3. is fresh condition

            if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && !visited[nrow][ncol] &&
                grid[nrow][ncol] == 1)
            {
                // debug 2
                // ans[nrow][ncol] = 2;

                q.push({{nrow, ncol}, time + 1});
                visited[nrow][ncol] = 1;

                countRotten++;
            }
        }
    }

    // debug 3
    // display(ans);

    if (countFresh != countRotten)
    {
        return -1;
    }
    return time;
}

int main()
{
    // 0 : Empty space , 1 : Fresh Orange , 2 : Rotten Orange
    vector<vector<int>> grid = {{0, 1, 0, 2}, {1, 1, 0, 1}, {2, 0, 1, 1}, {0, 1, 1, 0}};
    display(grid);

    int ans = rottingOranges(grid);

    if (ans != -1)
        cout << "Minimum time to rot all oranges : " << ans;
    else
    {
        cout << "Not possible to rot all oranges";
    }
    return 0;
}