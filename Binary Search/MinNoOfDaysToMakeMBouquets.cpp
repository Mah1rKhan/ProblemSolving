/*
Problem Description : Given an array `arr` where `arr[i]` is the day the i-th flower
blooms, an integer `flowers` (adjacent bloomed flowers needed per bouquet), and an
integer `bouquets` (number of bouquets required), find the minimum number of days
needed to make `bouquets` bouquets. Return -1 if it is impossible.

for ex.
arr = [1, 2, 3, 12, 13, 2, 3, 4, 14, 15], flowers = 3, bouquets = 2

Minimum days required to make 2 bouquets with 3 consecutive bloomed flowers : 4
(By day 4, bloomed flowers at indices [0, 1, 2] and [5, 6, 7] form 2 bouquets of 3
adjacent flowers)

Note : Each bouquet must use `flowers` consecutive (adjacent) bloomed flowers, and
each flower can be used in at most one bouquet. Returns -1 if total flowers are fewer
than `flowers * bouquets`. Assumes `flowers >= 1`, `bouquets >= 1`, and positive bloom
days.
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

bool possibleDay(vector<int> &arr, int day, int flowers, int bouquets)
{
    int n = arr.size();
    int count = 0, bouquetCount = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] <= day)
        {
            count++;
        }
        else
        {
            bouquetCount += (count / flowers);
            count = 0;
        }
    }
    bouquetCount += (count / flowers);

    if (bouquetCount >= bouquets)
    {
        return true;
    }
    return false;
}

/*
Algorithm Used : Brute Force (Linear Search on Answer)
Intuition : The answer range is from min(arr) to max(arr). Check for every i-th day
in the range whether it is possible to make the required bouquets or not; the first
valid answer found is the minimum number of days.

Time Complexity : O((D_max - D_min + 1) * N)
Where N = arr.size(), D_min = min(arr), and D_max = max(arr).

Aux. Space Req. : O(1)

Note : `flowers * bouquets` uses `int` multiplication and can overflow for large
inputs. If `arr` is empty and `flowers * bouquets <= 0`, accesses `arr[0]` out of
bounds. Assumes `flowers >= 1` (division by zero if `flowers == 0`) and `bouquets >= 1`.
*/
int minDays1(vector<int> &arr, int flowers, int bouquets)
{
    int n = arr.size();

    if (n < flowers * bouquets)
    {
        return -1;
    }

    int max = arr[0], min = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }

        if (arr[i] < min)
        {
            min = arr[i];
        }
    }

    for (int i = min; i <= max; i++)
    {
        if (possibleDay(arr, i, flowers, bouquets))
        {
            return i;
        }
    }
    return -1;
}

/*
Algorithm Used : Binary Search on Answer
Intuition : The answer range is from min(arr) to max(arr); use binary search to
narrow down the range to the minimum day on which all bouquets can be made.

Time Complexity : O(N * log(D_max - D_min + 1))
O(N) when D_max == D_min, where N = arr.size(), D_min = min(arr), and D_max = max(arr).

Aux. Space Req. : O(1)

Note : `flowers * bouquets` and `mid = (low + high) / 2` use `int` arithmetic and can
overflow for large inputs. If `arr` is empty and `flowers * bouquets <= 0`, accesses
`arr[0]` out of bounds. Assumes `flowers >= 1` (division by zero if `flowers == 0`) and
`bouquets >= 1`.
*/
int minDays2(vector<int> &arr, int flowers, int bouquets)
{
    int n = arr.size();

    if (n < flowers * bouquets)
    {
        return -1;
    }

    int max = arr[0], min = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }

        if (arr[i] < min)
        {
            min = arr[i];
        }
    }

    int low = min, high = max;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        bool possibility = possibleDay(arr, mid, flowers, bouquets);

        if (possibility)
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
    vector<int> arr = {1, 2, 3, 12, 13, 2, 3, 4, 14, 15};
    display(arr);

    int flowers = 3;
    int bouquets = 2;

    int ans = minDays2(arr, flowers, bouquets);

    if (ans != -1)
    {
        cout << "Minimum days required to make " << bouquets << " bouquets with " << flowers
             << " consecutive bloomed flowers : " << ans;
    }

    else
    {
        cout << "It is not possible to make " << bouquets << " bouquets with " << flowers
             << " consecutive bloomed flowers";
    }

    return 0;
}