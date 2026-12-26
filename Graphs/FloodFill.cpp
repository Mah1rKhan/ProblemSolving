/*
Problem Description : Given a image of size NxM, with colors filled
Given a starting position {row, col} and a new color, fill all the nodes connected
to start node , having same color as start node with new color

for ex.
image :
0 1 0 1 0
0 1 0 0 1
0 1 1 0 0

start pos: {0,1}, new color = 5

after shading/flood filling

image :
0 5 0 1 0
0 5 0 0 1
0 5 5 0 0

Note : Uses 0-based {row, col} indexing and 4-directional connectivity (top, right,
bottom, left; diagonals are not connected). Returns a new copy of the image without
modifying the input grid in-place. Assumes image is non-empty and 0 <= startRow < N,
0 <= startCol < M; if newColor equals the starting color, the grid is returned
unchanged.
*/
#include <iostream>
using namespace std;

void display(vector<vector<int>> &image)
{
    for (auto row : image)
    {
        for (auto pixel : row)
        {
            cout << pixel << ' ';
        }
        cout << endl;
    }
}

void dfs(vector<vector<int>> &image, vector<vector<int>> &ans,
         int row, int col, int iniColor, int newColor, vector<int> &delRow,
         vector<int> &delCol)
{
    ans[row][col] = newColor;

    int n = image.size();
    int m = image[0].size();

    // Check for all 4 directions
    for (int i = 0; i < 4; i++)
    {
        int nrow = row + delRow[i];
        int ncol = col + delCol[i];

        if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m &&
            image[nrow][ncol] == iniColor && ans[nrow][ncol] != newColor)
        {
            // If neighbour node not colored , color it
            dfs(image, ans, nrow, ncol, iniColor, newColor, delRow, delCol);
        }
    }
}

/*
Algorithm Used : Depth First Search (Recursive 4-Directional Flood Fill)
Intuition : Make a copy of the image, record the initial color at the starting cell,
and run recursive DFS from that cell. Color each reached cell with newColor and
explore its 4-directional neighbors that still have the initial color and have not been
recolored yet.

Time Complexity : O(N * M)
Where N is the number of rows (image.size()) and M is the number of columns
(image[0].size()).

Aux. Space Req. : O(N * M)
For the recursion stack in the worst case (plus O(N * M) for the returned ans copy of
image).

Note : Uses recursive DFS, which may risk stack overflow on very large grids. Assumes
non-empty image and valid starting coordinates; if newColor equals the starting color,
dfs terminates immediately without revisiting cells.
*/

vector<vector<int>> floodFill(vector<vector<int>> &image, int startRow, int startCol, int newColor)

{
    vector<vector<int>> ans = image;
    int iniColor = image[startRow][startCol];

    // in format : top , right, bottom, left
    vector<int> delRow = {-1, 0, +1, 0};
    vector<int> delCol = {0, +1, 0, -1};

    dfs(image, ans, startRow, startCol, iniColor, newColor, delRow, delCol);

    return ans;
}

int main()
{
    vector<vector<int>> image = {{1, 1, 0, 1, 0, 1},
                                 {0, 1, 1, 0, 1, 0},
                                 {0, 0, 1, 1, 0, 0},
                                 {0, 0, 0, 1, 1, 0},
                                 {0, 1, 0, 0, 1, 1},
                                 {0, 0, 0, 0, 0, 1}};

    cout << "Image before : " << endl;
    display(image);

    int startRow = 0;
    int startCol = 0;

    int newColor = 7;
    vector<vector<int>> ans = floodFill(image, startRow, startCol, newColor);

    cout << "\nAns : " << endl;
    display(ans);

    return 0;
}