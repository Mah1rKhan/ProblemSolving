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

// use dfs algo
// use q to store {{row, col}, time}
int rottingOranges(vector<vector<int>> &grid)
{
    int n = grid.size();
    int m = grid[0].size();

    int countFresh = 0;
    int time = 0;

    vector<vector<int>> visited(n, vector<int>(m, 0));

    // q = {{row, col}, time}
    queue<pair<pair<int, int>, int>> q;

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

    while (!q.empty())
    {
        int row = q.front().first.first;
        int col = q.front().first.second;
        int currTime = q.front().second;

        q.pop();

        time = max(time, currTime);

        vector<int> delRow = {-1, 0, +1, 0};
        vector<int> delCol = {0, +1, 0, -1};

        for (int i = 0; i < 4; i++)
        {
            int nrow = row + delRow[i];
            int ncol = col + delCol[i];

            if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && !visited[nrow][ncol] && grid[nrow][ncol] == 1)
            {
                q.push({{nrow, ncol}, currTime + 1});
                visited[nrow][ncol] = 1;
                countRotten++;
            }
        }
    }

    if (countFresh != countRotten)
    {
        return -1;
    }

    return time;
}

int main()
{
    // vector<vector<int>> grid = {
    //     {0, 1, 0, 2},
    //     {1, 1, 0, 1},
    //     {2, 0, 1, 1},
    //     {0, 1, 1, 0}};

    // ans should be 5

    vector<vector<int>> grid = {
        {0, 0, 1, 1, 2, 0},
        {0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 1, 1},
        {0, 1, 1, 0, 0, 0},
        {0, 0, 1, 0, 1, 1},
        {0, 2, 1, 0, 1, 2}};

    // ans should be 6

    cout << "Initial grid of oranges : " << endl;
    display(grid);

    int time = rottingOranges(grid);

    if (time != -1)
    {
        cout << "Minimum time to rot all fresh oranges : " << time << " units";
    }
    else
    {
        cout << "All oranges cannot be rotten";
    }

    return 0;
}