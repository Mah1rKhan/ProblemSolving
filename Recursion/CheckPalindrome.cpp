/*
Problem Description : Given a string S, check whether S is a palindrome (reads the
same forwards and backwards) using recursion.

for ex.
S = "racecar"

true ("racecar" is a Palindrome)

Note : Comparison is case-sensitive and includes all characters (whitespace and
punctuation are not ignored). Returns true for an empty string or a single-character
string.
*/
#include <iostream>
using namespace std;

bool check(string &s, int startInd, int endInd)
{
    if (startInd >= endInd)
    {
        return true;
    }
    else if (s[startInd] != s[endInd])
    {
        return false;
    }

    return check(s, startInd + 1, endInd - 1);
}

/*
Algorithm Used : Recursive Two Pointers (Outside-In Character Matching)
Intuition : Match the characters from both ends simultaneously using two recursive
pointers (startInd and endInd). If s[startInd] != s[endInd], return false; when we
reach or cross the center (startInd >= endInd, at N / 2), we have matched all the
characters, so return true.

Time Complexity : O(N)
Where N is the length of string s (performs up to N / 2 character comparisons).

Aux. Space Req. : O(N)
For the recursion call stack (up to N / 2 + 1 stack frames).

Note : Case-sensitive across all characters. For an empty string, s.size() - 1 converts
to -1 (assuming s.size() <= INT_MAX), which immediately satisfies startInd >= endInd
and returns true.
*/
bool checkPalindrome(string &s)
{
    return check(s, 0, s.size() - 1);
}

int main()
{
    string s;
    cout << "Enter String here : ";
    cin >> s;

    bool isPalindrome = checkPalindrome(s);
    if (isPalindrome)
    {
        cout << "Given string " << "\"" << s << "\"" << " is a Palindrome ";
    }
    else
    {
        cout << "Given string " << "\"" << s << "\"" << " is NOT a Palindrome ";
    }

    return 0;
}