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

// Time Complexity : O(NxM) + O(4xNxM)
// Aux. Space Req. : O(3xNxM)

vector<vector<int>> getDistance(vector<vector<int>> &grid)
{
    int n = grid.size();
    int m = grid[0].size();

    vector<vector<int>> visited(n, vector<int>(m, 0));
    vector<vector<int>> ans(n, vector<int>(m, 0));

    // q = {{row, col}, nearestOneDist}
    queue<pair<pair<int, int>, int>> q;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == 1)
            {
                q.push({{i, j}, 0});
                visited[i][j] = 1;
            }
        }
    }

    vector<int> delRow = {-1, 0, +1, 0};
    vector<int> delCol = {0, +1, 0, -1};
    // traverse using BFS

    while (!q.empty())
    {
        int row = q.front().first.first;
        int col = q.front().first.second;

        int distance = q.front().second;

        ans[row][col] = distance;

        q.pop();

        for (int i = 0; i < 4; i++)
        {
            int nrow = row + delRow[i];
            int ncol = col + delCol[i];

            if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && !visited[nrow][ncol])
            {
                visited[nrow][ncol] = 1;
                q.push({{nrow, ncol}, distance + 1});
            }
        }
    }
    return ans;
}

int main()
{

    vector<vector<int>> grid = {
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 0}};

    cout << "Grid is : " << endl;
    display(grid);

    vector<vector<int>> ans = getDistance(grid);

    cout << "\nDistances are : " << endl;
    display(ans);

    return 0;
}