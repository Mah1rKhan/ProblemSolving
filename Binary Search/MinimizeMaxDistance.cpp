/*
Problem Description : Given a sorted array `arr` representing coordinates of existing gas stations along a line and an integer `k` indicating the number of new gas stations to add, place the `k` new stations so that the maximum distance between any two consecutive gas stations is minimized, and return that minimized distance.

for ex.
arr = [1, 13, 17, 23], k = 5

3
(Placing 3 stations in [1, 13], 1 in [13, 17], and 1 in [17, 23] reduces the largest adjacent gap to 3)

Note : Input coordinates must be sorted in ascending (non-decreasing) order, and `k >= 0`. New gas stations may be placed at non-integer (fractional) positions, so the minimized maximum distance is returned as a `long double`. Returns 0 when there is only 1 station (`n == 1`).
*/

#include <iostream>
#include <queue>
using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Brute Force (Greedy Linear Scan)
Time Complexity : O(k * N + N), where N = arr.size() and k is the number of new gas stations
Aux. Space Req. : O(N) (for the `howMany` array of size N - 1)
Note : Requires `arr` to be sorted in ascending order and `k >= 0`. Crashes on an empty array (`n == 0`) when allocating `howMany(n - 1)` with negative size. `arr[i + 1] - arr[i]` is computed in `int` before conversion to `long double`, risking overflow for very large gaps.
*/
long double minMaxDistance1(vector<int> &arr, int k)
{
    int n = arr.size();

    if (n == 1)
    {
        return 0;
    }
    vector<int> howMany(n - 1, 0);

    for (int gasStations = 1; gasStations <= k; gasStations++)
    {
        long double maxSectionLen = -1;
        int maxInd = -1;

        for (int i = 0; i < n - 1; i++)
        {
            long double diff = arr[i + 1] - arr[i];
            long double currSectionLen = diff / (long double)(howMany[i] + 1);

            if (currSectionLen > maxSectionLen)
            {
                maxSectionLen = currSectionLen;
                maxInd = i;
            }
        }
        howMany[maxInd]++;
    }

    long double maxAns = -1;

    for (int i = 0; i < n - 1; i++)
    {
        long double diff = arr[i + 1] - arr[i];

        long double sectionLen = diff / (long double)(howMany[i] + 1);

        if (sectionLen > maxAns)
        {
            maxAns = sectionLen;
        }
    }
    return maxAns;
}

/*
Algorithm Used : Greedy with Max-Heap (Priority Queue)
Time Complexity : O((N + k) * log N), where N = arr.size() and k is the number of new gas stations
Aux. Space Req. : O(N) (for the `howMany` array and priority queue of size N - 1 each)
Note : Requires `arr` to be sorted in ascending order and `k >= 0`. Crashes on an empty array (`n == 0`) when allocating `howMany(n - 1)` with negative size. `arr[sectionIndex + 1] - arr[sectionIndex]` is computed in `int` before conversion to `long double`, risking overflow for very large gaps. Note: `main()` stores the returned `long double` in an `int`, which truncates fractional answers.
*/
long double minMaxDistance2(vector<int> &arr, int k)
{
    int n = arr.size();

    if (n == 1)
    {
        return 0;
    }

    vector<int> howMany(n - 1, 0);

    priority_queue<pair<long double, int>> pq;

    for (int i = 0; i < n - 1; i++)
    {
        long double diff = arr[i + 1] - arr[i];
        pq.push({diff, i});
    }

    for (int gasStations = 1; gasStations <= k; gasStations++)
    {
        auto tp = pq.top();
        pq.pop();

        int sectionIndex = tp.second;

        howMany[sectionIndex]++;

        long double startDiff = arr[sectionIndex + 1] - arr[sectionIndex];

        long double newSecLen = startDiff / (long double)(howMany[sectionIndex] + 1);

        pq.push({newSecLen, sectionIndex});
    }
    return pq.top().first;
}

int main()
{
    vector<int> arr = {1, 13, 17, 23};

    // vector<int> arr = {13};

    int newStations = 5;

    int maxDist = minMaxDistance2(arr, newStations);
    cout << "Minimum of Maximum distance between two consecutive Gas" << 
    "stations after adding " << newStations << " new gas stations : " << maxDist << endl;

    return 0;
}