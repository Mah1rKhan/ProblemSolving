/*
Problem Description : Given a list of intervals {start, end}, merge all overlapping
intervals and return the resulting list of non-overlapping intervals.

for ex.
intervals = {{1, 4}, {4, 8}, {10, 12}, {0, 3}}

Merged intervals = {{0, 8}, {10, 12}}

Note : Intervals may be given in any order, and touching endpoints (e.g., {1, 4} and
{4, 8}) are treated as overlapping and merged. Assumes each interval has 2 elements
with start <= end; empty input returns an empty list.
*/

#include <iostream>
using namespace std;

void displayIntervals(vector<vector<int>> &arr)
{
    int n = arr.size();
    cout << '{';
    for (int i = 0; i < n; i++)
    {
        cout << '(';
        for (int j = 0; j < 2; j++)
        {
            cout << arr[i][j];
            if (j == 0)
            {
                cout << ',';
            }
        }
        cout << ')';
        if (i < n - 1)
        {
            cout << ",";
        }
    }
    cout << '}';
    cout << endl;
}

/*
Algorithm Used : Brute Force (Sorting + Nested Overlap Check)
Intuition : Sort the intervals and start iterating over them, using a nested loop to
merge overlapping ones while skipping already-merged intervals.

Time Complexity : O(N log N)
Where N is the number of intervals (sorting takes O(N log N) and the nested loop skips
already-merged intervals in O(N) total).

Aux. Space Req. : O(N)
For the output vector, plus O(log N) for std::sort recursion stack; O(log N) extra
excluding output.

Note : Modifies the input intervals vector in-place by sorting it.
*/

vector<vector<int>> mergeIntervals1(vector<vector<int>> &intervals)
{
    int n = intervals.size();
    sort(intervals.begin(), intervals.end());
    vector<vector<int>> result;

    for (int i = 0; i < n; i++)
    {
        int start = intervals[i][0];
        int end = intervals[i][1];

        if (!result.empty() && end <= result.back()[1])
        {
            continue;
        }

        for (int j = i + 1; j < n; j++)
        {
            if (intervals[j][0] <= end)
            {
                end = max(end, intervals[j][1]);
            }

            else
            {
                break;
            }
        }

        result.push_back({start, end});
    }

    return result;
}

/*
Algorithm Used : Optimal (Sorting + Single Pass Merge)
Intuition : Sort the intervals and start iterating over them in a single pass, merging
overlapping ones into the last interval stored in the result.

Time Complexity : O(N log N)
Where N is the number of intervals (dominated by sorting; merging takes O(N)).

Aux. Space Req. : O(N)
For the output vector, plus O(log N) for std::sort recursion stack; O(log N) extra
excluding output.

Note : Modifies the input intervals vector in-place by sorting it.
*/

vector<vector<int>> mergeIntervals2(vector<vector<int>> &intervals)
{
    int n = intervals.size();
    sort(intervals.begin(), intervals.end());
    vector<vector<int>> result;

    for (int i = 0; i < n; i++)
    {
        if (result.empty())
        {
            result.push_back(intervals[i]);
        }
        else
        {
            if (intervals[i][0] <= result.back()[1])
            {
                result.back()[1] = max(result.back()[1], intervals[i][1]);
            }
            else
            {
                result.push_back(intervals[i]);
            }
        }
    }

    return result;
}

int main()
{

    vector<vector<int>> intervals = {{1,4},{4,8},{8,12},{0,24}};
    displayIntervals(intervals);

    vector<vector<int>> mergedIntervals = mergeIntervals2(intervals);
    displayIntervals(mergedIntervals);

    return 0;
}