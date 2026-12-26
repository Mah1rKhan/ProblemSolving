/*
Problem Description : Given an array of stall positions along a line and an integer
representing the number of cows, place all cows in stalls such that the minimum
distance between any two cows is as large as possible. Return this largest minimum
distance.

for ex.
stalls = [0, 3, 4, 10, 9, 7], cows = 4

Largest minimum distance : 3
(Placing cows at stalls 0, 3, 7, 10 gives gaps of 3, 4, 3, so the minimum distance is
3)

Note : Input stall positions may be unsorted. Assumes at least 2 stalls and
2 <= cows <= number of stalls. Both algorithms sort the input array in-place.
*/

#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

bool isPossible(vector<int> &arr, int distance, int cows)
{
    int n = arr.size();
    int countCows = 1;
    int lastCowPos = arr[0];

    for (int i = 1; i < n; i++)
    {
        int currDist = arr[i] - lastCowPos;
        if (currDist >= distance)
        {
            countCows++;
            lastCowPos = arr[i];
        }

        if (countCows >= cows)
        {
            return true;
        }
    }
    return false;
}

/*
Algorithm Used : Sorting + Brute Force (Linear Search on Answer)
Intuition : Sort the stall positions first. The maximum possible distance between any
two stalls is max(arr) - min(arr) and the minimum distance is 1. Try every possible
minimum distance in this range in increasing order; whenever we reach a distance that
is no longer possible, the previous distance is the answer.

Time Complexity : O(N log N + N * D)
Where N = arr.size() and D = max(arr) - min(arr).

Aux. Space Req. : O(log N)
For std::sort recursion stack.

Note : Sorts the input array arr in-place. Fails on an empty array. Assumes
2 <= cows <= N (returns 0 if cows > N or if no distance >= 1 is feasible).
*/
int minDistance1(vector<int> &arr, int cows)
{
    sort(arr.begin(), arr.end());
    int n = arr.size();

    int maxDist = arr[n - 1] - arr[0];

    for (int i = 1; i <= maxDist; i++)
    {
        if (isPossible(arr, i, cows))
        {
            continue;
        }
        else
        {
            return i - 1;
        }
    }
    return maxDist;
}

/*
Algorithm Used : Sorting + Binary Search on Answer
Intuition : Sort the stall positions, then use binary search instead of linear search
over [1, max(arr) - min(arr)] to check the possibility condition. If a distance is
possible, try a farther distance; if a distance is not possible, try a closer distance.

Time Complexity : O(N log N + N * log D)
Where N = arr.size() and D = max(arr) - min(arr) (O(N log N) when D = 0).

Aux. Space Req. : O(log N)
For std::sort recursion stack.

Note : Sorts the input array arr in-place. Fails on an empty array. Assumes
2 <= cows <= N (returns 0 if cows > N or if no distance >= 1 is feasible).
*/
int minDistance2(vector<int> &arr, int cows)
{
    int n = arr.size();
    sort(arr.begin(), arr.end());

    // cout << "Stalls : ";
    // display(arr);

    int maxDist = arr[n - 1] - arr[0];

    int low = 1, high = maxDist;

    while (low <= high)
    {
        int mid = (low + (high - low) / 2);

        // Try farther distance
        if (isPossible(arr, mid, cows))
        {
            low = mid + 1;
        }

        // Try closer distance
        else
        {
            high = mid - 1;
        }
    }
    // Maximum possible distance
    return high;
}

int main()
{
    vector<int> arr = {0, 3, 4, 10, 9, 7};
    display(arr);

    int cows = 4;

    int minDistance = minDistance2(arr, cows);

    display(arr);

    cout << "No. of cows : " << cows << endl;
    cout << "Largest minimum distance between cows is: " << minDistance;

    return 0;
}