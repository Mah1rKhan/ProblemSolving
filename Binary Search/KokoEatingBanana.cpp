/*
Problem Description : Given an array `piles` where each element is the number of
bananas in a pile, and an integer `hours`, find the minimum integer eating speed
(bananas per hour) so that Koko can eat all the bananas within `hours` hours. Each
hour, Koko chooses one pile and eats up to her eating speed from it; if a pile has
fewer bananas, she finishes it and waits until the next hour to move to another pile.

for ex.
piles = [3, 6, 7, 11], hours = 8

4
(At speed 4, hours needed = ceil(3/4) + ceil(6/4) + ceil(7/4) + ceil(11/4)
= 1 + 2 + 2 + 3 = 8)

Note : Koko can eat from at most one pile per hour. Assumes a non-empty array of
positive pile sizes (`piles[i] >= 1`) and `hours >= piles.size()` (if
`hours < piles.size()`, finishing all piles is impossible).
*/


#include <iostream>
#include <cmath>
using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}



int totalHours(vector<int> &piles, int hourly)
{
    int total = 0;

    for (int i = 0; i < piles.size(); i++)
    {
        total += ceil((double)piles[i] / hourly);
    }
    return total;
}

/*
Algorithm Used : Brute Force (Linear Search on Answer)
Intuition : The maximum bananas that can be eaten is max(piles), and the minimum
bananas that can be eaten is 1. Start from 1 to max(piles) and calculate the required
hours for each; if at any point the required time is less than or equal to the given
hours, we find the minimum eating speed.

Time Complexity : O(N * M)
Where N = piles.size() and M = max(piles).

Aux. Space Req. : O(1)

Note : Accesses piles[0] without checking for an empty array. Assumes positive pile
sizes (`piles[i] >= 1`); returns -1 if no speed up to max(piles) suffices (e.g., when
hours < N). totalHours accumulates in int, which can overflow for very large piles.
*/
int minEatingSpeed(vector<int> &piles, int hours)
{
    int maxEle = piles[0];
    int n = piles.size();

    for (int i = 1; i < n; i++)
    {
        if (piles[i] > maxEle)
        {
            maxEle = piles[i];
        }
    }

    for (int i = 1; i <= maxEle; i++)
    {
        int reqHours = totalHours(piles, i);
        if (reqHours <= hours)
        {
            return i;
        }
    }
    return -1;
}


/*
Algorithm Used : Binary Search on Answer
Intuition : Use binary search to narrow down the eating speed in the range
[1, max(piles)] based on the total hours required.

Time Complexity : O(N * log M)
Where N = piles.size() and M = max(piles).

Aux. Space Req. : O(1)

Note : Accesses piles[0] without checking for an empty array. Bug in this
implementation: returning `mid` immediately when `reqTime == hours` can return a larger
speed than the minimum when multiple speeds give the exact same `hours` (e.g.,
piles = [15], hours = 3 returns 6 instead of 5). Also returns max(piles) + 1 instead of
-1 when impossible (hours < N), `mid = (low + high) / 2` can overflow int, and
totalHours can overflow int.
*/
int minEatingSpeed2(vector<int> &piles, int hours)
{
    int n = piles.size();
    int max = piles[0];

    for (int i = 1; i < n; i++)
    {
        if (piles[i] > max)
        {
            max = piles[i];
        }
    }

    int low = 1, high = max;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        int reqTime = totalHours(piles, mid);

        if (reqTime == hours)
        {
            return mid;
        }

        else if (reqTime < hours)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return low;
}

int main()
{
    vector<int> pilesOfBananas = {3, 6, 7, 11};
    display(pilesOfBananas);

    int hours = 8;

    int minSpeed = minEatingSpeed2(pilesOfBananas, hours);
    cout << minSpeed << endl;

    return 0;
}