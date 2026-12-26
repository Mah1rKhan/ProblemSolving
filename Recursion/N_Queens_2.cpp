/*
Problem Description : Place N chess queens on an N x N chessboard such that no two
queens attack each other (no two queens share the same row, column, or diagonal).
Return all distinct valid board configurations, using 'Q' for a queen and '.' for an
empty cell.

for ex.
n = 4

Valid Configurations (2 solutions) :
Sol 1:
..Q.
Q...
...Q
.Q..

Sol 2:
.Q..
...Q
Q...
..Q.

Note : Returns an empty list when no valid configuration exists (for example, n = 2 or
n = 3). Assumes n >= 1; passing n <= 0 constructs upperDiagonal and lowerDiagonal with
negative size (2 * n - 1), causing std::length_error.
*/
#include <iostream>
#include <vector>
#include <string>
using namespace std;

void printBoards(vector<vector<string>> &boards)
{
    int count = 1;
    for (auto &board : boards)
    {
        cout << "Sol : " << count << endl;
        for (auto row : board)
        {
            cout << row << endl;
        }
        count++;
        cout << endl;
    }
}

void solve(int col, vector<string> &board, vector<vector<string>> &ans,
           vector<int> &leftRow, vector<int> &upperDiagonal, vector<int> &lowerDiagonal)
{
    if (col == board.size())
    {
        ans.push_back(board);
    }
    for (int row = 0; row < board.size(); row++)
    {
        if (leftRow[row] == 0 && lowerDiagonal[row + col] == 0
             && upperDiagonal[board.size() - 1 + col - row] == 0)
        {
            board[row][col] = 'Q';
            leftRow[row] = 1;
            lowerDiagonal[row + col] = 1;
            upperDiagonal[board.size() - 1 + col - row] = 1;
            solve(col + 1, board, ans, leftRow, upperDiagonal, lowerDiagonal);
            board[row][col] = '.';
            leftRow[row] = 0;
            lowerDiagonal[row + col] = 0;
            upperDiagonal[board.size() - 1 + col - row] = 0;
        }
    }
}

/*
Algorithm Used : Recursion and Backtracking with Branch-and-Bound Hashing (Row and
Diagonal Lookup Arrays)
Intuition : Place queens column by column and use three lookup arrays (leftRow,
lowerDiagonal at row + col, and upperDiagonal at board.size() - 1 + col - row) to
check safety in O(1) time. If all three are 0, place 'Q', mark the arrays as 1,
recurse for the next column, and backtrack by resetting the cell to '.' and the
arrays to 0. When col reaches board.size(), add the board to ans.

Time Complexity : O(N! * N)
In the worst case, where N is the board size (at most O(N!) valid/partial placement
states explored across N columns with O(N) O(1)-checked row iterations per state,
plus O(S * N^2) to copy S valid boards)

Aux. Space Req. : O(N^2)
For the N x N board and O(N) for leftRow, upperDiagonal, lowerDiagonal, and the
recursion stack (plus O(S * N^2) for the returned ans storing S valid boards)

Note : Assumes n >= 1 (n <= 0 results in negative vector size 2 * n - 1). solve omits a
return statement after col == board.size(), relying on leftRow[row] already being 1
for all rows so short-circuit evaluation skips out-of-bounds indexing into
lowerDiagonal and upperDiagonal.
*/
vector<vector<string>> solveNQueens(int n)
{
    vector<vector<string>> ans;
    vector<string> board(n);
    string s(n, '.');
    for (int i = 0; i < n; i++)
        board[i] = s;
    vector<int> leftRow(n, 0);
    vector<int> upperDiagonal(2 * n - 1, 0);
    vector<int> lowerDiagonal(2 * n - 1, 0);
    solve(0, board, ans, leftRow, upperDiagonal, lowerDiagonal);
    return ans;
}

int main()
{

    int n = 4;

    vector<vector<string>> result;
    result = solveNQueens(n);

    printBoards(result);

    return 0;
}