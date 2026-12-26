/*
Problem Description : Given an integer n, find all distinct ways to place n queens
on an n x n chessboard so that no two queens attack each other (no two queens share
the same row, column, or diagonal). Each board uses 'Q' for a queen and '_' for an
empty square.

for ex.
n = 4

Sol : 1
__Q_
Q___
___Q
_Q__

Sol : 2
_Q__
___Q
Q___
__Q_

Note : Uses 'Q' for queens and '_' for empty squares. Returns 0 solutions for n = 2
and n = 3; for n = 0 returns a single empty board [[]]. Passing n < 0 throws an
exception when constructing the board vector. See function note for an out-of-bounds
bug in isSafe.
*/
#include <iostream>
#include <vector>
#include <string>
using namespace std;

bool isSafe(int row, int col, vector<string> &board)
{
    int duprow = row;
    int dupcol = col;

    // for upper left diagonal
    while (row >= 0 && col >= 0)
    {
        if (board[row][col] == 'Q')
            return false;
        row--;
        col--;
    }

    // to reset the row and col
    row = duprow;
    col = dupcol;

    // for left diagonal
    while (col >= 0)
    {
        if (board[row][col] == 'Q')
            return false;
        col--;
    }

    col = dupcol;

    // for lower left diagonal
    while (col >= 0 && row <= board.size())
    {
        if (board[row][col] == 'Q')
            return false;
        row++;
        col--;
    }

    return true;
}


void solve(int col, vector<string> &board, vector<vector<string>> &ans)
{
    if(col == board.size())
    {
        ans.push_back(board);
        return;
    }

    for(int row=0; row<board.size(); row++)
    {
        if (isSafe(row,col,board))
        {
            board[row][col] = 'Q';
            solve(col+1, board, ans);
            board[row][col] = '_';
        }
    }
}


/*
Algorithm Used : Recursion and Backtracking (Column-by-Column Placement)
Intuition : Place queens column by column from left to right. For each column, try
every row and check with isSafe (scanning the left row, upper-left diagonal, and
lower-left diagonal) whether a queen can be placed safely. If safe, place 'Q', recurse
for the next column, and backtrack by resetting the cell to '_'. When all columns are
filled, add the board to the answer.

Time Complexity : O(N! * N^2)
In the worst case, where N is the board size (at most O(N!) valid partial placements,
each checking N rows with O(N) per isSafe scan, plus O(N^2) to copy each valid board
into ans)

Aux. Space Req. : O(N^2)
For the board and O(N) for the recursion stack (plus O(S * N^2) for the returned ans,
where S is the number of valid solutions)

Note : In the helper isSafe, the lower-left diagonal loop condition uses
row <= board.size() instead of row < board.size(), which can cause an out-of-bounds
read on board[row][col] when row reaches board.size().
*/
vector<vector<string>> solveNQueens(int n)
{
    vector<vector<string>> ans;
    vector<string> board(n);
    string s(n,'_');
    for(int i=0; i<n; i++)
    {
        board[i] = s;
    }

    solve(0,board,ans);

    return ans;
}


void printBoards(vector<vector<string>> &boards)
{
    int count = 1;
    for(auto &board : boards)
    {
        cout << "Sol : " << count << endl;
        for(auto row : board)
        {
            cout << row  << endl;
        }
        count++;
        cout << endl;
    }
}



int main()
{

    int n = 4;

    vector<vector<string>> result;
    result = solveNQueens(n);

    printBoards(result);

    return 0;
}