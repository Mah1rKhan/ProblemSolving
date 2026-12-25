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
Time Complexity : ~ O(M*N)
Aux. Space Req. : ~ O(M*N)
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