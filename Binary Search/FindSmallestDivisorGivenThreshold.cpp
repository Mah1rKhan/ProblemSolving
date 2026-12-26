/*
Problem Description : Given an array of positive integers and a threshold integer, find
the smallest positive integer divisor such that dividing each array element by the
divisor, rounding each result up to the nearest integer (ceiling), and summing the
results gives a total less than or equal to the threshold.

for ex.
arr = [1, 2, 5, 9], threshold = 6

Smallest divisor : 5
(ceil(1/5) + ceil(2/5) + ceil(5/5) + ceil(9/5) = 1 + 1 + 1 + 2 = 5 <= 6)

Note : Assumes a non-empty array of positive integers and threshold >= array size so
that a valid divisor exists within [1, max(arr)].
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

int getThreshold(vector<int> &arr, int divisor)
{
    int totalThreshold = 0;

    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        totalThreshold += ceil((float)arr[i] / divisor);
    }

    return totalThreshold;
}

/*
Algorithm Used : Brute Force (Linear Search on Answer)
Intuition : The range for the divisor is 1 to max(arr). Compute the threshold sum for
each value in this range and check the condition; the first divisor with sum <=
threshold is the smallest divisor.

Time Complexity : O(N * M)
Where N = arr.size() and M = max(arr).

Aux. Space Req. : O(1)

Note : Accesses arr[0] before checking array size, so it fails on an empty array.
Assumes positive integers and threshold >= N (returns -1 if no divisor up to max(arr)
works). Casting to float in getThreshold can lose precision for large integers
(> 2^24).
*/
int smallestDivisor1(vector<int> &arr, int threshold)
{
    int n = arr.size();
    int min = arr[0], max = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    for (int i = 1; i <= max; i++)
    {
        int currThreshold = getThreshold(arr, i);

        if (currThreshold <= threshold)
        {
            return i;
        }
    }

    return -1;
}

/*
Algorithm Used : Binary Search on Answer
Intuition : The range for the divisor is 1 to max(arr). Use binary search to compute
the threshold sum at mid and narrow down the range: decrease the divisor when sum <=
threshold, and increase it otherwise.

Time Complexity : O(N * log M)
Where N = arr.size() and M = max(arr).

Aux. Space Req. : O(1)

Note : Accesses arr[0] before checking array size, so it fails on an empty array.
Assumes positive integers and threshold >= N (returns max(arr) + 1 if impossible).
Casting to float in getThreshold can lose precision for large integers (> 2^24).
*/
int smallestDivisor2(vector<int> &arr, int threshold)
{
    int n = arr.size();
    int min = arr[0], max = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    int low = 1, high = max;

    while (low <= high)
    {
        int mid = (low + (high - low) / 2);

        int currThreshold = getThreshold(arr, mid);

        // Decrease divisor to increase threshold
        if (currThreshold <= threshold)
        {
            high = mid - 1;
        }

        // Increase divisor to decrease threshold
        else
        {
            low = mid + 1;
        }
    }

    return low;
}

int main()
{
    vector<int> arr = {1, 2, 3, 14, 5, 16, 7, 18, 9};
    display(arr);

    int threshold = 18;

    int smallestDiv = smallestDivisor2(arr, threshold);

    cout << smallestDiv;

    return 0;
}