/*
Problem Description : Given an array of package weights in shipping order and a
number of days D, find the minimum ship weight capacity needed to ship all packages
within D days. Packages must be loaded in the given order and cannot be split across
days.

for ex.
weights = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10], days = 5

Minimum ship capacity : 15
(Packages per day: [1,2,3,4,5]=15, [6,7]=13, [8]=8, [9]=9, [10]=10)

Note : Packages must be shipped sequentially without splitting. Assumes a non-empty
array of positive weights and days >= 1.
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

int requiredDays(vector<int> &arr, int capacity, int days)
{
    int total = 0, currDays = 1;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {

        if (currDays > days)
        {
            break;
        }

        if (total + arr[i] <= capacity)
        {
            total += arr[i];
        }

        else
        {
            currDays++;
            total = arr[i];
        }
    }

    return currDays;
}

/*
Algorithm Used : Brute Force (Linear Search on Answer)
Intuition : The capacity range is between max(arr) and sum(arr). Find the required
days for each capacity in this range and check the condition; the first capacity with
required days less than or equal to days is the minimum capacity.

Time Complexity : O((S - M + 1) * N)
Where N = arr.size(), M = max(arr), and S = sum(arr).

Aux. Space Req. : O(1)

Note : Accesses arr[0] before checking array size, so it fails on an empty array.
Assumes days >= 1 (returns -1 if days <= 0) and weights whose sum fits in int.
*/
int getWeightCapacity1(vector<int> &arr, int days)
{
    int max = arr[0];
    int sum = arr[0];
    int n = arr.size();

    for (int i = 1; i < n; i++)
    {
        sum += arr[i];
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    for (int i = max; i <= sum; i++)
    {
        int total = requiredDays(arr, i, days);

        if (total <= days)
        {
            return i;
        }
    }

    return -1;
}

/*
Algorithm Used : Binary Search on Answer
Intuition : The capacity range is between max(arr) and sum(arr). Use binary search to
narrow down the range by lowering high when required days <= days and raising low
otherwise.

Time Complexity : O(N * log(S - M + 1))
Where N = arr.size(), M = max(arr), and S = sum(arr).

Aux. Space Req. : O(1)

Note : Accesses arr[0] before checking array size, so it fails on an empty array.
Assumes days >= 1 (returns sum + 1 if days <= 0) and weights whose sum fits in int.
*/
int getWeightCapacity2(vector<int> &arr, int days)
{
    int max = arr[0];
    int sum = arr[0];
    int n = arr.size();

    for (int i = 1; i < n; i++)
    {
        sum += arr[i];
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    int low = max, high = sum;

    while (low <= high)
    {
        int mid = (low + (high - low) / 2);

        int reqDays = requiredDays(arr, mid, days);

        //  Decrease the range to find the minimum
        if (reqDays <= days)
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
    vector<int> arr = {1, 3, 7, 9, 11, 13, 15, 17, 19};
    display(arr);

    int days = 5;

    cout << getWeightCapacity1(arr, days);

    return 0;
}