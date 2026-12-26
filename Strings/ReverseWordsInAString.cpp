/*
Problem Description : Given a string containing words separated by spaces, reverse the
order of the words while removing leading/trailing spaces and reducing multiple spaces
between words to a single space.

for ex.
s = "    the     sky   is blue     "

"blue is sky the"

Note : Only ASCII space (' ') characters are treated as word delimiters (other
characters such as tabs or punctuation remain part of words). Empty strings or strings
containing only spaces return an empty string "". Because s is passed by value, the
caller's original string is not modified unless reassigned to the return value.
*/
#include <iostream>
using namespace std;

/*
Algorithm Used : Two-Pointer Space Compaction + Two-Step String Reversal
(Whole String, Then Each Word)
Intuition : Use two pointers to compact the string in-place by skipping leading,
trailing, and extra spaces while keeping a single space between words, then resize
it to the compacted length. Reverse the entire compacted string so the words appear
in reverse order, and then reverse each word individually to restore its characters.

Time Complexity : O(N)
Where N is the length of the input string s (each character is processed a constant
number of times across compaction, full reversal, and per-word reversals).

Aux. Space Req. : O(1)
Extra working space inside the function (modifies s in-place), or O(N) total
including the pass-by-value copy of s.

Note : Only treats ' ' as whitespace, trims leading/trailing spaces, collapses multiple
spaces into one, and returns "" for empty or all-space inputs. Mutates its by-value
parameter copy of s rather than modifying the caller's string in-place.
*/
string reverseWords(string s)
{
    int n = s.size();

    int i = 0, j = 0;

    while (j < n)
    {
        while (j < n && s[j] == ' ')
        {
            j++;
        }

        while (j < n && s[j] != ' ')
        {
            s[i] = s[j];
            i++, j++;
        }
        while (j < n && s[j] == ' ')
        {
            j++;
        }

        // Add one space after word
        if (j < n)
        {
            s[i] = ' ';
            i++;
        }
    }

    s.resize(i);
    reverse(s.begin(), s.end());

    int start = 0;

    for (int end = 0; end <= s.size(); end++)
    {
        if (end == s.size() || s[end] == ' ')
        {
            reverse(s.begin() + start, s.begin() + end);
            start = end + 1;
        }
    }
    return s;
}

int main()
{
    string s = "    the     sky   is blue     ";

    cout << s << endl;

    s = reverseWords(s);

    cout << s << endl;
}