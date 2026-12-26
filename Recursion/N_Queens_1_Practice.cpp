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
n = 3). For n = 0, returns one empty board; negative n is invalid (causes vector
length_error).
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

bool isSafe(int row, int col, vector<string> &board)
{
    int dupl_row = row;
    int dupl_col = col;

    // for upper left diagonal
    while(row >= 0 && col >= 0)
    {
        if(board[row][col] == 'Q')
            return false;
        row--;
        col--;
    }

    // to reset row & col
    row = dupl_row;
    col = dupl_col;

    // for left diagonal
    while(col >= 0)
    {
        if(board[row][col] == 'Q')
            return false;
        col--;
    }

    col = dupl_col;

    // for lower left diagonal
    while(row < board.size() && col >= 0)
    {
        if(board[row][col] == 'Q')
            return false;
        row++;
        col--;
    }

    return true;

}

void solve(int col, vector<vector<string>> &result, vector<string> &board)
{
    if(col == board.size())
    {
        result.push_back(board);
    }

    for(int row=0; row<board.size(); row++)
    {
        if(isSafe(row,col,board))
        {
            board[row][col] = 'Q';
            solve(col+1,result,board);
            board[row][col] = '.';
        }
    }
}


/*
Algorithm Used : Recursion and Backtracking (Column-by-Column Queen Placement with
Linear Safety Check)
Intuition : Place queens column by column from left to right. For each column, try
every row and verify with isSafe (scanning the left row, upper-left diagonal, and
lower-left diagonal) that no earlier queen attacks it. If safe, place 'Q', recurse for
the next column, and backtrack by resetting to '.'. When col reaches the board size,
save the board configuration in result.

Time Complexity : O(N! * N^2)
In the worst case, where N is the board size (at most O(N!) valid/partial placement
states explored across N columns, with N calls to O(N) isSafe per state, plus
O(S * N^2) to copy S valid boards)

Aux. Space Req. : O(N^2)
For the N x N board and O(N) for the recursion stack (plus O(S * N^2) for the returned
result storing S valid boards)

Note : solve omits a return statement after col == board.size(), relying on isSafe
returning false for every row once all N columns already have a queen placed (note
that isSafe inspects board[row][N], the null terminator of std::string, before scanning
left). Assumes n >= 0.
*/
vector<vector<string>> solveNQueens(int n)
{
    vector<vector<string>> result;
    vector<string> board(n);
    string s(n,'.');
    for(int i=0; i<n; i++)
    {
        board[i] = s;
    }

    solve(0,result,board);
    return result;

}

int main()
{

    int n = 4;

    vector<vector<string>> result;
    result = solveNQueens(n);

    printBoards(result);


    return 0;
}